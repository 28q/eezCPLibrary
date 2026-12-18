#include "../daily/graph/UnicyclicGraphDiameter.hpp"
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <limits>
#include <random>
#include <stdexcept>
#include <utility>
#include <vector>
using namespace eez::daily;

int main() {
    using I=std::int64_t;
    std::mt19937 gen(423562);
    auto r=[&](unsigned n){return static_cast<int>(gen()%n);};
    for(int it=0;it<6400;++it) {
        const int n=1+r(16);
        std::vector<TreeLengthEdge> edges;
        for(int i=1;i<n;++i) edges.push_back({i,r(i),r(25)});
        edges.push_back({r(n),r(n),r(25)});
        std::shuffle(edges.begin(),edges.end(),gen);
        std::vector<std::vector<I>> d(n,std::vector<I>(n,100000));
        for(int u=0;u<n;++u) d[u][u]=0;
        for(auto [a,b,w]:edges) d[a][b]=d[b][a]=std::min(d[a][b],w);
        for(int k=0;k<n;++k) for(int i=0;i<n;++i) for(int j=0;j<n;++j)
            d[i][j]=std::min(d[i][j],d[i][k]+d[k][j]);
        I opt=-1;
        std::pair<int,int> endpoints;
        for(int u=0;u<n;++u) for(int v=u;v<n;++v) if(d[u][v]>opt) {
            opt=d[u][v];endpoints={u,v};
        }
        const auto got=unicyclic_graph_diameter(n,edges);
        assert(got.distance==opt && (std::pair{got.from,got.to}==endpoints));
        assert(got.vertices.front()==got.from && got.vertices.back()==got.to && got.vertices.size()==got.edges.size()+1);
        std::vector<bool> seen(n);
        for(int v:got.vertices) {assert(!seen.at(v));seen[v]=true;}
        I path=0;
        for(std::size_t i=0;i<got.edges.size();++i) {
            auto [u,v,w]=edges.at(got.edges[i]);
            assert((u==got.vertices[i] && v==got.vertices[i+1]) || (v==got.vertices[i] && u==got.vertices[i+1]));
            path+=w;
        }
        assert(path==got.distance);
    }
    const std::vector<TreeLengthEdge> parallel{ {0,1,2}, {0,1,9}, {1,2,3} };
    assert(unicyclic_graph_diameter(3,parallel).distance==5);
    const std::vector<TreeLengthEdge> max{ {0,0,0}, {0,1,std::numeric_limits<I>::max()} };
    assert(unicyclic_graph_diameter(2,max).distance==std::numeric_limits<I>::max());
    const std::vector<TreeLengthEdge> disconnected{ {0,0,1}, {1,1,1} };
    try { (void)unicyclic_graph_diameter(2,disconnected);assert(false); }
    catch(const std::invalid_argument&) {}
    constexpr int n=170000;
    std::vector<TreeLengthEdge> ring;
    for(int v=0;v<n;++v) ring.push_back({v,(v+1)%n,1});
    const auto diameter=unicyclic_graph_diameter(n,ring);
    assert(diameter.distance==n/2 && diameter.from==0 && diameter.to==n/2);
    assert(diameter.edges.size()==static_cast<std::size_t>(n/2));
}
