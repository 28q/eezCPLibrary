#include "../daily/tree/DynamicWeightedTreeDiameter.hpp"
#include <cassert>
#include <random>

using namespace eez::daily;
int main() {
    assert(!DynamicWeightedTreeDiameter(0,{}).diameter());
    assert(DynamicWeightedTreeDiameter(1,{}).diameter()->length==0);
    std::mt19937 rng(148918);
    for (int trial=0;trial<2200;++trial) {
        const int n=1+rng()%30;
        std::vector<DynamicDiameterEdge> edges;
        std::vector<std::vector<std::pair<int,int>>> g(n);
        for (int v=1;v<n;++v) {
            const int p=rng()%v;
            g[v].emplace_back(p,v-1); g[p].emplace_back(v,v-1);
            edges.push_back({p,v,static_cast<long long>(rng()%39)});
        }
        DynamicWeightedTreeDiameter d(n,edges,rng()%n);
        auto check=[&] {
            const auto a=*d.diameter();
            long long best=0, witnessed=-1;
            for (int s=0;s<n;++s) {
                std::vector<int> q{s};
                std::vector<long long> dist(n,-1);
                dist[s]=0;
                for (std::size_t i=0;i<q.size();++i) for (auto [v,e]:g[q[i]]) if(dist[v]<0) {
                    dist[v]=dist[q[i]]+edges[e].weight; q.push_back(v);
                    best=std::max(best,dist[v]);
                }
                if(s==a.u) witnessed=dist[a.v];
            }
            assert(best==a.length && witnessed==best);
        };
        check();
        for(int q=0;n>1 && q<44;++q) {
            const auto e=rng()%edges.size();
            edges[e].weight=rng()%100;
            d.set_edge(e,edges[e].weight);
            check();
        }
    }
    const auto limit=std::numeric_limits<long long>::max()/4;
    const std::vector<DynamicDiameterEdge> big{ {0,1,limit-1},{1,2,1} };
    DynamicWeightedTreeDiameter e(3,big,2);
    assert(e.diameter()->length==limit);
    try { e.set_edge(1,2); assert(false); } catch(const std::overflow_error&) {}
    assert(e.diameter()->length==limit);
    e.set_edge(0,0);
    e.set_edge(1,limit);
    assert(e.diameter()->length==limit);
    constexpr int n=155000;
    std::vector<DynamicDiameterEdge> line, star;
    for(int v=1;v<n;++v) {line.push_back({v-1,v,1});star.push_back({0,v,1});}
    DynamicWeightedTreeDiameter d(n,line,n/2);
    for(int v=0;v<5000;++v) d.set_edge(v,5);
    assert(d.diameter()->length==n-1+4*5000);
    DynamicWeightedTreeDiameter s(n,star);
    s.set_edge(50,600); s.set_edge(24,440);
    assert(s.diameter()->length==1040);
}
