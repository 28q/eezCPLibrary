#include "../daily/graph/IncrementalShortestPaths.hpp"
#include <cassert>
#include <random>
#include <utility>

using namespace eez::daily;
using W=std::uint64_t;
int main() {
    std::mt19937 rng(397631);
    const W max=std::numeric_limits<W>::max();
    for(int trial=0;trial<3700;++trial) {
        const int n=1+rng()%9;
        std::vector<IncrementalShortestArc> edges;
        auto arc=[&] {
            W w=rng()%12;
            if (rng()%15==0) w=max-rng()%5;
            return IncrementalShortestArc{static_cast<int>(rng()%n),static_cast<int>(rng()%n),w};
        };
        for(int m=rng()%18;m;--m)edges.push_back(arc());
        IncrementalShortestPaths x(n,edges);
        for(int q=0;q<29;++q) {
            if(q){auto [u,v,w]=arc();assert(x.insert(u,v,w)==edges.size());edges.push_back({u,v,w});}
            const int first=q%4?static_cast<int>(rng()%n):0, end=q%4?first+1:n;
            for(int s=first;s<end;++s) {
                using P=std::pair<W,int>;
                std::vector<std::optional<P>> d(n);
                d[s]=P{0,0};
                for(int k=0;k<n;++k) {
                    auto next=d;
                    for(auto [u,v,w]:edges) if(d[u] && w<=max-d[u]->first) {
                        P cand{d[u]->first+w,d[u]->second+1};
                        if(!next[v]||cand<*next[v])next[v]=cand;
                    }
                    d=std::move(next);
                }
                for(int t=0;t<n;++t) {
                    const auto a=x.metric(s,t);
                    const auto path=x.walk(s,t);
                    assert(bool(a)==bool(d[t]) && bool(path)==bool(a));
                    if(!a)continue;
                    assert((P{a->distance,a->hops}==*d[t]) && static_cast<int>(path->edge_ids.size())==a->hops);
                    W w=0;int v=s;unsigned visited=0;
                    for(const auto e:path->edge_ids) {
                        assert(e<edges.size() && edges[e].from==v && !(visited>>v&1));
                        visited|=1u<<v;v=edges[e].to;
                        assert(edges[e].weight<=max-w);w+=edges[e].weight;
                    }
                    assert(v==t && w==a->distance);
                }
            }
        }
    }
    constexpr int n=601;
    IncrementalShortestPaths line(n);
    for(int v=1;v<n;++v)line.insert(v-1,v,10);
    assert(line.metric(0,n-1)->distance==6000 && line.metric(0,n-1)->hops==600);
    for(int i=0;i<600;i+=2)line.insert(i,i+2,20);
    assert(line.metric(0,n-1)->hops==300);
    line.insert(0,n-1,4000);
    assert(line.walk(0,n-1)->metric.distance==4000 && line.walk(0,n-1)->edge_ids.size()==1);
}
