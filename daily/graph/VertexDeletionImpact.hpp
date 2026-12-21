#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/VertexDeletionImpact.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/VertexDeletionImpact.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct VertexDeletionPiece { int size;std::uint64_t mass; };
struct VertexDeletionImpact {
    int remaining_components=0,largest_remaining=0;
    std::uint64_t largest_remaining_mass=0,newly_separated_pairs=0;
    std::vector<VertexDeletionPiece> pieces;
};

inline std::vector<VertexDeletionImpact> vertex_deletion_impact(
    int n,std::span<const std::pair<int,int>> edges,std::span<const std::uint64_t> vertex_mass={}) {
    using U=std::uint64_t;
    using Id=std::size_t;
    if(n<0 || (!vertex_mass.empty() && vertex_mass.size()!=static_cast<Id>(n)))
        throw std::invalid_argument("invalid vertex-deletion size");
    U sum=0;
    auto mass=[&](int v){return vertex_mass.empty()?U{1}:vertex_mass[v];};
    for(int v=0;v<n;++v) {
        const U x=mass(v);
        if(x>std::numeric_limits<U>::max()-sum) throw std::overflow_error("vertex-deletion mass sum");
        sum+=x;
    }
    std::vector<std::vector<Id>> g(n);
    for(Id i=0;i<edges.size();++i) {
        const auto [u,v]=edges[i];
        if(u<0 || u>=n || v<0 || v>=n) throw std::out_of_range("vertex-deletion edge endpoint");
        if(u!=v) {g[u].push_back(i);g[v].push_back(i);}
    }
    struct Frame {int v;Id next;};
    std::vector<Frame> stack;
    std::vector<int> tin(n,-1),low(n),size(n,1),root(n),parent(n,-1);
    std::vector<Id> incoming(n,edges.size());
    std::vector<U> subtree_mass(n);
    std::vector<VertexDeletionImpact> result(n);
    int time=0,components=0,largest_size=0,second_size=0,size_root=-1,mass_root=-1;
    U largest_mass=0,second_mass=0;
    for(int s=0;s<n;++s) if(tin[s]<0) {
        ++components;
        low[s]=tin[s]=time++;root[s]=s;subtree_mass[s]=mass(s);
        stack.push_back({s,0});
        while(!stack.empty()) {
            auto& [u,j]=stack.back();
            if(j<g[u].size()) {
                const Id id=g[u][j++];
                if(id==incoming[u]) continue;
                const auto [a,b]=edges[id];
                const int v=a==u?b:a;
                if(tin[v]>=0) {low[u]=std::min(low[u],tin[v]);continue;}
                low[v]=tin[v]=time++;root[v]=s;parent[v]=u;incoming[v]=id;
                subtree_mass[v]=mass(v);stack.push_back({v,0});
            } else {
                const int v=u,p=parent[v];
                stack.pop_back();
                if(p<0) continue;
                if(low[v]>=tin[p]) result[p].pieces.push_back({size[v],subtree_mass[v]});
                size[p]+=size[v];subtree_mass[p]+=subtree_mass[v];
                low[p]=std::min(low[p],low[v]);
            }
        }
        if(size[s]>largest_size) {second_size=largest_size;largest_size=size[s];size_root=s;}
        else second_size=std::max(second_size,size[s]);
        if(subtree_mass[s]>largest_mass) {
            second_mass=largest_mass;largest_mass=subtree_mass[s];mass_root=s;
        } else second_mass=std::max(second_mass,subtree_mass[s]);
    }
    for(int v=0;v<n;++v) {
        auto& x=result[v];
        const int s=root[v];
        int remainder=size[s]-1;
        U remaining_mass=subtree_mass[s]-mass(v);
        for(auto p:x.pieces) {remainder-=p.size;remaining_mass-=p.mass;}
        if(remainder) x.pieces.push_back({remainder,remaining_mass});
        x.remaining_components=components-1+static_cast<int>(x.pieces.size());
        x.largest_remaining=s==size_root?second_size:largest_size;
        x.largest_remaining_mass=s==mass_root?second_mass:largest_mass;
        U processed=0;
        for(auto p:x.pieces) {
            x.largest_remaining=std::max(x.largest_remaining,p.size);
            x.largest_remaining_mass=std::max(x.largest_remaining_mass,p.mass);
            x.newly_separated_pairs+=processed*static_cast<U>(p.size);
            processed+=p.size;
        }
    }
    return result;
}
}  // namespace eez::daily
