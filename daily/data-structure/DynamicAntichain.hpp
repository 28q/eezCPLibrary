#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/DynamicAntichain.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/DynamicAntichain.hpp.html
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {

// Maximum-weight antichain in a rooted forest (the empty set is allowed).
class DynamicMaximumWeightAntichain {
    using Weight = long long;
    struct Map { Weight a = 0, b = 0; };
    static Map compose(Map f, Map g) {
        return {std::max(f.a, f.b + g.a), f.b + g.b};
    }
    std::vector<int> parent, head, pos, end;
    std::vector<Weight> weight, light;
    std::size_t size = 1;
    std::vector<Map> tree;
    std::vector<int> chain;
    Weight total = 0;

    Map node(int v) const {
        return {std::max(weight[v], light[v]), light[v]};
    }
    Weight query(std::size_t l, std::size_t r) const {
        Map left, right;
        for (l += size, r += size; l < r; l /= 2, r /= 2) {
            if (l % 2) left = compose(left, tree[l++]);
            if (r % 2) right = compose(tree[--r], right);
        }
        return compose(left, right).a;
    }
    void pull(std::size_t i) {
        // Maps of different chains can represent overlapping subtrees.
        // Never compose them; no chain query uses a mixed segment.
        if (chain[2*i] == chain[2*i+1] && chain[2*i] >= 0) {
            chain[i] = chain[2*i];
            tree[i] = compose(tree[2*i], tree[2*i+1]);
        }
    }
    void write(int v) {
        std::size_t i = size + pos[v];
        tree[i] = node(v);
        for (i /= 2; i; i /= 2)
            pull(i);
    }
public:
    // parent[v] == -1 for roots. Sum of positive weights must fit in Weight.
    DynamicMaximumWeightAntichain(const std::vector<int>& parents,
                                  const std::vector<Weight>& weights)
        : parent(parents), head(parent.size()), pos(parent.size()),
          end(parent.size()), weight(weights), light(parent.size()) {
        if (parent.size() > std::size_t(std::numeric_limits<int>::max()))
            throw std::length_error("too many vertices");
        const int n = int(parent.size());
        if (weight.size() != parent.size())
            throw std::invalid_argument("parent and weight sizes differ");
        std::vector<std::vector<int>> children(n);
        std::vector<int> order;
        for (int v = 0; v < n; ++v) {
            int p = parent[v];
            if (p == -1) order.push_back(v);
            else if (0 <= p && p < n) children[p].push_back(v);
            else throw std::invalid_argument("invalid parent");
        }
        int roots = int(order.size());
        for (int i = 0; i < int(order.size()); ++i)
            for (int c : children[order[i]]) order.push_back(c);
        if (int(order.size()) != n)
            throw std::invalid_argument("parent cycle");
        std::vector<int> sub(n, 1), heavy(n, -1);
        std::vector<Weight> dp(n);
        for (int i = n; i-- > 0;) {
            int v = order[i];
            for (int c : children[v]) {
                sub[v] += sub[c];
                light[v] += dp[c];
                if (heavy[v] == -1 || sub[heavy[v]] < sub[c])
                    heavy[v] = c;
            }
            dp[v] = std::max(weight[v], light[v]);
            if (heavy[v] != -1) light[v] -= dp[heavy[v]];
        }
        for (int i = 0; i < roots; ++i) total += dp[order[i]];
        int cur = 0;
        for (int v : order) {
            if (parent[v] != -1 && heavy[parent[v]] == v) continue;
            for (int x = v; x != -1; x = heavy[x]) {
                head[x] = v;
                pos[x] = cur++;
            }
            end[v] = cur;
        }
        while (size < parent.size()) size *= 2;
        tree.resize(2 * size);
        chain.assign(2 * size, -1);
        for (int v = 0; v < n; ++v) {
            tree[size + pos[v]] = node(v);
            chain[size + pos[v]] = head[v];
        }
        for (std::size_t i = size - 1; i; --i) pull(i);
    }

    void set_weight(int v, Weight w) {
        assert(0 <= v && v < int(parent.size()));
        weight[v] = w;
        while (v != -1) {
            int h = head[v];
            Weight old = best_subtree(h);
            write(v);
            Weight delta = best_subtree(h) - old;
            if (delta == 0) break;
            v = parent[h];
            if (v == -1) total += delta;
            else light[v] += delta;
        }
    }
    Weight best_subtree(int v) const {
        assert(0 <= v && v < int(parent.size()));
        return query(pos[v], end[head[v]]);
    }
    Weight best_all() const { return total; }
};

} // namespace eez::daily
