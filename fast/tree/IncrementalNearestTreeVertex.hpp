#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/tree/IncrementalNearestTreeVertex.hpp
// https://28q.github.io/eezCPLibrary/fast/tree/IncrementalNearestTreeVertex.hpp.html
#include "LinearVertexDecomposition.hpp"
#include <cstdint>
#include <optional>

namespace eez::fast {

class IncrementalNearestTreeVertex {
public:
    struct Hit { int vertex; std::int64_t distance; };

private:
    using Forest = vertex_decomposition_detail::Forest;
    // Schieber-Vishkin LCA on the original forest. Each strip consists of
    // vertices with the same inlabel. Only same-component pairs are queried.
    std::vector<int> parent_, depth_, head_, up_;
    std::vector<unsigned> label_, mask_;
    std::vector<std::pair<int,int>> best_;
    std::vector<bool> active_;

    static unsigned low(unsigned x) { return x & -x; }

    // The first vertex of the common strip encountered when climbing from v.
    int enter(int v, unsigned strip) const {
        if (low(label_[v]) == strip) return v;
        unsigned child = std::bit_floor(mask_[v] & (strip-1));
        unsigned id = (label_[v] & -(child << 1)) | child;
        return parent_[head_[id]];
    }
    int distance(int u, int v) const {
        unsigned split = std::bit_floor(label_[u] ^ label_[v]);
        unsigned strip = low(mask_[u] & mask_[v] & (split ? -split : ~0u));
        int a = enter(u,strip), b = enter(v,strip);
        int d = std::min(depth_[a],depth_[b]);
        return (depth_[u]-d) + (depth_[v]-d);
    }

    explicit IncrementalNearestTreeVertex(Forest f)
        : depth_(f.order.size()), head_(f.order.size()+1),
          label_(f.order.size()), mask_(f.order.size()),
          best_(f.order.size(),{int(f.order.size()),-1}), active_(f.order.size()) {
        up_ = vertex_decomposition_detail::Ranking(f).up;
        parent_ = std::move(f.parent);
        unsigned timer = 0;
        for (int v : f.order) label_[v] = ++timer;
        // In each subtree select the preorder number with largest lowbit.
        for (auto it=f.order.rbegin(); it!=f.order.rend(); ++it) {
            int v=*it, p=parent_[v];
            head_[label_[v]] = v;
            if (p != -1 && low(label_[v]) > low(label_[p])) label_[p] = label_[v];
        }
        for (int v : f.order) {
            int p = parent_[v];
            if (p != -1) {
                depth_[v] = depth_[p]+1;
                mask_[v] = mask_[p];
            }
            mask_[v] |= low(label_[v]);
        }
    }

public:
    IncrementalNearestTreeVertex(int n, std::span<const std::pair<int,int>> edges)
        : IncrementalNearestTreeVertex(Forest(n,edges)) {}

    bool active(int v) const { return active_.at(v); }
    bool activate(int v) {
        if (active(v)) return false;
        active_[v] = true;
        for (int c=v; c!=-1; c=up_[c])
            best_[c] = std::min(best_[c],std::pair{distance(v,c),v});
        return true;
    }
    std::optional<Hit> nearest(int v) const {
        if (active(v)) return Hit{v,0};
        std::optional<Hit> ans;
        for (int c=v; c!=-1; c=up_[c]) {
            auto [d,w] = best_[c];
            if (w == -1) continue;
            std::int64_t cost = std::int64_t(d) + distance(v,c);
            if (!ans || cost < ans->distance || (cost == ans->distance && w < ans->vertex))
                ans = Hit{w,cost};
        }
        return ans;
    }
};

} // namespace eez::fast
