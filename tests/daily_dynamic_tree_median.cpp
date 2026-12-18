#include "../daily/tree/DynamicTreeMedian.hpp"
#include <algorithm>
#include <cassert>
#include <random>

using namespace eez::daily;
using W=std::uint64_t;
using E=std::pair<int,int>;
int main() {
    assert(!DynamicTreeMedian({},{}).medians());
    std::mt19937 rng(486809);
    for(int trial=0;trial<3200;++trial) {
        const int n=1+rng()%48;
        std::vector<W> weight(n);
        std::vector<E> edges;
        std::vector<std::vector<E>> graph(n);
        for(int v=1;v<n;++v) {
            int p=trial%4?static_cast<int>(rng()%v):v-1;
            int length=1+rng()%15;
            edges.emplace_back(p,v);
            graph[p].emplace_back(v,length);graph[v].emplace_back(p,length);
        }
        std::vector<std::vector<int>> dist(n,std::vector<int>(n,-1));
        for(int s=0;s<n;++s) {
            std::vector<int> q{s};dist[s][s]=0;
            for(std::size_t i=0;i<q.size();++i) for(auto [v,w]:graph[q[i]]) if(dist[s][v]<0) {
                dist[s][v]=dist[s][q[i]]+w;q.push_back(v);
            }
        }
        DynamicTreeMedian med(weight,edges,rng()%n);
        assert(med.medians()->all_vertices);
        for(int q=0;q<46;++q) {
            const int v=rng()%n;
            weight[v]=rng()%4 ? rng()%9 : 0;
            med.set_demand(v,weight[v]);
            std::vector<W> costs(n);
            for(int x=0;x<n;++x)for(int y=0;y<n;++y)costs[x]+=weight[y]*dist[x][y];
            const auto best=*std::min_element(costs.begin(),costs.end());
            const auto p=*med.medians();
            for(int x=0;x<n;++x) {
                const bool got=p.all_vertices || dist[p.u][x]+dist[x][p.v]==dist[p.u][p.v];
                assert(got==(costs[x]==best));
            }
            assert(med.is_median(v)==(costs[v]==best));
        }
    }
    constexpr W max=std::numeric_limits<W>::max();
    const std::vector<E> line{ {0,1},{1,2},{2,3} };
    DynamicTreeMedian extreme(std::vector<W>{max/2,0,0,max/2},line,2);
    for(int v=0;v<4;++v) assert(extreme.is_median(v));
    extreme.set_demand(3,max/2+1);
    assert(extreme.total_demand()==max && extreme.is_median(3) && !extreme.is_median(2));
    try {extreme.set_demand(1,1);assert(false);} catch(const std::overflow_error&) {}
    assert(extreme.total_demand()==max);
    extreme.set_demand(3,max/2);
    assert(extreme.is_median(0) && extreme.is_median(1));
    constexpr int n=190000;
    std::vector<E> chain;
    for(int v=1;v<n;++v) chain.emplace_back(v-1,v);
    DynamicTreeMedian big(std::vector<W>(n,0),chain,n/2);
    big.set_demand(91,20);
    big.set_demand(n-80,20);
    const auto p=*big.medians();
    assert(std::min(p.u,p.v)==91 && std::max(p.u,p.v)==n-80);
}
