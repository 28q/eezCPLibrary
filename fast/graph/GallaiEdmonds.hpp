#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/graph/GallaiEdmonds.hpp
// https://28q.github.io/eezCPLibrary/fast/graph/GallaiEdmonds.hpp.html
#include <algorithm>
#include <climits>
#include <numeric>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::fast {

// Maximum-cardinality matching, tight Tutte barrier and sensitivity to a
// single missing or additional vertex. Edges retain their input IDs.
class GallaiEdmonds {
public:
    enum class Region { D, A, C };
private:
    using List = std::vector<int>;
    using Edge = std::pair<int,int>;
    struct Matching {
        List mate, id;
        explicit Matching(int n) : mate(n, -1), id(n, -1) {}
        void pair(int a, int b, int e) {
            mate[a] = b;
            mate[b] = a;
            id[a] = id[b] = e;
        }
        List edges(int omit = -1) const {
            List ans;
            for (int i = 0; i < int(mate.size()); ++i)
                if (i < mate[i] && i != omit && mate[i] != omit)
                    ans.push_back(id[i]);
            return ans;
        }
    };

    int n_, size_ = 0, odd_ = 0;
    Matching m_;
    List pred_, via_, part_;
    std::vector<Region> kind_;

    void check(int x) const {
        if (x < 0 || x >= n_) throw std::out_of_range("GallaiEdmonds: vertex");
    }

    // Flip an even alternating path. Blossom contractions redirect predecessor
    // pointers so that starting at any outer vertex works without expansion.
    void uncover(Matching& m, int x) const {
        int y = m.mate[x];
        while (y >= 0) {
            int v = pred_[y], next = m.mate[v];
            m.pair(y, v, via_[y]);
            y = next;
        }
        m.mate[x] = m.id[x] = -1;
    }

    bool search(const std::vector<std::vector<Edge>>& adj) {
        List base(n_), root(n_, -1), queue;
        std::iota(base.begin(), base.end(), 0);
        pred_.assign(n_, -1);
        via_.assign(n_, -1);
        auto outer = [&](int x, int r) {
            root[x] = r;
            queue.push_back(x);
        };
        for (int i = 0; i < n_; ++i) if (m_.mate[i] < 0) outer(i, i);

        List marked(n_, -1);
        int epoch = 0;
        auto meet = [&](int x, int y) {
            ++epoch;
            for (int a = base[x];; a = base[pred_[m_.mate[a]]]) {
                marked[a] = epoch;
                if (m_.mate[a] < 0) break;
            }
            int b = base[y];
            while (marked[b] != epoch) b = base[pred_[m_.mate[b]]];
            return b;
        };
        // Move toward common base b. For a former inner vertex its even
        // route uses the edge x-child in the opposite arm of the cycle.
        auto arm = [&](int x, int child, int edge, int b) {
            while (base[x] != b) {
                int y = m_.mate[x];
                marked[base[x]] = marked[base[y]] = epoch;
                pred_[x] = child;
                via_[x] = edge;
                child = y;
                edge = via_[y];
                x = pred_[y];
            }
        };

        for (int h = 0; h < int(queue.size()); ++h) {
            int x = queue[h];
            for (auto [y,e] : adj[x]) {
                if (base[x] == base[y] || m_.mate[x] == y) continue;
                if (root[y] < 0) {
                    if (pred_[y] >= 0) continue; // already inner
                    pred_[y] = x;
                    via_[y] = e;
                    outer(m_.mate[y], root[x]);
                } else if (root[x] != root[y]) {
                    uncover(m_, x);
                    uncover(m_, y);
                    m_.pair(x, y, e);
                    return true;
                } else {
                    int b = meet(x,y);
                    ++epoch;
                    arm(x, y, e, b);
                    arm(y, x, e, b);
                    for (int i = 0; i < n_; ++i) if (marked[base[i]] == epoch) {
                        base[i] = b;
                        if (root[i] < 0) outer(i, root[x]);
                    }
                }
            }
        }

        // Every outer block is odd, and none touch an outer block or an
        // unreached vertex. The inner vertices form a tight barrier.
        List index(n_, -1);
        part_.assign(n_, -1);
        kind_.assign(n_, Region::C);
        for (int x = 0; x < n_; ++x) {
            if (root[x] >= 0) {
                kind_[x] = Region::D;
                int& a = index[base[x]];
                if (a < 0) a = odd_++;
                part_[x] = a;
            } else if (pred_[x] >= 0) kind_[x] = Region::A;
        }
        return false;
    }

public:
    GallaiEdmonds(int n, const std::vector<Edge>& edges) : n_(n), m_(std::max(0,n)) {
        if (n < 0) throw std::invalid_argument("GallaiEdmonds: vertex count");
        if (edges.size() > INT_MAX) throw std::length_error("GallaiEdmonds: edges");
        std::vector<std::vector<Edge>> adj(n);
        for (int e = 0; e < int(edges.size()); ++e) {
            auto [u,v] = edges[e];
            check(u);
            check(v);
            if (u == v) continue;
            adj[u].emplace_back(v,e);
            adj[v].emplace_back(u,e);
            if (m_.mate[u] < 0 && m_.mate[v] < 0) {
                m_.pair(u,v,e);
                ++size_;
            }
        }
        while (search(adj)) ++size_;
    }

    int size() const { return size_; }
    List matching() const { return m_.edges(); }
    Region region(int v) const { check(v); return kind_[v]; }
    int odd_parts() const { return odd_; }
    int odd_part(int v) const { check(v); return part_[v]; }
    List barrier() const {
        List out;
        for (int v = 0; v < n_; ++v) if (kind_[v] == Region::A) out.push_back(v);
        return out;
    }
    int without(int v) const { return size_ - (region(v) != Region::D); }
    List matching_without(int v) const {
        if (region(v) != Region::D) return m_.edges(v);
        Matching copy = m_;
        uncover(copy, v);
        return copy.edges();
    }
    // Add one new vertex, with the given neighbors among original vertices.
    int with_new_vertex(const List& neighbors) const {
        bool can = false;
        for (int v : neighbors) if (region(v) == Region::D) can = true;
        return size_ + can;
    }
};
} // namespace eez::fast
