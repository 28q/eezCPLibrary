#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/graph/ForestPortalDistanceIndex.hpp
// https://28q.github.io/eezCPLibrary/fast/graph/ForestPortalDistanceIndex.hpp.html
#include "../../daily/data-structure/UnionFind.hpp"
#include "../../daily/tree/HeavyLightDecomposition.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::fast {

struct ForestPortalEdge { int u,v; std::uint64_t weight; };
struct ForestPortalQuery { int u,v; };
struct ForestPortalDistanceOptions { std::size_t max_distance_cells=8000000; };

class ForestPortalDistanceIndex {
public:
    using Distance=__uint128_t;
    using Result=std::optional<Distance>;

private:
    static constexpr Distance inf=Distance{1}<<126;
    struct Arc { int v;std::uint64_t weight; };

    int n_;
    std::vector<int> portal_,id_,component_;
    std::vector<Distance> depth_,raw_,full_,core_;
    std::optional<eez::daily::HeavyLightDecomposition> tree_;

    static Distance sum(Distance a,Distance b) {
        // Each finite operand is below inf, so even the sum cannot wrap.
        return std::min(inf,a+b);
    }
    static Result get(Distance x) { return x==inf?std::nullopt:Result{x}; }

    void check_vertex(int v) const {
        if (v<0||v>=n_) throw std::out_of_range("forest portal vertex");
    }
    std::size_t vertices() const { return static_cast<std::size_t>(n_); }
    std::size_t k() const { return portal_.size(); }

    Distance tree_dist(int u,int v) const {
        if (component_[u]<0||component_[u]!=component_[v]) return inf;
        const int w=tree_->lca(u,v);
        return depth_[u]+depth_[v]-2*depth_[w];
    }

    static void transport(std::span<Distance> d,std::span<const int> order,
                          std::span<const int> parent,std::span<const std::uint64_t> edge) {
        for (std::size_t i=order.size();i--;) {
            const int u=order[i],p=parent[u];
            if (p>=0) d[p]=std::min(d[p],sum(d[u],edge[u]));
        }
        for (const int u:order) {
            const int p=parent[u];
            if (p>=0) d[u]=std::min(d[u],sum(d[p],edge[u]));
        }
    }

    std::vector<Distance> closure(std::span<const unsigned char> blocked) const {
        auto d=core_;
        const auto width=k();
        for (std::size_t c=0;c<width;++c) {
            if (!blocked.empty()&&blocked[c]) continue;
            const auto* row=d.data()+c*width;
            for (std::size_t u=0;u<width;++u) {
                const auto through=d[u*width+c];
                if (through==inf) continue;
                auto* out=d.data()+u*width;
                for (std::size_t v=0;v<width;++v)
                    out[v]=std::min(out[v],sum(through,row[v]));
            }
        }
        return d;
    }

    Distance bare_leg(int u,std::size_t p) const {
        if (id_[u]<0) return raw_[p*vertices()+u];
        return static_cast<std::size_t>(id_[u])==p?0:inf;
    }

    Result with_blocks(int u,int v,std::span<const unsigned char> blocked,
                       std::span<const Distance> d) const {
        if ((id_[u]>=0&&blocked[id_[u]])||(id_[v]>=0&&blocked[id_[v]])) return std::nullopt;
        if (u==v) return Distance{0};
        auto best=tree_dist(u,v);
        const auto first=[&](int x){return id_[x]<0?std::size_t{0}:static_cast<std::size_t>(id_[x]);};
        const auto last=[&](int x){return id_[x]<0?k():static_cast<std::size_t>(id_[x])+1;};
        for (auto a=first(u);a<last(u);++a) {
            if (blocked[a]) continue;
            const auto left=bare_leg(u,a);
            if (left==inf) continue;
            for (auto b=first(v);b<last(v);++b) if (!blocked[b]) {
                const auto path=sum(sum(left,d[a*k()+b]),bare_leg(v,b));
                best=std::min(best,path);
            }
        }
        return get(best);
    }

public:
    ForestPortalDistanceIndex(int n,std::span<const ForestPortalEdge> edges,
                              std::span<const int> portals,ForestPortalDistanceOptions options={})
        : n_(n) {
        if (n<0) throw std::invalid_argument("negative forest portal vertex count");
        if (n==std::numeric_limits<int>::max())
            throw std::length_error("forest portal synthetic root");
        id_.assign(n,-1);
        for (int v:portals) {
            check_vertex(v);
            if (id_[v]>=0) throw std::invalid_argument("duplicate forest portal");
            id_[v]=static_cast<int>(portal_.size());
            portal_.push_back(v);
        }
        const auto width=k(),size=vertices(),cap=options.max_distance_cells;
        if (width&&(width>cap/width||width>(cap-width*width)/2/size))
            throw std::length_error("forest portal distance-cell budget");
        core_.assign(width*width,inf);
        for (std::size_t i=0;i<width;++i) core_[i*width+i]=0;

        std::vector<std::vector<Arc>> forest(n),attach(width);
        std::vector<std::pair<int,int>> tree_edges;
        tree_edges.reserve(n);
        eez::daily::UnionFind uf(n);
        for (const auto [u,v,w]:edges) {
            check_vertex(u);check_vertex(v);
            if (u==v) continue; // A nonnegative self-loop cannot improve a walk.
            const int a=id_[u],b=id_[v];
            if (a<0&&b<0) {
                if (!uf.merge(u,v)) throw std::invalid_argument("non-portals must induce a forest");
                tree_edges.emplace_back(u,v);
                forest[u].push_back({v,w});
                forest[v].push_back({u,w});
            } else if (a<0) attach[b].push_back({u,w});
            else if (b<0) attach[a].push_back({v,w});
            else {
                auto& x=core_[static_cast<std::size_t>(a)*width+b];
                x=std::min(x,Distance(w));
                core_[static_cast<std::size_t>(b)*width+a]=x;
            }
        }
        component_.assign(n,-1);
        depth_.resize(n);
        std::vector<int> order,parent(n,-1);
        std::vector<std::uint64_t> weight(n);
        order.reserve(n-width);
        for (int s=0;s<n;++s) {
            if (id_[s]>=0) {
                tree_edges.emplace_back(n,s);
                continue;
            }
            if (component_[s]>=0) continue;
            const auto first=order.size();
            component_[s]=s;
            order.push_back(s);
            tree_edges.emplace_back(n,s);
            for (auto i=first;i<order.size();++i) {
                const int u=order[i];
                for (auto [v,w]:forest[u]) if (component_[v]<0) {
                    component_[v]=s;
                    parent[v]=u;weight[v]=w;
                    depth_[v]=depth_[u]+w;
                    order.push_back(v);
                }
            }
        }
        tree_.emplace(n+1,tree_edges,n);

        raw_.assign(width*size,inf);
        full_.assign(width*size,inf);
        // raw rows reach the forest without another portal. The last
        // attachment into a portal completes one transfer edge.
        for (std::size_t a=0;a<width;++a) {
            auto row=std::span<Distance>(raw_).subspan(a*size,size);
            for (auto [u,w]:attach[a]) row[u]=std::min(row[u],Distance(w));
            transport(row,order,parent,weight);
            for (std::size_t b=0;b<width;++b)
                for (auto [u,w]:attach[b]) core_[a*width+b]=std::min(core_[a*width+b],sum(row[u],w));
        }
        const auto d=closure({});
        // Choose the last portal of a full shortest path as the forest seed.
        for (std::size_t a=0;a<width;++a) {
            auto row=std::span<Distance>(full_).subspan(a*size,size);
            for (std::size_t b=0;b<width;++b) {
                row[portal_[b]]=d[a*width+b];
                for (auto [u,w]:attach[b]) row[u]=std::min(row[u],sum(d[a*width+b],w));
            }
            transport(row,order,parent,weight);
        }
    }

    int size() const { return n_; }
    std::size_t portal_count() const { return k(); }

    Result distance(int u,int v) const {
        check_vertex(u);check_vertex(v);
        if (id_[u]>=0) return get(full_[static_cast<std::size_t>(id_[u])*vertices()+v]);
        if (id_[v]>=0) return get(full_[static_cast<std::size_t>(id_[v])*vertices()+u]);
        auto best=tree_dist(u,v);
        for (std::size_t a=0;a<k();++a) {
            const auto* row=full_.data()+a*vertices();
            best=std::min(best,sum(row[u],row[v]));
        }
        return get(best);
    }

    // Recompute only the portal closure. All answers use the same blocked set.
    // Blocked vertices must be portals, and a blocked endpoint is unreachable.
    std::vector<Result> distances_avoiding(std::span<const ForestPortalQuery> queries,
                                           std::span<const int> blocked_portals) const {
        std::vector<unsigned char> blocked(k());
        for (int v:blocked_portals) {
            check_vertex(v);
            if (id_[v]<0) throw std::invalid_argument("only portals can be blocked");
            blocked[id_[v]]=1;
        }
        std::vector<Result> out;
        out.reserve(queries.size());
        if (blocked_portals.empty()) {
            for (auto [u,v]:queries) out.push_back(distance(u,v));
        } else {
            for (auto [u,v]:queries) {check_vertex(u);check_vertex(v);}
            if (queries.empty()) return out;
            const auto d=closure(blocked);
            for (auto [u,v]:queries) out.push_back(with_blocks(u,v,blocked,d));
        }
        return out;
    }
};

} // namespace eez::fast
