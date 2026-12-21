#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/graph/EulerCompletion.hpp
// https://28q.github.io/eezCPLibrary/fast/graph/EulerCompletion.hpp.html
#include "../linear-algebra/MinorIndex.hpp"
#include <algorithm>
#include <climits>
#include <cstddef>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::fast {

// Counts ordered directed Euler trails with distinct edge IDs. Each query
// restricts the same fixed graph, not the result of a previous query.
template<class F>
class EulerCompletion {
    using Index = MinorIndex<F>;
    using Matrix = typename Index::Matrix;
    using Edit = typename Index::Edit;
    using Edge = std::pair<int,int>;

    std::vector<Edge> edges_;
    int start_, finish_, r_ = 0;
    std::vector<int> row_, degree_;
    std::vector<F> fact_, inverse_;
    int zeros_ = 0;
    F product_ = F(1), trees_ = F(0);
    Matrix lap_;
    std::optional<Index> index_;

    const Edge& edge(int id) const {
        if (id < 0 || id >= int(edges_.size())) throw std::out_of_range("EulerCompletion id");
        return edges_[id];
    }
    int exponent(int u) const {
        return degree_[u] - (u != finish_ && degree_[u] > 0);
    }
    void replace_factor(int u, int count, F& product, int& zeros) const {
        if (fact_[exponent(u)] == F(0)) --zeros;
        else product = product*inverse_[u];
        product = product*fact_[count];
    }

    // For long prefixes avoid a Schur complement larger than the original
    // matrix by recomputing its determinant directly.
    F restricted(const std::vector<Edit>& edits) const {
        if (edits.empty()) return trees_;
        if (edits.size() <= std::size_t(r_))
            return index_->minor({},{},edits);
        auto a = lap_;
        for (const auto& e : edits) a[e.row][e.col] = a[e.row][e.col]+e.delta;
        return Index(r_,std::move(a)).minor({},{});
    }

public:
    EulerCompletion(int n, const std::vector<Edge>& edges, int start, int finish)
        : start_(start), finish_(finish) {
        if (n <= 0) throw std::invalid_argument("EulerCompletion size");
        if (n > INT_MAX/4 || edges.size() > std::size_t(INT_MAX/4))
            throw std::length_error("EulerCompletion size");
        auto check = [n](int v) {
            if (v < 0 || v >= n) throw std::out_of_range("EulerCompletion vertex");
        };
        check(start); check(finish);
        edges_ = edges;
        degree_.assign(n,0);
        std::vector<int> in(n);
        for (auto [u,v] : edges_) {
            check(u); check(v);
            ++degree_[u]; ++in[v];
        }
        row_.assign(n,-1);
        for (int u=0; u<n; ++u) {
            if (degree_[u]-in[u] != (u == start)-(u == finish)) return;
            if (u != finish && degree_[u]) row_[u] = r_++;
        }

        // Product with zero factors counted separately. Even when total()
        // vanishes in a small characteristic, a restricted count need not.
        fact_.push_back(F(1));
        F j(0);
        const int high = *std::max_element(degree_.begin(),degree_.end());
        for (int i=0; i<high; ++i) {
            j = j+F(1);
            fact_.push_back(fact_.back()*j);
        }
        for (int u=0; u<n; ++u) {
            F f = fact_[exponent(u)];
            inverse_.push_back(product_);
            if (f == F(0)) ++zeros_;
            else product_ = product_*f;
        }
        F back = product_.inv();
        for (int u=n-1; u>=0; --u) {
            F f = fact_[exponent(u)];
            if (!(f == F(0))) {
                inverse_[u] = inverse_[u]*back;
                back = back*f;
            }
        }
        lap_.assign(r_,std::vector<F>(r_,F(0)));
        for (auto [u,v] : edges_) if (u != finish && u != v) {
            auto& a = lap_[row_[u]];
            a[row_[u]] = a[row_[u]]+F(1);
            if (v != finish) a[row_[v]] = a[row_[v]]-F(1);
        }
        index_.emplace(r_,lap_);
        trees_ = index_->minor({},{});
    }

    F total() const { return zeros_ ? F(0) : trees_*product_; }

    // Force one given edge to be the last departure from its own tail.
    F last(int id) const {
        auto [u,v] = edge(id);
        if (!index_) return F(0);
        if (u == finish_) {
            int z = zeros_;
            F p = product_;
            replace_factor(u,degree_[u]-1,p,z);
            return z ? F(0) : p*trees_;
        }
        if (u == v || zeros_) return F(0);
        int i = row_[u];
        F co = index_->adjugate(i,i);
        if (v != finish_) co = co-index_->adjugate(row_[v],i);
        return product_*co;
    }

    // Keep relative order within each tail; ignore cross-tail interleaving.
    F local_prefix(const std::vector<int>& ids) const {
        for (int id : ids) edge(id);
        if (!index_ || ids.size() > edges_.size()) return F(0);
        auto sorted = ids;
        std::sort(sorted.begin(),sorted.end());
        if (std::adjacent_find(sorted.begin(),sorted.end()) != sorted.end()) return F(0);
        std::vector<std::pair<int,int>> by_tail;
        for (int i=0; i<int(ids.size()); ++i)
            by_tail.emplace_back(edges_[ids[i]].first,i);
        std::sort(by_tail.begin(),by_tail.end());

        F p = product_;
        int z = zeros_;
        std::vector<Edit> edits;
        for (int l=0,h; l<int(ids.size()); l=h) {
            int u = by_tail[l].first;
            h = l+1;
            while (h<int(ids.size()) && by_tail[h].first == u) ++h;
            int remaining = degree_[u]-(h-l);
            if (u == finish_) {
                replace_factor(u,remaining,p,z);
                continue;
            }
            // With no free positions, keep precisely the last forced ID
            // as an allowed last exit. Otherwise all forced IDs are banned.
            replace_factor(u,std::max(remaining-1,0),p,z);
            int i = row_[u];
            for (int j=l; j<h-(remaining==0); ++j) {
                int v = edges_[ids[by_tail[j].second]].second;
                if (v == u) continue;
                edits.push_back({i,i,F(0)-F(1)});
                if (v != finish_) edits.push_back({i,row_[v],F(1)});
            }
        }
        if (z || p == F(0)) return F(0);
        return p*restricted(edits);
    }

    F prefix(const std::vector<int>& ids) const {
        bool valid = true;
        int v = start_;
        for (int id : ids) {
            auto [s,t] = edge(id);
            if (s != v) valid = false;
            v = t;
        }
        return valid ? local_prefix(ids) : F(0);
    }
};

} // namespace eez::fast
