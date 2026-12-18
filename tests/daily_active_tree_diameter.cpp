#include "../daily/tree/ActiveTreeDiameter.hpp"
#include <cassert>
#include <random>

using namespace eez::daily;
int main() {
    assert(!ActiveTreeDiameter(0,{}).diameter());
    std::mt19937 rng(601273);
    for (int trial=0;trial<2600;++trial) {
        int n=1+rng()%44;
        std::vector<TreeLengthEdge> edges;
        std::vector<std::vector<std::pair<int,int>>> g(n);
        for (int v=1;v<n;++v) {
            int p=trial%4?static_cast<int>(rng()%v):v-1;
            int w=rng()%19;
            edges.push_back({p,v,w}); g[v].emplace_back(p,w); g[p].emplace_back(v,w);
        }
        ActiveTreeDiameter a(n,edges,rng()%n);
        std::vector<bool> active(n);
        std::vector<std::vector<int>> dist(n,std::vector<int>(n,-1));
        for (int s=0;s<n;++s) {
            std::vector<int> q{s}; dist[s][s]=0;
            for (std::size_t i=0;i<q.size();++i) for (auto [v,w]:g[q[i]]) if(dist[s][v]<0) {
                dist[s][v]=dist[s][q[i]]+w; q.push_back(v);
            }
        }
        for (int i=0;i<75;++i) {
            int v=rng()%n, s=rng()%n;
            bool on=rng()%2;
            assert(a.set_active(v,on)==(active[v]!=on)); active[v]=on;
            assert(a.active(v)==on);
            int diam=-1,far=-1;
            for (int x=0;x<n;++x) if(active[x]) {
                far=std::max(far,dist[s][x]);
                for(int y=0;y<n;++y) if(active[y]) diam=std::max(diam,dist[x][y]);
            }
            const auto best=a.diameter();
            const auto f=a.farthest(s);
            if(diam<0) {assert(!best && !f); continue;}
            assert(best && active[best->u] && active[best->v] && best->distance==diam);
            assert(dist[best->u][best->v]==diam);
            assert(f && active[f->vertex] && f->distance==far && dist[s][f->vertex]==far);
        }
    }
    constexpr int n=180000;
    std::vector<TreeLengthEdge> line;
    for(int v=1;v<n;++v) line.push_back({v-1,v,1});
    ActiveTreeDiameter a(n,line,n/2);
    for(int v=0;v<5000;++v) {a.set_active(v);a.set_active(n-v-1);}
    assert(a.diameter()->distance==n-1);
    a.set_active(0,false);
    assert(a.diameter()->distance==n-2 && a.farthest(77)->vertex==n-1);
    const auto max=std::numeric_limits<std::int64_t>::max();
    const std::vector<TreeLengthEdge> big{ {0,1,max-1},{1,2,1} };
    ActiveTreeDiameter e(3,big,1);
    e.set_active(0);e.set_active(2);
    assert(e.diameter()->distance==max && e.farthest(0)->distance==max);
}
