#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/tree/ForestTypes.hpp
// https://28q.github.io/eezCPLibrary/fast/tree/ForestTypes.hpp.html
#include <algorithm>
#include <climits>
#include <cstdint>
#include <map>
#include <optional>
#include <stdexcept>
#include <tuple>
#include <utility>
#include <vector>

namespace eez::fast {

// Compare type IDs only for one method on the same instance.
// Counts are automorphism group sizes modulo mod (including composite mod).
class ForestTypes {
public:
    struct Info { int type; std::uint32_t count; };
private:
    using U = std::uint32_t;
    using Label = std::pair<int,int>;
    using List = std::vector<int>;
    int n_, types_;
    U mod_;
    List parent_;
    std::vector<List> children_;
    std::vector<Info> sub_, pinned_, free_;

    U mul(U x, U y) const { return std::uint64_t(x) * y % mod_; }
    void check(int x) const {
        if (x < 0 || x >= n_) throw std::out_of_range("ForestTypes: vertex");
    }

    List orient() {
        int m = int(parent_.size());
        List order;
        order.reserve(m);
        children_.clear();
        children_.resize(m);
        for (int i = 0; i < m; ++i) {
            if (parent_[i] < 0) order.push_back(i);
            else children_[parent_[i]].push_back(i);
        }
        for (int i = 0; i < int(order.size()); ++i)
            for (int u : children_[order[i]]) order.push_back(u);
        if (int(order.size()) != m) throw std::invalid_argument("ForestTypes: cycle");
        return order;
    }

    // For two centroids the virtual root records the original edge color.
    int classify(const List& order, const List& color, const List& edge,
                 std::vector<Info>& info) {
        using Key = std::tuple<bool,int,std::vector<Label>>;
        std::map<Key,int> classes;
        info.resize(order.size());
        auto label = [&](int x) { return Label{edge[x], info[x].type}; };
        for (auto it = order.rbegin(); it != order.rend(); ++it) {
            int v = *it;
            List& c = children_[v];
            std::sort(c.begin(), c.end(), [&](int a, int b) {
                return std::pair{label(a), a} < std::pair{label(b), b};
            });
            std::vector<Label> parts;
            parts.reserve(c.size());
            U ways = 1 % mod_, same = 0;
            for (int u : c) {
                if (parts.empty() || parts.back() != label(u)) same = 0;
                ways = mul(ways, mul(++same, info[u].count));
                parts.push_back(label(u));
            }
            auto pos = classes.try_emplace(Key{v >= n_, color[v], std::move(parts)},
                                           int(classes.size())).first;
            info[v] = {pos->second, ways};
        }
        return int(classes.size());
    }

    void center(const List& order, List& color, List& edge) {
        List size(n_, 1), roots;
        for (auto i = order.rbegin(); i != order.rend(); ++i) {
            if (parent_[*i] >= 0) size[parent_[*i]] += size[*i];
            else roots.push_back(*i);
        }
        // Walk down the unique strictly-heavy side from each given root.
        for (int root : roots) {
            int v = root, twin = -1;
            for (;;) {
                int next = -1;
                for (int x : children_[v]) {
                    if (2 * size[x] > size[root]) next = x;
                    if (2 * size[x] == size[root]) twin = x;
                }
                if (next < 0) break;
                v = next;
            }
            int p = -1, w = 0, x = v;
            while (x >= 0) {
                int y = parent_[x];
                std::swap(w, edge[x]);
                parent_[x] = p;
                p = x;
                x = y;
            }
            if (twin >= 0) {
                parent_[v] = parent_[twin] = int(parent_.size());
                color.push_back(edge[twin]);
                edge[twin] = 0;
                parent_.push_back(-1);
                edge.push_back(0);
            }
        }
    }

    // Pinned types follow the unique path from a centroid root. Compute
    // stabilizers without dividing by the possibly nonunit orbit size.
    void pin(const List& order, const List& edge, const std::vector<Info>& shape) {
        std::map<std::tuple<int,int,int>,int> orbit;
        pinned_.resize(order.size());
        free_.resize(order.size());
        U one = 1 % mod_;
        std::vector<U> outside(order.size(), one), prefix;
        for (int v : order) {
            int p = parent_[v];
            free_[v] = p < 0 ? shape[v] : free_[p];
            auto key = std::tuple{p < 0 ? -1 : pinned_[p].type, edge[v], shape[v].type};
            int id = orbit.try_emplace(key, int(orbit.size())).first->second;
            pinned_[v] = {id, mul(outside[v], shape[v].count)};
            const List& c = children_[v];
            auto same = [&](int a, int b) {
                return edge[a] == edge[b] && shape[a].type == shape[b].type;
            };
            int d = int(c.size());
            prefix.resize(d + 1);
            prefix[0] = outside[v];
            U rank = 0;
            for (int i = 0; i < d; ++i) {
                if (i == 0 || !same(c[i - 1], c[i])) rank = 0;
                prefix[i + 1] = mul(prefix[i], mul(++rank, shape[c[i]].count));
            }
            // Omitting the last factor of a group of k leaves (k-1)!.
            U suffix = one;
            for (int r = d; r > 0;) {
                int l = r - 1;
                while (l && same(c[l - 1], c[r - 1])) --l;
                U out = mul(prefix[r - 1], suffix);
                for (int i = l; i < r; ++i) {
                    outside[c[i]] = out;
                    suffix = mul(suffix, mul(U(i - l + 1), shape[c[i]].count));
                }
                r = l;
            }
        }
    }

public:
    // parent[v] = -1 at roots; their incoming edge colors are ignored.
    ForestTypes(List parent, List color, List edge, U mod)
        : mod_(mod), parent_(std::move(parent)) {
        if (parent_.size() != color.size() || color.size() != edge.size() || !mod)
            throw std::invalid_argument("ForestTypes: shape or modulus");
        if (color.size() > INT_MAX / 2) throw std::length_error("ForestTypes: size");
        n_ = int(color.size());
        for (int p : parent_) if (p != -1) check(p);
        List order = orient();
        types_ = classify(order, color, edge, sub_);
        center(order, color, edge);
        order = orient();
        std::vector<Info> shape;
        classify(order, color, edge, shape);
        pin(order, edge, shape);
    }

    int subtree_types() const { return types_; }
    Info subtree(int v) const { check(v); return sub_[v]; }
    Info rooted(int v) const { check(v); return pinned_[v]; }
    Info component(int v) const { check(v); return free_[v]; }

    // Witness for isomorphism of entire components, mapping u to v.
    // All positions outside the source component are -1.
    std::optional<List> mapping(int u, int v) const {
        if (rooted(u).type != rooted(v).type) return std::nullopt;
        List ans(n_, -1), a(parent_.size(), -1), b(parent_.size(), -1);
        auto mark = [&](int x, List& next) {
            while (parent_[x] >= 0) {
                next[parent_[x]] = x;
                x = parent_[x];
            }
            return x;
        };
        std::vector<Label> jobs;
        jobs.emplace_back(mark(u, a), mark(v, b));
        while (!jobs.empty()) {
            auto [x,y] = jobs.back();
            jobs.pop_back();
            if (x < n_) ans[x] = y;
            const List& l = children_[x];
            const List& r = children_[y];
            int d = int(l.size()), s = -1, t = -1;
            if (a[x] >= 0) {
                for (int i = 0; i < d; ++i) {
                    if (l[i] == a[x]) s = i;
                    if (r[i] == b[y]) t = i;
                }
            }
            for (int i = 0; i < d; ++i)
                jobs.emplace_back(l[i], r[i == s ? t : i == t ? s : i]);
        }
        return ans;
    }
};
} // namespace eez::fast
