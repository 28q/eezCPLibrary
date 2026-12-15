#include "../daily/graph/IncrementalBridgeForest.hpp"

#include <algorithm>
#include <cassert>
#include <queue>
#include <random>

using eez::daily::IncrementalBridgeForest;
using Edges=std::vector<std::pair<int,int>>;
static std::vector<int> components(int n,const Edges& edges,
                                  const std::vector<bool>& skip) {
    std::vector<std::vector<int>> g(n);
    for(int i=0;i<int(edges.size());++i) if(!skip[i]) {
        auto [u,v]=edges[i]; g[u].push_back(v); g[v].push_back(u);
    }
    std::vector<int> c(n,-1);
    for(int s=0;s<n;++s) if(c[s]==-1) {
        std::queue<int> q;
        c[s]=s; q.push(s);
        while(!q.empty()) {
            int u=q.front(); q.pop();
            for(int v:g[u]) if(c[v]==-1) {c[v]=s;q.push(v);}
        }
    }
    return c;
}
int main() {
    std::mt19937 rng(73617);
    for(int t=0;t<800;++t) {
        int n=1+rng()%12;
        IncrementalBridgeForest g(n);
        Edges edges;
        std::vector<bool> previous;
        for(int q=0;q<70;++q) {
            int u=rng()%n,v=rng()%n;
            assert(g.add_edge(u,v)==q);
            edges.emplace_back(u,v);
            std::vector<bool> skip(edges.size()),actual(edges.size());
            auto cc=components(n,edges,skip);
            int count=0;
            std::vector<int> retired;
            for(int i=0;i<int(edges.size());++i) {
                skip[i]=true;
                auto cut=components(n,edges,skip);
                skip[i]=false;
                auto [a,b]=edges[i];
                bool bridge=cut[a]!=cut[b];
                actual[i]=bridge;
                count+=int(bridge);
                assert(g.is_bridge(i)==bridge);
                if(i<q && previous[i] && !bridge) retired.push_back(i);
            }
            assert(count==g.bridge_count());
            std::vector<int> reported(g.last_retired().begin(),g.last_retired().end());
            std::sort(reported.begin(),reported.end());
            assert(reported==retired);
            auto block=components(n,edges,actual);
            for(int a=0;a<n;++a) for(int b=0;b<n;++b) {
                assert(g.connected(a,b)==(cc[a]==cc[b]));
                assert(g.two_edge_connected(a,b)==(block[a]==block[b]));
            }
            previous=std::move(actual);
        }
    }
    const int n=200000;
    IncrementalBridgeForest line(n);
    for(int v=1;v<n;++v) assert(line.add_edge(v-1,v)==v-1);
    assert(line.bridge_count()==n-1);
    assert(line.add_edge(0,n-1)==n-1);
    assert(line.bridge_count()==0 && line.last_retired().size()==std::size_t(n-1));
    std::vector<bool> once(n-1);
    for(int i:line.last_retired()) {
        assert(0<=i && i<n-1 && !once[i] && !line.is_bridge(i));
        once[i]=true;
    }
    assert(line.add_edge(0,1)==n && line.last_retired().empty());
    assert(line.two_edge_connected(0,n-1));
    // Join two equal-size paths at their ends opposite the chosen root
    // of the first path. This reverses a deep bridge-parent and edge chain.
    IncrementalBridgeForest rerooted(n);
    rerooted.add_edge(1,0);
    for(int v=2;v<n/2;++v) rerooted.add_edge(v-1,v);
    for(int v=n/2+1;v<n;++v) rerooted.add_edge(v-1,v);
    int joining=rerooted.add_edge(n/2-1,n/2);
    assert(rerooted.is_bridge(joining) && rerooted.bridge_count()==n-1);
    rerooted.add_edge(0,n-1);
    assert(rerooted.bridge_count()==0 && rerooted.last_retired().size()==std::size_t(n-1));
    for(int i=0;i<n-1;++i) assert(!rerooted.is_bridge(i));
    IncrementalBridgeForest parallel(2);
    assert(parallel.add_edge(0,1)==0 && parallel.is_bridge(0));
    assert(parallel.add_edge(1,0)==1 && !parallel.is_bridge(0));
    assert(parallel.last_retired().size()==1 && parallel.last_retired()[0]==0);
    bool invalid=false;
    try {parallel.add_edge(2,1);} catch(const std::out_of_range&) {invalid=true;}
    assert(invalid);
    IncrementalBridgeForest empty(0);
    assert(empty.bridge_count()==0 && empty.last_retired().empty());
}
