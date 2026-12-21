#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/tree/DynamicTreeMatching.hpp
// https://28q.github.io/eezCPLibrary/daily/tree/DynamicTreeMatching.hpp.html
#include "HeavyLightDecomposition.hpp"
#include <algorithm>
#include <cstddef>
#include <limits>
#include <set>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

struct DynamicMatchingEdge { int u,v; long long weight; };

class DynamicTreeMatching {
    using I = long long;
    using U = unsigned long long;
    static constexpr I absent = std::numeric_limits<I>::min();
    static constexpr U limit = static_cast<U>(std::numeric_limits<I>::max());
    struct Matrix { int chain = -1; I a = 0,b = 0,c = 0,d = 0; };
    HeavyLightDecomposition tree;
    std::vector<I> weights,light_sum;
    std::vector<int> child,incoming,head,tail,heavy;
    std::vector<std::multiset<I>> bonus;
    std::vector<Matrix> segment;
    std::size_t width = 1;
    U absolute = 0;
    I best = 0;

    static auto endpoints(std::span<const DynamicMatchingEdge> edges) {
        std::vector<std::pair<int,int>> out;
        out.reserve(edges.size());
        for (auto [u,v,w] : edges) out.emplace_back(u,v);
        return out;
    }
    static U mag(I w) { return w < 0 ? U{0}-static_cast<U>(w) : static_cast<U>(w); }
    static I plus(I x,I y) { return x == absent || y == absent ? absent : x+y; }
    static Matrix mul(Matrix x,Matrix y) {
        if (x.chain == -1) return y;
        if (y.chain == -1) return x;
        if (x.chain != y.chain || x.chain == -2) return {-2};
        return {x.chain,
            std::max(plus(x.a,y.a),plus(x.b,y.c)),std::max(plus(x.a,y.b),plus(x.b,y.d)),
            std::max(plus(x.c,y.a),plus(x.d,y.c)),std::max(plus(x.c,y.b),plus(x.d,y.d))};
    }
    Matrix matrix(int v) const {
        const I m = bonus[v].empty() ? 0 : std::max<I>(0,*bonus[v].rbegin());
        const I b = light_sum[v];
        // State order: best unrestricted, best with no edge to a child at root.
        return {head[v],b+m,heavy[v] < 0 ? absent : b+weights[heavy[v]],b,absent};
    }
    Matrix chain(int h) const {
        Matrix x,y;
        auto l = width+tree.position(h),r = width+tail[h];
        while (l < r) {
            if (l&1) x = mul(x,segment[l++]);
            if (r&1) y = mul(segment[--r],y);
            l /= 2; r /= 2;
        }
        return mul(x,y);
    }
    void refresh(int v) {
        auto i = width+tree.position(v);
        segment[i] = matrix(v);
        for (i /= 2; i; i /= 2) segment[i] = mul(segment[2*i],segment[2*i+1]);
    }

public:
    DynamicTreeMatching(int n,std::span<const DynamicMatchingEdge> edges,int root = 0)
        : tree(n,endpoints(edges),root), weights(edges.size()), light_sum(n),
          child(edges.size()),incoming(n,-1),head(n),tail(n),heavy(n,-1),bonus(n) {
        for (int i = 0; i < n; ++i) {
            const int v = tree.vertex_at(i),p = tree.parent(v);
            head[v] = p >= 0 && tree.position(p)+1 == i ? head[p] : v;
            tail[head[v]] = i+1;
        }
        for (std::size_t e = 0; e < edges.size(); ++e) {
            const auto [u,v,w] = edges[e];
            if (mag(w) > limit-absolute) throw std::overflow_error("sum of absolute matching weights");
            absolute += mag(w);
            weights[e] = w;
            const int c = child[e] = tree.parent(u) == v ? u : v;
            incoming[c] = static_cast<int>(e);
            if (head[c] != c) heavy[tree.parent(c)] = static_cast<int>(e);
        }
        if (!n) return;
        std::vector<I> full_sum(n),full_bonus(n);
        for (int i = n; i-- > 1;) {
            const int v = tree.vertex_at(i),p = tree.parent(v);
            const I f0 = full_sum[v],f1 = f0+full_bonus[v],g = weights[incoming[v]]+(f0-f1);
            full_sum[p] += f1; full_bonus[p] = std::max(full_bonus[p],g);
            if (head[v] == v) { light_sum[p] += f1; bonus[p].insert(g); }
        }
        best = full_sum[root]+full_bonus[root];
        while (width < static_cast<std::size_t>(n)) width *= 2;
        if (width > segment.max_size()/2) throw std::length_error("dynamic tree matching matrix");
        segment.resize(2*width);
        for (int i = 0; i < n; ++i) segment[width+i] = matrix(tree.vertex_at(i));
        for (auto i = width; i-- > 1;) segment[i] = mul(segment[2*i],segment[2*i+1]);
    }
    I maximum() const { return best; }
    void set_edge(std::size_t id,I w) {
        const int c = child.at(id);
        const I old_weight = weights[id];
        const U rest = absolute-mag(old_weight);
        if (mag(w) > limit-rest) throw std::overflow_error("sum of absolute matching weights");
        absolute = rest+mag(w);
        int v = tree.parent(c);
        auto old = chain(head[v]);
        if (head[c] == c) {
            const auto z = chain(c);
            auto& b = bonus[v];
            b.erase(b.find(old_weight+(z.c-z.a)));
            b.insert(w+(z.c-z.a));
        }
        weights[id] = w;
        for (;;) {
            const int h = head[v],p = tree.parent(h);
            refresh(v);
            const auto now = chain(h);
            if (p < 0) { best = now.a; return; }
            if (old.a == now.a && old.c == now.c) return;
            const auto save = chain(head[p]);
            const I e = weights[incoming[h]];
            auto& b = bonus[p];
            b.erase(b.find(e+(old.c-old.a)));
            b.insert(e+(now.c-now.a));
            light_sum[p] -= old.a; light_sum[p] += now.a;
            old = save; v = p;
        }
    }
};

} // namespace eez::daily
