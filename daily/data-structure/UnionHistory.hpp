#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/UnionHistory.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/UnionHistory.hpp.html

#include <bit>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

// Prefix 0 has no edges. Every attempted union consumes a prefix step.
class UnionHistory {
    int n_, attempts_;
    std::vector<std::vector<int>> up;
    std::vector<int> time, sizes, depth, root;

    void check_vertex(int v) const {
        if (v < 0 || v >= n_) throw std::out_of_range("invalid vertex");
    }

public:
    UnionHistory(int n, std::span<const std::pair<int,int>> attempts)
        : n_(n), attempts_(0) {
        if (n < 0) throw std::invalid_argument("negative vertex count");
        if (n > std::numeric_limits<int>::max()/2 ||
            attempts.size() > std::size_t(std::numeric_limits<int>::max()))
            throw std::length_error("union history too large");
        attempts_ = int(attempts.size());
        std::vector<int> parent(n,-1), node(n);
        up.emplace_back(n,-1);
        time.assign(n,0);
        sizes.assign(n,1);
        for (int v=0; v<n; ++v) node[v]=v;
        auto leader = [&](int v) {
            int r=v;
            while (parent[r]>=0) r=parent[r];
            while (v!=r) {
                int p=parent[v]; parent[v]=r; v=p;
            }
            return r;
        };
        for (int i=0; i<attempts_; ++i) {
            auto [u,v]=attempts[i];
            check_vertex(u); check_vertex(v);
            int a=leader(u), b=leader(v);
            if (a==b) continue;
            if (parent[a]>parent[b]) std::swap(a,b);
            const int created=int(time.size());
            up[0][node[a]]=up[0][node[b]]=created;
            up[0].push_back(-1);
            time.push_back(i+1);
            parent[a]+=parent[b];
            parent[b]=a;
            node[a]=created;
            sizes.push_back(-parent[a]);
        }
        const int nodes=int(time.size());
        depth.resize(nodes);
        root.resize(nodes);
        for (int v=nodes; v-- > 0;) {
            int p=up[0][v];
            root[v]=p<0 ? v : root[p];
            depth[v]=p<0 ? 0 : depth[p]+1;
        }
        const int levels=std::bit_width(unsigned(nodes));
        for (int k=1; k<levels; ++k) {
            up.emplace_back(nodes,-1);
            for (int v=0; v<nodes; ++v) {
                int p=up[k-1][v];
                if (p>=0) up[k][v]=up[k-1][p];
            }
        }
    }

    // Opaque ID: two vertices are connected at the same prefix iff equal.
    int component(int v, int prefix) const {
        check_vertex(v);
        if (prefix<0 || prefix>attempts_) throw std::out_of_range("invalid prefix");
        for (int k=int(up.size()); k-- > 0;) {
            int p=up[k][v];
            if (p>=0 && time[p]<=prefix) v=p;
        }
        return v;
    }
    int component_size(int v, int prefix) const {
        return sizes[component(v,prefix)];
    }
    std::optional<int> first_connected(int u, int v) const {
        check_vertex(u); check_vertex(v);
        if (root[u]!=root[v]) return std::nullopt;
        if (depth[u]<depth[v]) std::swap(u,v);
        const unsigned delta=depth[u]-depth[v];
        for (int k=int(up.size()); k-- > 0;)
            if ((delta>>k)&1u) u=up[k][u];
        if (u==v) return time[u];
        for (int k=int(up.size()); k-- > 0;)
            if (up[k][u]!=up[k][v]) {
                u=up[k][u];
                v=up[k][v];
            }
        return time[up[0][u]];
    }
};

} // namespace eez::daily
