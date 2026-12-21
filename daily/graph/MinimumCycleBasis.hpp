#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/MinimumCycleBasis.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/MinimumCycleBasis.hpp.html
#include "../data-structure/UnionFind.hpp"
#include <algorithm>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <limits>
#include <queue>
#include <span>
#include <stdexcept>
#include <tuple>
#include <utility>
#include <vector>

namespace eez::daily {
struct CycleBasisEdge { int u,v; std::uint64_t weight; };
struct MinimumBasisCycle {
    std::uint64_t weight;
    std::vector<int> vertices; // First vertex is repeated at the end.
    std::vector<std::size_t> edges;
};

inline std::vector<MinimumBasisCycle> minimum_cycle_basis(
    int n,std::span<const CycleBasisEdge> edges) {
    using Id=std::size_t;
    using U=std::uint64_t;
    using Score=std::pair<U,int>;
    if(n<0) throw std::invalid_argument("negative cycle basis size");
    if(n>std::numeric_limits<int>::max()/2) throw std::length_error("cycle basis doubled vertex count");
    constexpr U limit=std::numeric_limits<std::int64_t>::max();
    const Id missing=edges.size();
    U total=0;
    UnionFind forest(n);
    std::vector<std::vector<Id>> adj(n);
    std::vector<Id> cotree,coordinate(edges.size(),missing);
    for(Id e=0;e<edges.size();++e) {
        const auto [u,v,w]=edges[e];
        if(u<0 || u>=n || v<0 || v>=n) throw std::out_of_range("cycle basis endpoint");
        if(w>limit-total) throw std::overflow_error("cycle basis edge weight sum");
        total+=w;
        adj[u].push_back(e);
        if(u!=v) adj[v].push_back(e);
        if(!forest.merge(u,v)) {coordinate[e]=cotree.size();cotree.push_back(e);}
    }
    const Id rank=cotree.size(),words=rank/64+Id(rank%64!=0);
    if(!rank) return {};
    auto bit=[](Id x){return U{1}<<(x%64);};
    auto active=[&](const std::vector<U>& s,Id x){return (s[x/64]&bit(x))!=0;};
    std::vector<std::vector<U>> support(rank,std::vector<U>(words));
    for(Id i=0;i<rank;++i) support[i][i/64]|=bit(i);
    std::vector<MinimumBasisCycle> out;
    out.reserve(rank);
    const Score inf{std::numeric_limits<U>::max(),0};
    std::vector<Score> dist(2*n);
    std::vector<int> predecessor(2*n);
    std::vector<Id> previous_edge(2*n);
    for(Id i=0;i<rank;++i) {
        const auto& s=support[i];
        std::vector<bool> root(n);
        for(Id j=0;j<rank;++j) if(active(s,j)) {
            auto [u,v,w]=edges[cotree[j]];(void)w;
            root[u]=root[v]=true;
        }
        Score best=inf;
        MinimumBasisCycle cycle{};
        // An odd cycle contains a supported edge, so one of these roots lies on it.
        for(int r=0;r<n;++r) if(root[r]) {
            std::fill(dist.begin(),dist.end(),inf);
            using Entry=std::tuple<U,int,int>;
            std::priority_queue<Entry,std::vector<Entry>,std::greater<Entry>> queue;
            const int start=2*r,goal=start+1;
            dist[start]={0,0};queue.emplace(0,0,start);
            while(!queue.empty()) {
                const auto [cost,steps,x]=queue.top();queue.pop();
                const Score score{cost,steps};
                if(score!=dist[x]) continue;
                if(score>=best) break;
                if(x==goal) {
                    best=score;cycle={cost,{},{}};
                    for(int y=goal;y!=start;y=predecessor[y]) {
                        cycle.vertices.push_back(y/2);
                        cycle.edges.push_back(previous_edge[y]);
                    }
                    cycle.vertices.push_back(r);
                    std::reverse(cycle.vertices.begin(),cycle.vertices.end());
                    std::reverse(cycle.edges.begin(),cycle.edges.end());
                    break;
                }
                const int u=x/2;
                for(Id e:adj[u]) {
                    const auto [a,b,w]=edges[e];
                    const bool toggle=coordinate[e]!=missing && active(s,coordinate[e]);
                    const int y=2*(a==u?b:a)+((x&1)^int(toggle));
                    const Score d{cost+w,steps+1}; // cost and w are each <= INT64_MAX.
                    if(d.first<=total && d<dist[y] && d<best) {
                        dist[y]=d;predecessor[y]=x;previous_edge[y]=e;
                        queue.emplace(d.first,d.second,y);
                    }
                }
            }
        }
        if(best==inf) throw std::logic_error("missing odd cycle for nonzero support");
        std::vector<U> signature(words);
        for(Id e:cycle.edges) if(coordinate[e]!=missing) {
            const Id j=coordinate[e];
            signature[j/64]^=bit(j);
        }
        for(Id j=i+1;j<rank;++j) {
            unsigned parity=0;
            for(Id k=0;k<words;++k) parity^=std::popcount(signature[k]&support[j][k])&1U;
            if(parity) for(Id k=0;k<words;++k) support[j][k]^=s[k];
        }
        out.push_back(std::move(cycle));
    }
    return out;
}
}  // namespace eez::daily
