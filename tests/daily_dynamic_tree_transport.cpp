#include "../daily/tree/DynamicTreeTransport.hpp"
#include <cassert>
#include <random>

using namespace eez::daily;
using I=long long;
int main() {
    assert(DynamicTreeTransport({},{}).cost()==0);
    std::mt19937 rng(797201);
    for(int trial=0;trial<2900;++trial) {
        const int n=1+rng()%65;
        std::vector<I> supply(n);
        std::vector<TreeLengthEdge> edges;
        std::vector<std::vector<std::pair<int,int>>> graph(n);
        I sum=0;
        for(int v=1;v<n;++v) {
            int p=trial%3?static_cast<int>(rng()%v):v-1,w=rng()%16;
            if(rng()%2) edges.push_back({v,p,w}); else edges.push_back({p,v,w});
            graph[p].emplace_back(v,v-1); graph[v].emplace_back(p,v-1);
            supply[v]=static_cast<int>(rng()%41)-20;sum+=supply[v];
        }
        supply[0]=-sum;
        DynamicTreeTransport a(supply,edges,rng()%n,rng()%23);
        std::vector<int> parent(n,-1), incoming(n,-1), q{0};
        parent[0]=0;
        for(std::size_t i=0;i<q.size();++i)for(auto [v,e]:graph[q[i]])if(parent[v]<0) {
            parent[v]=q[i];incoming[v]=e;q.push_back(v);
        }
        auto check=[&] {
            auto subtree=supply;
            I cost=0;
            for(int i=n;i-->1;) {
                int v=q[i],e=incoming[v];
                I f=subtree[v];
                cost+=(f<0?-f:f)*edges[e].length;
                assert(a.edge_flow(e)==(edges[e].u==v?f:-f));
                subtree[parent[v]]+=f;
            }
            assert(a.cost()==cost && subtree[0]==0);
        };
        check();
        for(int z=0;z<60;++z) {
            const int u=rng()%n,v=rng()%n;
            const I d=static_cast<int>(rng()%33)-16;
            supply[u]+=d;supply[v]-=d;
            a.transfer(u,v,d);check();
        }
    }
    constexpr int n=110000;
    std::vector<TreeLengthEdge> line;
    for(int v=1;v<n;++v)line.push_back({v-1,v,1});
    DynamicTreeTransport a(std::vector<I>(n,0),line,n/4);
    for(int q=0;q<2600;++q)a.transfer(17,n-7,1);
    assert(a.cost()==2600LL*(n-24) && a.edge_flow(17)==2600);
    a.transfer(17,n-7,-3900);
    assert(a.cost()==1300LL*(n-24) && a.edge_flow(17)==-1300);
    const std::vector<TreeLengthEdge> edge{ {0,1,3} };
    DynamicTreeTransport b(std::vector<I>{0,0},edge);
    const auto half=static_cast<I>(b.supply_budget()/2);
    b.transfer(0,1,half);
    assert(b.cost()==3*half);
    try {b.transfer(0,1,2);assert(false);} catch(const std::overflow_error&) {}
    assert(b.cost()==3*half && b.edge_flow(0)==half);
}
