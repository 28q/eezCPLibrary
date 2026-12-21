#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/tree/TreeEdgeCutMetrics.hpp
// https://28q.github.io/eezCPLibrary/daily/tree/TreeEdgeCutMetrics.hpp.html
#include "TreeDiameter.hpp"
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct TreeCutSideMetrics {
    std::size_t vertex_count;
    std::int64_t eccentricity,diameter;
    int farthest,diameter_start,diameter_end;
};

inline std::vector<std::array<TreeCutSideMetrics,2>> tree_edge_cut_metrics(
    int n,std::span<const TreeLengthEdge> edges) {
    using Id=std::size_t;
    using I=std::int64_t;
    using Side=TreeCutSideMetrics;
    if(n<0) throw std::invalid_argument("negative edge-cut forest size");
    struct Arc {int to;Id edge;unsigned at;};
    std::vector<std::vector<Arc>> graph(n);
    for(Id i=0;i<edges.size();++i) {
        auto [u,v,w]=edges[i];
        if(u<0 || u>=n || v<0 || v>=n) throw std::out_of_range("edge-cut forest endpoint");
        if(w<0) throw std::invalid_argument("negative edge-cut length");
        graph[u].push_back({v,i,0});graph[v].push_back({u,i,1});
    }
    auto add=[](I a,I b) {
        if(a>std::numeric_limits<I>::max()-b) throw std::overflow_error("edge-cut path length");
        return a+b;
    };
    auto base=[](int u){return Side{1,0,0,u,u,u};};
    auto candidate=[](Side& a,I d,int u,int v) {
        if(u>v) std::swap(u,v);
        if(d>a.diameter || (d==a.diameter && std::pair{u,v}<std::pair{a.diameter_start,a.diameter_end})) {
            a.diameter=d;a.diameter_start=u;a.diameter_end=v;
        }
    };
    auto farthest=[](Side& a,I d,int v) {
        if(d>a.eccentricity || (d==a.eccentricity && v<a.farthest)) {
            a.eccentricity=d;a.farthest=v;
        }
    };
    // The two inputs share just the center vertex. Cross paths go through it.
    auto combine=[&](Side a,const Side& b) {
        candidate(a,b.diameter,b.diameter_start,b.diameter_end);
        candidate(a,add(a.eccentricity,b.eccentricity),a.farthest,b.farthest);
        farthest(a,b.eccentricity,b.farthest);
        a.vertex_count+=b.vertex_count-1;
        return a;
    };
    auto extend=[&](Side a,int center,I length) {
        ++a.vertex_count;
        a.eccentricity=add(a.eccentricity,length);
        candidate(a,a.eccentricity,a.farthest,center);
        candidate(a,0,center,center);
        farthest(a,0,center);
        return a;
    };
    std::vector<int> order;
    std::vector<Id> parent_edge(n,edges.size());
    std::vector<unsigned> parent_side(n);
    std::vector<bool> seen(n);
    for(int s=0;s<n;++s) if(!seen[s]) {
        const Id start=order.size();
        seen[s]=true;order.push_back(s);
        for(Id i=start;i<order.size();++i) {
            const int u=order[i];
            for(auto [v,e,side]:graph[u]) if(e!=parent_edge[u]) {
                if(seen[v]) throw std::invalid_argument("edge-cut input must be a forest");
                seen[v]=true;
                parent_edge[v]=e;parent_side[v]=side^1U;order.push_back(v);
            }
        }
    }
    std::vector<std::array<Side,2>> out(edges.size());
    auto neighbor=[&](int u,Arc a) {
        return extend(out[a.edge][a.at^1U],u,edges[a.edge].length);
    };
    for(auto it=order.rbegin();it!=order.rend();++it) {
        const int u=*it;
        if(parent_edge[u]==edges.size()) continue;
        auto side=base(u);
        for(auto a:graph[u]) if(a.edge!=parent_edge[u]) side=combine(side,neighbor(u,a));
        out[parent_edge[u]][parent_side[u]]=side;
    }
    std::vector<Side> prefix;
    for(int u:order) {
        const auto& row=graph[u];
        prefix.resize(row.size()+1);
        prefix[0]=base(u);
        for(Id i=0;i<row.size();++i) prefix[i+1]=combine(prefix[i],neighbor(u,row[i]));
        auto suffix=base(u);
        for(Id i=row.size();i-->0;) {
            const auto a=row[i];
            out[a.edge][a.at]=combine(prefix[i],suffix);
            suffix=combine(neighbor(u,a),suffix);
        }
    }
    return out;
}

}  // namespace eez::daily
