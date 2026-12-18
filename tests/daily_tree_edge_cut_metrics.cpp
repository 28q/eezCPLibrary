#include "../daily/tree/TreeEdgeCutMetrics.hpp"
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <random>
#include <utility>
#include <vector>
using namespace eez::daily;
using I=std::int64_t;

int main() {
    std::mt19937 gen(784209);
    auto r=[&](unsigned n){return static_cast<int>(gen()%n);};
    for(int it=0;it<3700;++it) {
        const int n=r(16);
        std::vector<TreeLengthEdge> edges;
        for(int u=1;u<n;++u) if(r(5)) {
            int p=r(u);
            if(r(2)) edges.push_back({u,p,r(13)});
            else edges.push_back({p,u,r(13)});
        }
        const auto actual=tree_edge_cut_metrics(n,edges);
        assert(actual.size()==edges.size());
        for(std::size_t e=0;e<edges.size();++e) {
            auto visit=[&](int source) {
                std::vector<I> dist(n,-1);dist[source]=0;
                std::vector<int> queue{source};
                for(std::size_t j=0;j<queue.size();++j) for(std::size_t id=0;id<edges.size();++id) {
                    if(id==e) continue;
                    auto [u,v,w]=edges[id];
                    if(v==queue[j]) std::swap(u,v);
                    if(u==queue[j] && dist[v]<0) {dist[v]=dist[u]+w;queue.push_back(v);}
                }
                return dist;
            };
            for(int side=0;side<2;++side) {
                const int from=side?edges[e].v:edges[e].u;
                const auto d=visit(from);
                const I eccentricity=*std::max_element(d.begin(),d.end());
                const auto far=std::find(d.begin(),d.end(),eccentricity)-d.begin();
                I diameter=-1;
                std::pair<int,int> ends{n,n};
                std::size_t size=0;
                for(int u=0;u<n;++u) if(d[u]>=0) {
                    ++size;
                    const auto dd=visit(u);
                    for(int v=u;v<n;++v) if(dd[v]>=0 &&
                        (dd[v]>diameter || (dd[v]==diameter && std::pair{u,v}<ends))) {
                        diameter=dd[v];ends={u,v};
                    }
                }
                const auto x=actual[e][side];
                assert(x.vertex_count==size && x.farthest==far && x.eccentricity==eccentricity);
                assert(x.diameter==diameter && (std::pair{x.diameter_start,x.diameter_end}==ends));
            }
        }
    }
    const auto hi=std::numeric_limits<I>::max();
    const std::vector<TreeLengthEdge> max{ {0,1,hi}, {1,2,0} };
    assert(tree_edge_cut_metrics(3,max)[1][0].diameter==hi);
    const std::vector<TreeLengthEdge> over{ {0,1,hi}, {1,2,1} };
    try { (void)tree_edge_cut_metrics(3,over);assert(false); }
    catch(const std::overflow_error&) {}
    constexpr int n=150000;
    std::vector<TreeLengthEdge> line;
    for(int i=0;i+1<n;++i) line.push_back({i,i+1});
    const auto cut=tree_edge_cut_metrics(n,line);
    for(int i=0;i+1<n;++i) {
        assert(cut[i][0].vertex_count==static_cast<std::size_t>(i+1) && cut[i][0].diameter==i);
        assert(cut[i][1].vertex_count==static_cast<std::size_t>(n-i-1) && cut[i][1].diameter==n-i-2);
    }
}
