#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/PersistentUnionFind.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/PersistentUnionFind.hpp.html
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

class PersistentUnionFind {
    using Index = std::uint32_t;
    struct Node { Index child[2]{}; int value = -1; };
    std::vector<Node> nodes_{Node{}};
    std::vector<Index> roots_{0};
    int n_;

    void vertex(int x) const {
        if (x < 0 || x >= n_) throw std::out_of_range("PersistentUnionFind vertex");
    }
    int read(Index p, int x) const {
        int l = 0, r = n_;
        while (p && r - l > 1) {
            int m = l + (r - l) / 2;
            if (x < m) { p = nodes_[p].child[0]; r = m; }
            else { p = nodes_[p].child[1]; l = m; }
        }
        return nodes_[p].value;
    }
    Index write(Index p, int l, int r, int x, int value) {
        if (nodes_.size() > std::numeric_limits<Index>::max())
            throw std::length_error("PersistentUnionFind node index");
        Node next = nodes_[p];
        if (r - l == 1) next.value = value;
        else {
            int m = l + (r - l) / 2;
            if (x < m) next.child[0] = write(next.child[0], l, m, x, value);
            else next.child[1] = write(next.child[1], m, r, x, value);
        }
        if (nodes_.size() > std::numeric_limits<Index>::max())
            throw std::length_error("PersistentUnionFind node index");
        nodes_.push_back(next);
        return static_cast<Index>(nodes_.size() - 1);
    }
    int root_in(Index p, int x) const {
        int a;
        while ((a = read(p, x)) >= 0) x = a;
        return x;
    }

public:
    using Version = std::size_t;
    explicit PersistentUnionFind(int n) : n_(n) {
        if (n < 0) throw std::invalid_argument("PersistentUnionFind size");
    }
    int size() const { return n_; }
    Version versions() const { return roots_.size(); }
    int leader(Version v, int x) const {
        vertex(x);
        return root_in(roots_.at(v), x);
    }
    bool same(Version v, int x, int y) const { return leader(v, x) == leader(v, y); }
    int component_size(Version v, int x) const {
        vertex(x);
        auto p = roots_.at(v);
        return -read(p, root_in(p, x));
    }
    Version unite(Version v, int x, int y) {
        vertex(x); vertex(y);
        auto p = roots_.at(v);
        x = root_in(p, x); y = root_in(p, y);
        if (x != y) {
            int sx = read(p, x), sy = read(p, y);
            if (sx > sy) std::swap(x, y);
            p = write(p, 0, n_, x, sx + sy);
            p = write(p, 0, n_, y, x);
        }
        roots_.push_back(p);
        return roots_.size() - 1;
    }
};

} // namespace eez::daily
