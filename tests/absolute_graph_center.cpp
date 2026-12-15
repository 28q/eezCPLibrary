#include "../daily/graph/AbsoluteGraphCenter.hpp"

#include <bit>
#include <cassert>
#include <random>
#include <set>

using Index=eez::daily::AbsoluteGraphCenter;
using Edge=Index::Edge;
using Wide=Index::Wide;
constexpr Wide inf=Wide(1)<<120;

static auto floyd(int n,const std::vector<Edge>& edges) {
    std::vector<std::vector<Wide>> d(n,std::vector<Wide>(n,inf));
    for(int u=0;u<n;++u) d[u][u]=0;
    for(auto [u,v,w]:edges) d[u][v]=d[v][u]=std::min(d[u][v],Wide(w));
    for(int i=0;i<n;++i) for(int u=0;u<n;++u) for(int v=0;v<n;++v)
        d[u][v]=std::min(d[u][v],d[u][i]+d[i][v]);
    return d;
}
static Wide diameter(int n,const std::vector<Edge>& e) {
    auto d=floyd(n,e);
    Wide out=0;
    for(const auto& row:d) for(Wide x:row) out=std::max(out,x);
    return out;
}
static void check_center(int n,const std::vector<Edge>& edges,const std::vector<int>& t) {
    Index index(n,edges);
    auto result=index.center(t);
    auto d=floyd(n,edges);
    Wide best=inf;
    auto value=[&](int u,int v,Wide w,Wide x) {
        Wide r=0;
        for(int s:t)
            r=std::max(r,std::min({inf,2*d[s][u]+x,2*d[s][v]+2*w-x}));
        return r;
    };
    for(int u=0;u<n;++u) best=std::min(best,value(u,u,0,0));
    for(auto [u,v,w]:edges) for(Wide x=0;x<=2*Wide(w);++x)
        best=std::min(best,value(u,v,w,x));
    assert(result.has_value()==(best!=inf));
    if(result) {
        assert(result->twice_radius==best);
        if(result->edge==-1) {
            int u=result->vertex;
            assert(0<=u && u<n && value(u,u,0,0)==best);
        } else {
            auto [u,v,w]=edges.at(result->edge);
            assert(result->vertex==-1 && result->twice_offset>0 &&
                   result->twice_offset<2*Wide(w));
            assert(value(u,v,w,result->twice_offset)==best);
        }
    }
}
static void check_tree(int n,const std::vector<Edge>& edges) {
    Index index(n,edges);
    auto got=index.minimum_diameter_spanning_tree();
    Wide best=inf;
    for(unsigned mask=0;mask<(1u<<edges.size());++mask) if(std::popcount(mask)==n-1) {
        std::vector<Edge> subset;
        for(unsigned i=0;i<edges.size();++i) if((mask>>i)&1u) subset.push_back(edges[i]);
        best=std::min(best,diameter(n,subset));
    }
    assert(bool(got)==(best!=inf));
    if(got) {
        std::vector<Edge> certificate;
        std::set<int> ids(got->edges.begin(),got->edges.end());
        assert(int(got->edges.size())==n-1 && ids.size()==got->edges.size());
        for(int i:ids) certificate.push_back(edges.at(i));
        assert(got->center.twice_radius==best && diameter(n,certificate)==best);
    }
}
int main() {
    std::mt19937 rng(415132);
    for(int t=0;t<4300;++t) {
        int n=1+rng()%7,m=rng()%12;
        std::vector<Edge> edges;
        for(int i=0;i<m;++i) edges.push_back({int(rng()%n),int(rng()%n),rng()%8});
        std::vector<int> labels;
        for(int i=0;i<n;++i) if(rng()%2) labels.push_back(i);
        if(labels.empty()) labels.push_back(rng()%n);
        if(t%3==0) labels.push_back(labels.front());
        check_center(n,edges,labels);
        if(t<1250) check_tree(n,edges);
    }
    const Wide max=std::numeric_limits<Index::Weight>::max();
    using W=Index::Weight;
    Index extremes(4,{{0,1,W(max)},{1,2,W(max)},{2,3,W(max)}});
    auto tree=extremes.minimum_diameter_spanning_tree();
    assert(tree && tree->center.twice_radius==3*max &&
           tree->center.edge==1 && tree->center.twice_offset==max);
    assert(tree->edges.size()==3);
    check_tree(3,{{0,1,W(max)},{1,2,W(max)},{0,2,0},{0,0,W(max)}});
    Index disconnected(3,{{0,1,W(max)},{1,1,0},{2,2,1}});
    const int a[]={1,0},b[]={1,2};
    auto c=disconnected.center(a);
    assert(c && c->twice_radius==max && c->twice_offset==max);
    assert(!disconnected.center(b) && !disconnected.minimum_diameter_spanning_tree());
}
