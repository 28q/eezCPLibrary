#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/tree/TreeContourIndex.hpp
// https://28q.github.io/eezCPLibrary/daily/tree/TreeContourIndex.hpp.html

#include <algorithm>
#include <array>
#include <cstddef>
#include <limits>
#include <numeric>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

// Flatten a unit-weight tree into slots supporting distance-annulus queries
// with any commutative monoid. Each vertex update must update all its slots.
class TreeContourIndex {
    struct Record { int slot, begin, end, base; };
    struct Arc { int to, id, length; };
    struct Adj { std::array<Arc,3> arcs{}; int degree=0; };
    using Point=std::pair<int,int>; // distance from cut endpoint, vertex
    std::vector<int> slots_, distances;
    std::vector<std::vector<Record>> records;

public:
    TreeContourIndex(int n,std::span<const std::pair<int,int>> edges) {
        if (n<0 || (n==0 ? !edges.empty() : edges.size()!=std::size_t(n-1)))
            throw std::invalid_argument("tree size");
        if (n>std::numeric_limits<int>::max()/4)
            throw std::length_error("tree too large");
        if (!n) return;
        std::vector<int> degree(n),offset(n),used(n);
        for (auto [u,v] : edges) {
            if (u<0 || u>=n || v<0 || v>=n || u==v)
                throw std::invalid_argument("invalid tree edge");
            ++degree[u]; ++degree[v];
        }
        int size=n;
        for (int u=0;u<n;++u) {
            offset[u]=size;
            size+=std::max(0,degree[u]-3);
        }
        std::vector<Adj> graph(size);
        std::vector<bool> cut;
        auto edge=[&](int u,int v,int length) {
            const int id=int(cut.size());
            cut.push_back(false);
            graph[u].arcs[graph[u].degree++]={v,id,length};
            graph[v].arcs[graph[v].degree++]={u,id,length};
        };
        for (int u=0;u<n;++u) {
            int p=u;
            for (int j=0;j<degree[u]-3;++j) { edge(p,offset[u]+j,0); p=offset[u]+j; }
        }
        auto port=[&](int u) {
            int j=used[u]++;
            int k=std::min(j-1,degree[u]-3);
            return k<=0 ? u : offset[u]+k-1;
        };
        for (auto [u,v] : edges) edge(port(u),port(v),1);

        // Guarantee connectedness before traversing components by parent alone.
        {
            std::vector<bool> seen(size);
            std::vector<int> visit{0};
            seen[0]=true;
            for (std::size_t i=0;i<visit.size();++i) {
                int u=visit[i];
                for(int j=0;j<graph[u].degree;++j) {
                    int v=graph[u].arcs[j].to;
                    if (!seen[v]) { seen[v]=true; visit.push_back(v); }
                }
            }
            if (int(visit.size())!=size) throw std::invalid_argument("tree disconnected");
        }

        slots_.resize(n);
        std::iota(slots_.begin(),slots_.end(),0);
        distances.resize(n);
        records.resize(n);
        std::vector<int> parent(size), count(size), depth(size), order, pending{0};
        auto walk=[&](int start) {
            order.clear(); order.push_back(start);
            parent[start]=-1; depth[start]=0;
            for (std::size_t i=0;i<order.size();++i) {
                int u=order[i];
                for (int j=0;j<graph[u].degree;++j) {
                    auto [v,id,w]=graph[u].arcs[j];
                    if (cut[id] || v==parent[u]) continue;
                    parent[v]=u; depth[v]=depth[u]+w; order.push_back(v);
                }
            }
        };
        std::vector<Point> a,b;
        auto collect=[&](int endpoint,std::vector<Point>& out) {
            walk(endpoint);
            out.clear();
            for (int u : order) if (u<n) out.emplace_back(depth[u],u);
        };
        while (!pending.empty()) {
            int start=pending.back();
            pending.pop_back();
            walk(start);
            const int m=int(order.size());
            if (m==1) continue;
            int centroid=start;
            for(int i=m;i-- > 0;) {
                int u=order[i];
                count[u]=1;
                int big=0;
                for(int j=0;j<graph[u].degree;++j) {
                    auto [v,id,w]=graph[u].arcs[j];
                    if(!cut[id] && v!=parent[u]) {
                        count[u]+=count[v]; big=std::max(big,count[v]);
                    }
                }
                if(std::max(big,m-count[u])<=m/2) centroid=u;
            }
            Arc best{};
            int branch=0;
            for (int j=0;j<graph[centroid].degree;++j) {
                auto arc=graph[centroid].arcs[j];
                if (cut[arc.id]) continue;
                int s=arc.to==parent[centroid] ? m-count[centroid] : count[arc.to];
                if (s>branch) { best=arc; branch=s; }
            }
            cut[best.id]=true;
            collect(centroid,a);
            collect(best.to,b);
            if (!a.empty() && !b.empty()) {
                if (slots_.size()+a.size()+b.size()>std::size_t(std::numeric_limits<int>::max()))
                    throw std::length_error("too many contour slots");
                std::sort(a.begin(),a.end());
                std::sort(b.begin(),b.end());
                const int al=int(slots_.size()), bl=al+int(a.size()), br=bl+int(b.size());
                auto append=[&](const std::vector<Point>& side,int l,int r) {
                    for (auto [d,u] : side) {
                        records[u].push_back({int(slots_.size()),l,r,d+best.length});
                        slots_.push_back(u);
                        distances.push_back(d);
                    }
                };
                append(a,bl,br);
                append(b,al,bl);
            }
            if (a.size()>1) pending.push_back(centroid);
            if (b.size()>1) pending.push_back(best.to);
        }
    }

    std::span<const int> slots() const { return slots_; }

    template<class Emit>
    void for_each_position(int v,Emit emit) const {
        const auto& row=records.at(v);
        emit(v);
        for (auto [slot,begin,end,base] : row) emit(slot);
    }

    template<class Emit>
    void for_each_range(int v,long long l,long long r,Emit emit) const {
        const auto& row=records.at(v);
        if (r<=0 || l>=r) return;
        if (l<=0) emit(v,v+1);
        for (auto [slot,begin,end,base] : row) {
            if (r<=base) continue;
            auto first=distances.begin()+begin, last=distances.begin()+end;
            auto lo=l<=base ? first : std::lower_bound(first,last,l-base);
            auto hi=std::lower_bound(lo,last,r-base);
            if (lo!=hi) emit(int(lo-distances.begin()),int(hi-distances.begin()));
        }
    }
};

} // namespace eez::daily
