#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/tree/DynamicTreeIndependentSet.hpp
// https://28q.github.io/eezCPLibrary/daily/tree/DynamicTreeIndependentSet.hpp.html
#include "HeavyLightDecomposition.hpp"
#include <algorithm>
#include <cstddef>
#include <limits>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

class DynamicTreeIndependentSet {
    using I = long long;
    using U = unsigned long long;
    static constexpr I absent = std::numeric_limits<I>::min();
    static constexpr U bound = static_cast<U>(std::numeric_limits<I>::max());
    struct Node {
        int chain = -1; // -1: empty, -2: spans multiple chains
        I a = 0, b = 0, c = 0, d = 0;
    };
    HeavyLightDecomposition tree;
    std::vector<I> weight, skip, take;
    std::vector<int> head, end;
    std::vector<Node> data;
    std::size_t width = 1;
    U absolute = 0;
    I best = 0;

    static int count(std::size_t n) {
        if (n > static_cast<std::size_t>(std::numeric_limits<int>::max()))
            throw std::length_error("dynamic tree independent set too large");
        return static_cast<int>(n);
    }
    static U mag(I x) { return x >= 0 ? static_cast<U>(x) : U{0}-static_cast<U>(x); }
    static I sum(I x,I y) { return x == absent || y == absent ? absent : x+y; }
    static Node mul(Node x,Node y) {
        if (x.chain == -1) return y;
        if (y.chain == -1) return x;
        if (x.chain != y.chain || x.chain == -2) return Node{-2};
        return {x.chain,
            std::max(sum(x.a,y.a),sum(x.b,y.c)), std::max(sum(x.a,y.b),sum(x.b,y.d)),
            std::max(sum(x.c,y.a),sum(x.d,y.c)), std::max(sum(x.c,y.b),sum(x.d,y.d))};
    }
    Node matrix(int v) const { return {head[v],skip[v],skip[v],take[v],absent}; }
    Node chain(int h) const {
        Node left,right;
        auto l = width+tree.position(h), r = width+end[h];
        while (l < r) {
            if (l&1) left = mul(left,data[l++]);
            if (r&1) right = mul(data[--r],right);
            l /= 2; r /= 2;
        }
        return mul(left,right);
    }
    void refresh(int v) {
        auto i = width+tree.position(v);
        data[i] = matrix(v);
        for (i /= 2; i; i /= 2) data[i] = mul(data[2*i],data[2*i+1]);
    }

public:
    DynamicTreeIndependentSet(std::span<const I> values,
                              std::span<const std::pair<int,int>> edges,int root = 0)
        : tree(count(values.size()),edges,root), weight(values.begin(),values.end()),
          skip(values.size()), take(weight), head(values.size()), end(values.size()) {
        for (I x : values) {
            if (mag(x) > bound-absolute) throw std::overflow_error("sum of absolute vertex weights");
            absolute += mag(x);
        }
        const int n = tree.size();
        if (!n) return;
        for (int i = 0; i < n; ++i) {
            const int v = tree.vertex_at(i), p = tree.parent(v);
            head[v] = p >= 0 && tree.position(p)+1 == i ? head[p] : v;
            end[head[v]] = i+1;
        }
        std::vector<I> f0(n), f1(weight);
        for (int i = n; i-- > 0;) {
            const int v = tree.vertex_at(i), p = tree.parent(v);
            if (p < 0) continue;
            const I m = std::max(f0[v],f1[v]);
            f0[p] += m; f1[p] += f0[v];
            if (head[v] == v) { skip[p] += m; take[p] += f0[v]; }
        }
        best = std::max(f0[root],f1[root]);
        while (width < values.size()) width *= 2;
        if (width > data.max_size()/2) throw std::length_error("dynamic tree independent set table");
        data.resize(2*width);
        for (int i = 0; i < n; ++i) data[width+i] = matrix(tree.vertex_at(i));
        for (std::size_t p = width; p-- > 1;) data[p] = mul(data[2*p],data[2*p+1]);
    }

    int size() const { return tree.size(); }
    I maximum() const { return best; }
    void set(int v,I x) {
        if (v < 0 || v >= size()) throw std::out_of_range("dynamic tree independent set vertex");
        const U rest = absolute-mag(weight[v]);
        if (mag(x) > bound-rest) throw std::overflow_error("sum of absolute vertex weights");
        absolute = rest+mag(x);
        auto old = chain(head[v]);
        take[v] -= weight[v];
        take[v] += x;
        weight[v] = x;
        while (true) {
            const int h = head[v], p = tree.parent(h);
            refresh(v);
            const auto now = chain(h);
            if (p < 0) { best = std::max(now.a,now.c); return; }
            if (old.a == now.a && old.c == now.c) return;
            const auto parent_old = chain(head[p]);
            skip[p] -= std::max(old.a,old.c);
            skip[p] += std::max(now.a,now.c);
            take[p] -= old.a;
            take[p] += now.a;
            old = parent_old;
            v = p;
        }
    }
};

} // namespace eez::daily
