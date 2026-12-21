#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/UnicyclicGraphDiameter.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/UnicyclicGraphDiameter.hpp.html
#include "../tree/TreeDiameter.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <deque>
#include <limits>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct UnicyclicGraphDiameter {
    std::int64_t distance;
    int from,to;
    std::vector<int> vertices;
    std::vector<std::size_t> edges;
};

// The diameter is the maximum shortest-path distance, not the longest simple path.
inline UnicyclicGraphDiameter unicyclic_graph_diameter(int n,std::span<const TreeLengthEdge> edges) {
    using Id=std::size_t;
    using I=std::int64_t;
    using U=std::uint64_t;
    if(n<=0 || edges.size()!=static_cast<Id>(n))
        throw std::invalid_argument("expected connected unicyclic graph");
    const Id nil=edges.size();
    I total=0;
    std::vector<std::vector<Id>> adj(n);
    for(Id i=0;i<edges.size();++i) {
        auto [u,v,w]=edges[i];
        if(u<0 || u>=n || v<0 || v>=n) throw std::out_of_range("unicyclic graph endpoint");
        if(w<0) throw std::invalid_argument("negative unicyclic length");
        if(w>std::numeric_limits<I>::max()-total) throw std::overflow_error("unicyclic edge length sum");
        total+=w;
        adj[u].push_back(i);adj[v].push_back(i);
    }
    auto other=[&](Id e,int v){return edges[e].u==v?edges[e].v:edges[e].u;};
    std::vector<bool> seen(n);
    std::vector<int> queue{0};seen[0]=true;
    for(Id j=0;j<queue.size();++j) for(Id e:adj[queue[j]]) {
        const int v=other(e,queue[j]);
        if(!seen[v]) {seen[v]=true;queue.push_back(v);}
    }
    if(queue.size()!=static_cast<Id>(n)) throw std::invalid_argument("unicyclic graph disconnected");
    UnicyclicGraphDiameter out{0,0,0,{},{}};
    auto take=[&](I d,int a,int b) {
        if(a>b) std::swap(a,b);
        if(d>out.distance || (d==out.distance && std::pair{a,b}<std::pair{out.from,out.to})) {
            out.distance=d;out.from=a;out.to=b;
        }
    };
    queue.clear();
    std::vector<Id> degree(n),toward(n,nil);
    std::vector<bool> removed(n);
    std::vector<I> height(n);
    std::vector<int> high_point(n);
    for(int v=0;v<n;++v) {
        high_point[v]=v;degree[v]=adj[v].size();
        if(degree[v]==1) queue.push_back(v);
    }
    for(Id i=0;i<queue.size();++i) {
        const int u=queue[i];removed[u]=true;
        for(Id e:adj[u]) {
            const int v=other(e,u);
            if(removed[v]) continue;
            toward[u]=e;
            const I ray=height[u]+edges[e].length;
            take(ray+height[v],high_point[u],high_point[v]);
            if(ray>height[v] || (ray==height[v] && high_point[u]<high_point[v])) {
                height[v]=ray;high_point[v]=high_point[u];
            }
            if(--degree[v]==1) queue.push_back(v);
        }
    }
    const int start=static_cast<int>(std::find(removed.begin(),removed.end(),false)-removed.begin());
    std::vector<int> cycle,position(n,-1);
    std::vector<Id> cycle_edge;
    std::vector<U> prefix{0};
    int u=start;Id previous=nil;
    do {
        position[u]=static_cast<int>(cycle.size());cycle.push_back(u);
        for(Id e:adj[u]) if(e!=previous && !removed[other(e,u)]) {
            cycle_edge.push_back(e);prefix.push_back(prefix.back()+static_cast<U>(edges[e].length));
            previous=e;u=other(e,u);break;
        }
    } while(u!=start);
    const Id count=cycle.size();
    const U perimeter=prefix.back();
    std::deque<Id> best;
    auto key=[&](Id i){return std::pair{height[cycle[i]]-static_cast<I>(prefix[i]),-high_point[cycle[i]]};};
    for(Id j=1;j<2*count-1;++j) {
        if(j<=count) {
            const Id i=j-1;
            while(!best.empty() && key(best.back())<=key(i)) best.pop_back();
            best.push_back(i);
        }
        const U x=prefix[j%count]+(j>=count?perimeter:0);
        while(!best.empty() && (best.front()+count<=j || x-prefix[best.front()]>perimeter/2))
            best.pop_front();
        if(!best.empty()) {
            const Id i=best.front();
            const int a=cycle[i],b=cycle[j%count];
            take(height[a]+height[b]+static_cast<I>(x-prefix[i]),high_point[a],high_point[b]);
        }
    }

    std::vector<bool> ancestors(n);
    int a=out.from,b=out.to;
    for(int v=a;;v=other(toward[v],v)) {
        ancestors[v]=true;
        if(toward[v]==nil) break;
    }
    std::vector<Id> tail;
    while(!ancestors[b] && toward[b]!=nil) {
        tail.push_back(toward[b]);b=other(toward[b],b);
    }
    if(ancestors[b]) {
        while(a!=b) {out.edges.push_back(toward[a]);a=other(toward[a],a);}
    } else {
        while(toward[a]!=nil) {out.edges.push_back(toward[a]);a=other(toward[a],a);}
        Id i=position[a],j=position[b];
        const U forward=i<=j?prefix[j]-prefix[i]:perimeter-(prefix[i]-prefix[j]);
        if(forward<=perimeter-forward)
            while(i!=j) {out.edges.push_back(cycle_edge[i]);i=(i+1)%count;}
        else while(i!=j) {i=(i+count-1)%count;out.edges.push_back(cycle_edge[i]);}
    }
    for(auto it=tail.rbegin();it!=tail.rend();++it) out.edges.push_back(*it);
    out.vertices.push_back(out.from);
    for(Id e:out.edges) out.vertices.push_back(other(e,out.vertices.back()));
    return out;
}
}  // namespace eez::daily
