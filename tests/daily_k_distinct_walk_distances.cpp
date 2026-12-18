#include "../daily/graph/KDistinctWalkDistances.hpp"
#include <cassert>
#include <random>

using namespace eez::daily;
int main() {
    using W=std::uint64_t;
    std::mt19937 rng(359906);
    for(int trial=0;trial<4300;++trial) {
        const int n=1+rng()%8,s=rng()%n,k=rng()%7;
        std::vector<DistinctWalkArc> edges;
        std::vector<std::vector<std::pair<int,int>>> g(n);
        for(int e=rng()%32;e;--e) {
            int u=rng()%n,v=rng()%n,w=rng()%9;
            edges.push_back({u,v,static_cast<W>(w)});g[u].emplace_back(v,w);
        }
        constexpr int limit=540;
        std::vector<std::vector<bool>> seen(n,std::vector<bool>(limit+1));
        seen[s][0]=true;
        std::vector<std::pair<int,int>> reach{ {s,0} };
        for(std::size_t i=0;i<reach.size();++i) {
            const auto [u,d]=reach[i];
            for(auto [v,w]:g[u])if(d+w<=limit && !seen[v][d+w]) {
                seen[v][d+w]=true;reach.emplace_back(v,d+w);
            }
        }
        const KDistinctWalkDistances got(n,edges,s,k);
        for(int v=0;v<n;++v) {
            int rank=0;
            for(int d=0;d<=limit && rank<k;++d) if(seen[v][d]) {
                assert(got.distance(v,rank)==static_cast<W>(d));
                const auto path=got.walk(v,rank);
                assert(path);
                int u=s; W sum=0;
                for(auto e:*path) {
                    assert(e<edges.size() && edges[e].from==u);
                    u=edges[e].to;sum+=edges[e].length;
                }
                assert(u==v && sum==static_cast<W>(d));
                ++rank;
            }
            assert(static_cast<int>(got.count(v))==rank && !got.walk(v,rank) && !got.distance(v,rank));
        }
    }
    const W max=std::numeric_limits<W>::max();
    const std::vector<DistinctWalkArc> wide{ {0,0,0},{0,1,max-1},{0,1,max},{1,1,1},{1,2,2} };
    const KDistinctWalkDistances all(3,wide,0,20);
    assert(all.count(0)==1 && all.count(1)==2 && all.count(2)==0 && all.distance(1,1)==max);
    constexpr int n=115000;
    std::vector<DistinctWalkArc> line;
    for(int v=1;v<n;++v) {
        line.push_back({v-1,v,0});line.push_back({v-1,v,0});
    }
    line.push_back({n-1,0,4});
    const KDistinctWalkDistances cycle(n,line,0,4);
    assert(cycle.distance(n-1,3)==12 && cycle.walk(n-1,3)->size()==4*n-1);
}
