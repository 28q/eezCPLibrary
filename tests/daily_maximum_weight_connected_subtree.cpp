#include "../daily/tree/MaximumWeightConnectedSubtree.hpp"
#include <cassert>
#include <bit>
#include <random>

using namespace eez::daily;
int main() {
    using I=long long;
    std::mt19937 rng(1522270);
    assert(!MaximumWeightConnectedSubtree({},{}).maximum());
    for (int trial=0;trial<5500;++trial) {
        const int n=1+rng()%12;
        std::vector<I> weights(n);
        std::vector<ConnectedSubtreeEdge> edges;
        for(int v=0;v<n;++v) {
            weights[v]=static_cast<int>(rng()%29)-14;
            if(v && rng()%5) edges.push_back({v,static_cast<int>(rng()%v),static_cast<int>(rng()%29)-14});
        }
        std::shuffle(edges.begin(),edges.end(),rng);
        constexpr I init=-9999;
        I best=init;
        std::vector<I> vertex(n,init),edge(edges.size(),init);
        for(unsigned mask=1;mask<(1u<<n);++mask) {
            I sum=0;
            unsigned used=0;
            for(int v=0;v<n;++v) if(mask>>v&1) sum+=weights[v];
            for(std::size_t e=0;e<edges.size();++e) {
                const auto [u,v,w]=edges[e];
                if((mask>>u&1) && (mask>>v&1)) {sum+=w;used|=1u<<e;}
            }
            if(std::popcount(mask)!=1+std::popcount(used)) continue;
            best=std::max(best,sum);
            for(int v=0;v<n;++v) if(mask>>v&1) vertex[v]=std::max(vertex[v],sum);
            for(std::size_t e=0;e<edges.size();++e) if(used>>e&1) edge[e]=std::max(edge[e],sum);
        }
        const MaximumWeightConnectedSubtree x(weights,edges);
        auto check=[&](const WeightedConnectedSubtree& got,I expect,int v,std::size_t e) {
            assert(got.score==expect);
            unsigned vertices=0, mask=0;
            I cost=0;
            for(int u:got.vertices) {
                assert(!(vertices>>u&1)); vertices|=1u<<u; cost+=weights[u];
            }
            for(auto i:got.edge_ids) {
                assert(i<edges.size() && !(mask>>i&1));
                const auto a=edges[i];
                assert((vertices>>a.u&1) && (vertices>>a.v&1));
                mask|=1u<<i;cost+=a.score;
            }
            assert(cost==expect && std::popcount(vertices)==std::popcount(mask)+1);
            if(v>=0) assert(vertices>>v&1);
            if(e<edges.size()) assert(mask>>e&1);
        };
        assert(x.maximum()==best);
        check(*x.recover_maximum(),best,-1,edges.size());
        for(int v=0;v<n;++v) {
            assert(x.through_vertex(v)==vertex[v]);
            check(x.recover_vertex(v),vertex[v],v,edges.size());
        }
        for(std::size_t e=0;e<edges.size();++e) {
            assert(x.through_edge(e)==edge[e]);
            check(x.recover_edge(e),edge[e],-1,e);
        }
    }
    constexpr int n=170000;
    std::vector<I> values(n,-1);
    std::vector<ConnectedSubtreeEdge> edges;
    for(int v=1;v<n;++v) edges.push_back({v-1,v,2});
    MaximumWeightConnectedSubtree chain(values,edges);
    assert(chain.maximum()==n-2 && chain.recover_edge(n/2).vertices.size()==n);
    const auto max=std::numeric_limits<I>::max();
    assert(MaximumWeightConnectedSubtree(std::vector<I>{-max,0},std::vector<ConnectedSubtreeEdge>{ {0,1,0} })
           .through_edge(0)==-max);
}
