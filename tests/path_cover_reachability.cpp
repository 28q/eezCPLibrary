#include "../fast/graph/PathCoverReachability.hpp"
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <numeric>
#include <random>
#include <stdexcept>
#include <vector>

using Index=eez::fast::PathCoverReachability;
using Edges=std::vector<std::pair<int,int>>;
using Paths=std::vector<std::vector<int>>;

static void check(int n,const Edges& edges,const Paths& paths) {
    const Index index(n,edges,paths);
    assert(index.path_count()==static_cast<int>(paths.size()));
    std::vector<std::vector<bool>> connected(n,std::vector<bool>(n));
    for(auto [u,v]:edges) connected[u][v]=true;
    auto reach=connected;
    for(int i=0;i<n;++i) reach[i][i]=true;
    for(int k=0;k<n;++k) for(int i=0;i<n;++i) for(int j=0;j<n;++j)
        reach[i][j]=reach[i][j] || (reach[i][k] && reach[k][j]);
    Edges essential;
    for(int i=0;i<n;++i) {
        int count=0;
        for(int j=0;j<n;++j) {
            assert(index.reachable(i,j)==reach[i][j]); count+=reach[i][j];
            if (connected[i][j]) {
                bool necessary=true;
                for(int k=0;k<n;++k) if(i!=k && k!=j && reach[i][k] && reach[k][j]) necessary=false;
                if (necessary) essential.emplace_back(i,j);
            }
        }
        assert(index.reachable_count(i)==count);
        for (std::size_t c=0;c<paths.size();++c) {
            std::vector<int> expected;
            for(int v:paths[c]) if(reach[i][v]) expected.push_back(v);
            auto suffix=index.reachable_suffix(i,static_cast<int>(c));
            assert(std::equal(expected.begin(),expected.end(),suffix.begin(),suffix.end()));
        }
    }
    auto got=index.reduction_edges(); std::sort(got.begin(),got.end());
    assert(got==essential);
}

template<class Error,class Fn> static void rejects(Fn f) {
    bool bad=false;
    try { f(); } catch (const Error&) { bad=true; } assert(bad);
}
int main() {
    check(0,{},{}); check(3,{},{{1},{0},{2}});
    check(4,{{1,3},{3,2},{1,2},{2,0},{1,0},{3,0},{3,0}},{{1,3,2},{0}});
    // The first vertex's second path becomes reachable only via the next vertex on its own path.
    check(4,{{0,2},{2,3},{3,1}},{{0,2},{3,1}});
    rejects<std::invalid_argument>([]{Index k(-1,{},{});});
    rejects<std::invalid_argument>([]{Index k(2,Edges{{0,1}},Paths{{},{0,1}});});
    rejects<std::invalid_argument>([]{Index k(2,{},Paths{{0}});});
    rejects<std::invalid_argument>([]{Index k(2,{},Paths{{0},{0}});});
    rejects<std::invalid_argument>([]{Index k(2,{},Paths{{0,1}});});
    rejects<std::invalid_argument>([]{Index k(2,Edges{{0,1},{1,0}},Paths{{0,1}});});
    rejects<std::out_of_range>([]{Index k(2,Edges{{0,2}},Paths{{0},{1}});});
    rejects<std::out_of_range>([]{Index k(1,{},Paths{{-1}});});
    rejects<std::length_error>([]{Index k(2,{},Paths{{0},{1}},4*sizeof(int)-1);});
    const Index one(2,Edges{{0,1}},Paths{{0},{1}},4*sizeof(int));
    rejects<std::out_of_range>([&]{one.reachable(0,2);});
    rejects<std::out_of_range>([&]{one.reachable_count(-1);});
    rejects<std::out_of_range>([&]{one.reachable_suffix(1,-1);});
    std::mt19937 g(16049);
    for(int t=0;t<500;++t) {
        const int n=1+int(g()%22), k=1+int(g()%n);
        std::vector<int> topo(n); std::iota(topo.begin(),topo.end(),0); std::shuffle(topo.begin(),topo.end(),g);
        Paths paths(k);
        for(int i=0;i<n;++i) paths[(i<k?i:static_cast<int>(g()%k))].push_back(topo[i]);
        Edges e;
        for(const auto& p:paths) for(std::size_t j=1;j<p.size();++j) e.emplace_back(p[j-1],p[j]);
        const int rate=int(g()%80);
        for(int i=0;i<n;++i) for(int j=i+1;j<n;++j) if(int(g()%100)<rate) {
            e.emplace_back(topo[i],topo[j]);
            if ((g()&7)==0) e.push_back(e.back());
        }
        std::shuffle(paths.begin(),paths.end(),g); std::shuffle(e.begin(),e.end(),g);
        check(n,e,paths);
    }
    const int n=150000;
    Paths chain(1); chain[0].resize(n); std::iota(chain[0].begin(),chain[0].end(),0);
    Edges arc;
    for(int u=n-2;u>=0;--u) {if(u+2<n) arc.emplace_back(u,u+2);arc.emplace_back(u,u+1);}
    Index index(n,arc,chain);
    assert(index.reduction_edges().size()==static_cast<std::size_t>(n-1));
    for(int i=0;i<n;i+=13) { assert(index.reachable_count(i)==n-i); assert(index.reachable_suffix(i,0).front()==i); }
}
