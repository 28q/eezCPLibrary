#include "../daily/graph/UndirectedShortestCycles.hpp"
#include <cassert>
#include <random>

using namespace eez::daily;
int main() {
    using W=std::uint64_t;
    using Pair=std::pair<W,int>;
    const auto max=std::numeric_limits<W>::max();
    std::mt19937 rng(850144);
    for(int trial=0;trial<5400;++trial) {
        const int n=1+rng()%8;
        std::vector<UndirectedCycleEdge> edges;
        std::vector<std::vector<std::pair<int,int>>> g(n);
        for(int m=rng()%20;m;--m) {
            int u=rng()%n,v=rng()%n;W w=rng()%17;
            if(trial%41==0)w=max-w;
            int e=edges.size();
            edges.push_back({u,v,w});g[u].emplace_back(v,e);g[v].emplace_back(u,e);
        }
        UndirectedShortestCycles x(n,edges);
        for(int s=0;s<n;++s) {
            std::optional<Pair> exact;
            auto dfs=[&](auto&& self,int u,unsigned seen,int prev,W w,int h)->void {
                for(auto [v,e]:g[u])if(e!=prev&&edges[e].weight<=max-w) {
                    const Pair cost{w+edges[e].weight,h+1};
                    if(exact && cost>=*exact)continue;
                    if(v==s)exact=cost;
                    else if(!(seen>>v&1))self(self,v,seen|(1u<<v),e,cost.first,cost.second);
                }
            };
            dfs(dfs,s,1u<<s,-1,0,0);
            const auto got=x.through(s);
            assert(bool(got)==bool(exact));
            if(!got)continue;
            assert((Pair{got->weight,static_cast<int>(got->edge_ids.size())}==*exact));
            assert(got->vertices.front()==s&&got->vertices.back()==s&&got->vertices.size()==got->edge_ids.size()+1);
            unsigned vertices=0,used=0;
            W sum=0;
            for(std::size_t i=0;i<got->edge_ids.size();++i) {
                const auto e=got->edge_ids[i]; const int a=got->vertices[i],b=got->vertices[i+1];
                assert(e<edges.size()&&!(used>>e&1)&&!(vertices>>a&1));
                used|=1u<<e;vertices|=1u<<a;
                const auto [u,v,w]=edges[e];
                assert((a==u&&b==v)||(a==v&&b==u));
                assert(w<=max-sum);sum+=w;
            }
            assert(sum==got->weight);
        }
    }
    constexpr int n=150000;
    std::vector<UndirectedCycleEdge> star;
    for(int v=1;v<n;++v)star.push_back({0,v,1});
    assert(!UndirectedShortestCycles(n,star).through(0));
    star.push_back({n-2,n-1,8});
    const auto a=UndirectedShortestCycles(n,star).through(0);
    assert(a&&a->weight==10&&a->edge_ids.size()==3);
    const std::vector<UndirectedCycleEdge> wide{ {0,1,max},{0,1,0},{1,2,1},{2,0,1} };
    const auto b=UndirectedShortestCycles(3,wide).through(0);
    assert(b&&b->weight==2&&b->edge_ids.size()==3);
}
