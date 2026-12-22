#include "../fast/graph/CographCotree.hpp"
#include <algorithm>
#include <array>
#include <cassert>
#include <cstdint>
#include <limits>
#include <numeric>
#include <random>
#include <stdexcept>
#include <vector>
using E=std::pair<int,int>;
using Edges=std::vector<E>;
using M=std::vector<std::vector<bool>>;
using W=std::int64_t;
using Tree=eez::fast::CographCotree;
using eez::fast::cograph_cotree;

template<class Error,class F> static void rejects(F f) {
    bool pass=false;try {f();} catch(const Error&){pass=true;}assert(pass);
}
static bool p4free(const M& g) {
    const int n=static_cast<int>(g.size());
    for(int a=0;a<n;++a) for(int b=0;b<a;++b)
        for(int c=0;c<b;++c) for(int d=0;d<c;++d) {
            std::array<int,4> v{a,b,c,d},degree{};
            for(int i=0;i<4;++i) for(int j=0;j<i;++j)
                if(g[v[i]][v[j]]) {++degree[i];++degree[j];}
            std::sort(degree.begin(),degree.end());
            if(degree==std::array<int,4>{1,1,2,2}) return false;
        }
    return true;
}
static int colors(const M& g) {
    const int n=static_cast<int>(g.size());
    std::vector<int> mark(n);
    const auto visit=[&](auto&& self,int i,int k)->bool {
        if(i==n) return true;
        for(int c=0;c<k;++c) {
            bool ok=true;
            for(int j=0;j<i;++j) if(g[i][j] && mark[j]==c) {ok=false;break;}
            if(ok) {mark[i]=c;if(self(self,i+1,k)) return true;}
        }
        return false;
    };
    for(int k=0;k<n;++k) if(visit(visit,0,k)) return k;
    return n;
}
static void cover(int n,const Edges& edges,bool exhaustive) {
    M expected(n,std::vector<bool>(n));
    for(auto [u,v]:edges) expected[u][v]=expected[v][u]=true;
    const auto t=cograph_cotree(n,edges);
    assert(bool(t)==p4free(expected));
    if(!t) return;
    assert(t->vertex_count()==n);
    if(!n) {
        assert(t->root()==-1 && t->nodes().empty() && t->coloring().color_count==0);
        assert(t->maximum_weight_clique({}).vertices.empty());
        return;
    }
    assert(t->root()==2*n-2 && t->nodes().size()==static_cast<std::size_t>(2*n-1));
    const auto ns=t->nodes();
    std::vector<std::vector<int>> leaves(ns.size());
    M implied(n,std::vector<bool>(n));
    for(int u=0;u<n;++u) {assert(ns[u].left==-1 && ns[u].right==-1);leaves[u]={u};}
    for(int u=n;u<=t->root();++u) {
        const auto [a,b,join]=ns[u];
        assert(0<=a && a<u && 0<=b && b<u);
        for(int x:leaves[a]) for(int y:leaves[b]) {
            assert(x!=y && !implied[x][y]);
            implied[x][y]=implied[y][x]=join;
        }
        leaves[u]=leaves[a];leaves[u].insert(leaves[u].end(),leaves[b].begin(),leaves[b].end());
    }
    assert(expected==implied && leaves.back().size()==static_cast<std::size_t>(n));
    const auto col=t->coloring();
    assert(col.color.size()==static_cast<std::size_t>(n));
    for(int u=0;u<n;++u) {
        assert(0<=col.color[u] && col.color[u]<col.color_count);
        for(int v=0;v<u;++v) if(expected[u][v]) assert(col.color[u]!=col.color[v]);
    }
    if(!exhaustive) return;
    assert(col.color_count==colors(expected));
    std::vector<W> weights(n);
    for(int i=0;i<n;++i) weights[i]=(int(edges.size())+i*13)%25-12;
    for(bool clique:{false,true}) {
        const auto got=clique?t->maximum_weight_clique(weights):t->maximum_weight_independent_set(weights);
        W best=0;
        for(unsigned s=0;s<(1u<<n);++s) {
            W w=0;bool ok=true;
            for(int u=0;u<n;++u) if(s>>u&1) {
                w+=weights[u];
                for(int v=0;v<u;++v) if((s>>v&1) && expected[u][v]!=clique) ok=false;
            }
            if(ok) best=std::max(best,w);
        }
        W actual=0;std::vector<bool> used(n);
        for(int u:got.vertices) {
            assert(0<=u && u<n && !used[u]);
            actual+=weights[u];
            for(int v=0;v<n;++v) if(used[v]) assert(expected[u][v]==clique);
            used[u]=true;
        }
        assert(actual==got.weight && got.weight==best);
    }
}
int main() {
    rejects<std::invalid_argument>([]{cograph_cotree(-1,{});});
    rejects<std::length_error>([]{cograph_cotree(std::numeric_limits<int>::max(),{});});
    rejects<std::out_of_range>([]{cograph_cotree(2,Edges{{0,2}});});
    rejects<std::invalid_argument>([]{cograph_cotree(2,Edges{{1,1}});});
    rejects<std::invalid_argument>([]{cograph_cotree(3,Edges{{1,2},{2,1}});});
    assert(!cograph_cotree(4,Edges{{0,1},{1,2},{2,3}}));
    const auto pair=cograph_cotree(2,Edges{{0,1}}),independent=cograph_cotree(2,{});
    constexpr W mx=std::numeric_limits<W>::max(),mn=std::numeric_limits<W>::min();
    const W over[]{mx,1},extreme[]{mx,mn},negative[]{mn,-1};
    rejects<std::invalid_argument>([&]{pair->maximum_weight_clique({});});
    rejects<std::overflow_error>([&]{pair->maximum_weight_clique(over);});
    rejects<std::overflow_error>([&]{independent->maximum_weight_independent_set(over);});
    assert(pair->maximum_weight_clique(extreme).weight==mx);
    assert(independent->maximum_weight_independent_set(extreme).weight==mx);
    assert(pair->maximum_weight_independent_set(negative).vertices.empty());
    for(int n=0;n<=6;++n) {
        for(unsigned mask=0;mask<(1u<<(n*(n-1)/2));++mask) {
            Edges e;unsigned j=0;
            for(int u=0;u<n;++u) for(int v=0;v<u;++v,++j)
                if(mask>>j&1) e.emplace_back(u,v);
            cover(n,e,true);
        }
    }
    std::mt19937 rng(871507);
    for(int trial=0;trial<400;++trial) {
        const int n=7+static_cast<int>(rng()%19);
        Edges e;
        std::vector<int> perm(n);std::iota(perm.begin(),perm.end(),0);
        std::shuffle(perm.begin(),perm.end(),rng);
        for(int u=0;u<n;++u) for(int v=0;v<u;++v)
            if(trial%3==0 ? (u&1)!=0 : rng()%5<static_cast<unsigned>(trial%5))
                e.emplace_back(perm[u],perm[v]);
        std::shuffle(e.begin(),e.end(),rng);cover(n,e,false);
    }
    const int n=120000;
    Edges matching;
    for(int u=n-2;u>=0;u-=2) matching.emplace_back(u+1,u);
    const auto q=cograph_cotree(n,matching);
    assert(q && q->coloring().color_count==2);
    const std::vector<W> all(n,1);
    assert(q->maximum_weight_clique(all).weight==2);
    assert(q->maximum_weight_independent_set(all).weight==n/2);
    Edges deep;
    for(int u=1;u<1200;u+=2) for(int v=0;v<u;++v) deep.emplace_back(u,v);
    const auto r=cograph_cotree(1200,deep);
    assert(r && r->coloring().color_count==601);
}
