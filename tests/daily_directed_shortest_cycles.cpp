#include "../daily/graph/DirectedShortestCycles.hpp"
#include <cassert>
#include <random>
#include <sstream>

using namespace eez::daily;
static void sample(const char* text,const std::vector<long long>& expected) {
    std::istringstream in(text);
    int n,m;
    in>>n>>m;
    std::vector<DirectedCycleArc> edges;
    while(m--) {
        int u,v,w; in>>u>>v>>w;
        edges.push_back({u-1,v-1,w});
    }
    std::vector<long long> answer;
    for(auto x: DirectedShortestCycles(n,edges).costs()) answer.push_back(x.value_or(-1));
    assert(answer==expected);
}
int main() {
    std::mt19937 rng(591697);
    for (int trial=0;trial<4500;++trial) {
        const int n=1+rng()%8;
        std::vector<DirectedCycleArc> edges;
        std::vector<std::vector<std::pair<int,long long>>> g(n);
        for (int m=rng()%33;m;--m) {
            const int u=rng()%n,v=rng()%n;
            const long long w=rng()%40;
            edges.push_back({u,v,w}); g[u].emplace_back(v,w);
        }
        const DirectedShortestCycles x(n,edges);
        const auto all=x.costs();
        for (int s=0;s<n;++s) {
            long long best=9999;
            auto dfs=[&](auto&& self,int u,unsigned mask,long long cost)->void {
                for (auto [v,w]:g[u]) if (cost+w<best) {
                    if(v==s) best=cost+w;
                    else if (!(mask>>v&1)) self(self,v,mask|(1u<<v),cost+w);
                }
            };
            dfs(dfs,s,1u<<s,0);
            const auto got=x.through(s);
            assert(bool(got)==(best<9999) && bool(all[s])==bool(got));
            if (!got) continue;
            assert(got->cost==best && *all[s]==best && !got->edge_ids.empty());
            int u=s; unsigned mask=0;
            long long w=0;
            for (auto e:got->edge_ids) {
                assert(e<edges.size() && edges[e].from==u && !(mask>>u&1));
                mask|=1u<<u; u=edges[e].to; w+=edges[e].cost;
            }
            assert(u==s && w==best);
        }
    }
    sample("4 4 1 2 5 2 3 10 3 1 15 4 3 20",{30,30,30,-1});
    sample("4 6 1 2 5 1 3 10 2 4 5 3 4 10 4 1 10 1 1 10",{10,20,30,20});
    sample("4 7 1 2 10 2 3 30 1 4 15 3 4 25 3 4 20 4 3 20 4 3 30",{-1,-1,40,40});
    constexpr int n=150000;
    std::vector<DirectedCycleArc> chain;
    for (int i=1;i<n;++i) chain.push_back({i-1,i,1});
    for (auto z:DirectedShortestCycles(n,chain).costs()) assert(!z);
    chain.push_back({n-1,0,1});
    assert(DirectedShortestCycles(n,chain).through(n/2)->edge_ids.size()==n);
    const long long max=std::numeric_limits<long long>::max();
    assert(DirectedShortestCycles(1,std::vector<DirectedCycleArc>{ {0,0,max} }).through(0)->cost==max);
    try {
        (void)DirectedShortestCycles(2,std::vector<DirectedCycleArc>{ {0,1,max},{1,0,1} }).through(0);
        assert(false);
    } catch(const std::overflow_error&) {}
}
