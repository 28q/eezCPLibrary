#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/dp/FactorCavity.hpp
// https://28q.github.io/eezCPLibrary/fast/dp/FactorCavity.hpp.html
#include <algorithm>
#include <cstddef>
#include <limits>
#include <stdexcept>
#include <type_traits>
#include <vector>

namespace eez::fast::factor {
template<class T>
struct Factor {
    std::vector<int> scope;
    std::vector<T> values; // row-major in the supplied order, last axis fastest
};

template<class T>
struct Evaluation {
    T total;
    std::vector<std::vector<T>> marginal; // [variable][value], unnormalized
    std::vector<std::vector<T>> context;  // [factor][cell], excluding that factor
};

// Bucket elimination and its division-free reverse pass. Both operations
// of the semiring must be commutative. Order is earliest variable first.
template<class Semiring>
Evaluation<typename Semiring::value_type> evaluate(
    const std::vector<int>& arity,
    const std::vector<Factor<typename Semiring::value_type>>& factors,
    const std::vector<int>& order, Semiring ops, std::size_t cell_limit = 1u << 24) {
    using T = typename Semiring::value_type;
    using Row = std::vector<T>;
    using Size = std::size_t;
    static_assert(!std::is_same_v<T,bool>, "use an integer or wrapper for Boolean values");
    const Size max = std::numeric_limits<int>::max();
    if (arity.size() >= max || factors.size() >= max-arity.size())
        throw std::length_error("too many variables or factors");
    int n = int(arity.size()), m = int(factors.size());
    if (order.size() != arity.size()) throw std::invalid_argument("invalid order");
    auto charge = [cell_limit](Size& used,Size count) {
        if (count > cell_limit-used) throw std::length_error("cell limit exceeded");
        used += count;
    };

    Size unary = 0, input = 0, messages = 0, axes = 0;
    std::vector<int> rank(n,-1), seen(n,-1);
    for (int i = 0; i < n; ++i) {
        int v = order[i];
        if (v < 0 || v >= n || rank[v] != -1) throw std::invalid_argument("invalid order");
        rank[v] = i;
        if (arity[v] <= 0) throw std::invalid_argument("invalid arity");
        charge(unary,arity[v]);
    }
    std::vector<std::vector<int>> buckets(n+1);
    for (int i = 0; i < m; ++i) {
        int first = n;
        Size cells = 1;
        for (int v : factors[i].scope) {
            if (v < 0 || v >= n) throw std::out_of_range("invalid factor variable");
            if (seen[v] == i) throw std::invalid_argument("duplicate factor variable");
            seen[v] = i;
            first = std::min(first,rank[v]);
            if (cells > cell_limit/arity[v]) throw std::length_error("factor too large");
            cells *= arity[v];
        }
        if (cells != factors[i].values.size()) throw std::invalid_argument("invalid table size");
        charge(input,cells);
        buckets[first].push_back(i);
    }

    const T zero = ops.zero(), one = ops.one();
    Evaluation<T> out{zero,std::vector<Row>(n),std::vector<Row>(m)};
    std::vector<Factor<T>> msg(n+1);
    std::vector<Row> outside(n+1);
    auto table = [&](int f)->const Factor<T>& { return f < m ? factors[f] : msg[f-m]; };
    auto adjoint = [&](int f)->Row& { return f < m ? out.context[f] : outside[f-m]; };
    std::fill(seen.begin(),seen.end(),-1);
    for (int i = 0; i < n; ++i) {
        const int v = order[i];
        seen[v] = i;
        int next = n;
        Size area = 1;
        for (int f : buckets[i]) for (int x : table(f).scope) if (seen[x] != i) {
            seen[x] = i;
            if (area > cell_limit/arity[x]) throw std::length_error("separator too large");
            area *= arity[x];
            next = std::min(next,rank[x]);
            msg[i].scope.push_back(x);
        }
        if (area > cell_limit/arity[v]) throw std::length_error("bag too large");
        charge(axes,msg[i].scope.size());
        charge(messages,area);
        msg[i].values.assign(area,zero);
        outside[i].assign(area,zero);
        out.marginal[v].assign(arity[v],zero);
        buckets[next].push_back(m+i);
    }
    // Constant factors and disconnected components meet at one scalar root.
    msg[n].values.push_back(zero);
    outside[n].push_back(one);
    for (int f = 0; f < m; ++f) out.context[f].assign(factors[f].values.size(),zero);
    std::vector<int> digit(n);
    Row prefix;
    std::vector<Size> index;
    auto visit = [&](int i,bool reverse) {
        const auto& list = buckets[i];
        const auto& scope = msg[i].scope;
        auto& values = msg[i].values;
        const int v = i < n ? order[i] : -1;
        const int count = v < 0 ? 1 : arity[v];
        const Size degree = list.size();
        prefix.assign(degree+1,one);
        index.resize(degree);
        for (int d = 0; d < count; ++d) {
            if (v >= 0) digit[v] = d;
            for (Size j = 0; j < values.size(); ++j) {
                // Project the same assignment into each factor's own layout.
                for (Size r = 0; r < degree; ++r) {
                    const auto& a = table(list[r]);
                    Size cell = 0;
                    for (int x : a.scope) cell = cell*arity[x]+digit[x];
                    index[r] = cell;
                    prefix[r+1] = ops.mul(prefix[r],a.values[cell]);
                }
                if (!reverse) values[j] = ops.add(values[j],prefix.back());
                else {
                    T suffix = outside[i][j];
                    if (v >= 0) {
                        auto& z = out.marginal[v][d];
                        z = ops.add(z,ops.mul(prefix.back(),suffix));
                    }
                    for (Size r = degree; r-- > 0;) {
                        int f = list[r];
                        auto& z = adjoint(f)[index[r]];
                        z = ops.add(z,ops.mul(prefix[r],suffix));
                        suffix = ops.mul(suffix,table(f).values[index[r]]);
                    }
                }
                for (Size a = scope.size(); a-- > 0;) {
                    int x = scope[a];
                    if (++digit[x] < arity[x]) break;
                    digit[x] = 0;
                }
            }
        }
        if (v >= 0) digit[v] = 0;
    };
    for (int i = 0; i <= n; ++i) visit(i,false);
    out.total = msg[n].values.front();
    for (int i = n; i >= 0; --i) visit(i,true);
    return out;
}
} // namespace eez::fast::factor
