#include "../daily/tree/EqualDistanceTreeVertices.hpp"
#include <cassert>
#include <random>

using namespace eez::daily;
int main() {
    using W=std::uint64_t;
    std::mt19937 rng(994704);
    for(int trial=0;trial<3400;++trial) {
        int n=1+rng()%54;
        std::vector<TreeLengthEdge> edges;
        std::vector<std::vector<std::pair<int,int>>> g(n);
        for(int v=1;v<n;++v) {
            int p=trial%4?static_cast<int>(rng()%v):v-1;
            int w=rng()%8;
            edges.push_back({p,v,w});g[p].emplace_back(v,w);g[v].emplace_back(p,w);
        }
        std::vector<std::vector<int>> dist(n,std::vector<int>(n,-1));
        for(int s=0;s<n;++s) {
            std::vector<int> q{s};dist[s][s]=0;
            for(std::size_t i=0;i<q.size();++i)for(auto [v,w]:g[q[i]])if(dist[s][v]<0) {
                dist[s][v]=dist[s][q[i]]+w;q.push_back(v);
            }
        }
        std::vector<W> weights(n);
        for(auto& w:weights)w=rng()%30;
        EqualDistanceTreeVertices x(n,edges,weights);
        for(int q=0;q<62;++q) {
            const int p=rng()%n;
            weights[p]=rng()%30;x.set_mass(p,weights[p]);
            const int u=rng()%n,v=rng()%n;
            int c=0;W w=0;
            for(int a=0;a<n;++a)if(dist[u][a]==dist[v][a]){++c;w+=weights[a];}
            const auto z=x.query(u,v);
            assert(z.count==c && z.mass==w);
            assert(bool(z.midpoint)==(dist[u][v]>0 && c>0));
            if(z.midpoint) {
                const int m=*z.midpoint;
                assert(dist[u][m]==dist[v][m] && dist[u][m]+dist[v][m]==dist[u][v]);
            }
        }
    }
    const std::vector<TreeLengthEdge> a{ {0,1,1},{0,2,1},{1,3,1} };
    const EqualDistanceTreeVertices sample1(4,a);
    assert(sample1.query(1,2).count==1);
    const std::vector<TreeLengthEdge> b{ {0,1,1},{1,2,1},{1,3,1} };
    const EqualDistanceTreeVertices sample2(4,b);
    assert(sample2.query(0,1).count==0 && sample2.query(0,2).count==2);
    constexpr int n=165000;
    std::vector<TreeLengthEdge> line;
    for(int v=1;v<n;++v) line.push_back({v-1,v,v<n/2?0:2});
    EqualDistanceTreeVertices x(n,line);
    assert(x.query(0,1).count==n);
    assert(x.query(0,n-1).count==1);
    assert(x.query(0,n-2).count==0);
    const auto lim=std::numeric_limits<W>::max();
    EqualDistanceTreeVertices y(2,std::vector<TreeLengthEdge>{ {0,1,0} },std::vector<W>{lim-3,3});
    assert(y.query(0,1).mass==lim);
    y.set_mass(1,0);
    y.set_mass(0,4);
    assert(y.query(0,1).mass==4);
}
