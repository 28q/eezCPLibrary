#include "../daily/graph/UniformSpanningForest.hpp"
#include <algorithm>
#include <bit>
#include <cassert>
#include <cstddef>
#include <numeric>
#include <random>
#include <set>
#include <utility>
#include <vector>
using namespace eez::daily;

static void validate(int n,const std::vector<std::pair<int,int>>& e,const UniformSpanningForest& x) {
    std::vector<int> labels(n);
    std::iota(labels.begin(),labels.end(),0);
    auto join=[&](int a,int b) {
        const auto c=labels[a],d=labels[b];
        for(int& z:labels) if(z==c) z=d;
    };
    for(auto [u,v]:e) join(u,v);
    const std::vector<int> oracle=labels;
    std::iota(labels.begin(),labels.end(),0);
    std::set<std::size_t> used;
    for(auto i:x.edges) {
        auto [u,v]=e.at(i);
        assert(labels[u]!=labels[v] && used.insert(i).second);
        join(u,v);
    }
    assert(x.parent.size()==static_cast<std::size_t>(n) && x.parent_edge.size()==x.parent.size());
    std::vector<int> roots;
    for(int u=0;u<n;++u) {
        for(int v=0;v<n;++v) assert((labels[u]==labels[v])==(oracle[u]==oracle[v]));
        if(x.parent[u]<0) {roots.push_back(u);assert(x.parent_edge[u]==e.size());}
        else {
            const auto id=x.parent_edge[u];
            const auto [a,b]=e.at(id);
            assert(used.contains(id));
            assert((a==u && b==x.parent[u]) || (b==u && a==x.parent[u]));
        }
        int v=u,steps=0;
        while(x.parent[v]>=0) {v=x.parent[v];assert(++steps<n);}
        for(int w=0;w<v;++w) assert(labels[w]!=labels[u]); // smallest-ID root
    }
    assert(roots==x.roots);
    assert(x.edges.size()+roots.size()==static_cast<std::size_t>(n));
}

template<class RNG>
static void distribution(RNG& rng) {
    // Two independent components: a triangle with a duplicated edge, and one parallel pair.
    constexpr int n=5;
    const std::vector<std::pair<int,int>> e{ {0,1}, {0,1}, {1,2}, {2,0}, {0,0}, {3,4}, {3,4} };
    std::vector<int> histogram(1U<<e.size(),-1);
    int options=0;
    for(unsigned subset=0;subset<(1U<<e.size());++subset) if(std::popcount(subset)==3) {
        std::vector<int> labels(n);
        std::iota(labels.begin(),labels.end(),0);
        bool valid=true;
        for(std::size_t i=0;i<e.size();++i) if(subset>>i&1U) {
            auto [u,v]=e[i];
            const int a=labels[u],b=labels[v];
            if(a==b) {valid=false;break;}
            for(int& z:labels) if(z==a) z=b;
        }
        if(valid) {histogram[subset]=0;++options;}
    }
    assert(options==10);
    constexpr int repetitions=41000;
    for(int it=0;it<repetitions;++it) {
        const auto x=sample_uniform_spanning_forest(n,e,rng);
        unsigned mask=0;
        for(auto id:x.edges) { assert(!(mask>>id&1U));mask|=1U<<id; }
        assert(histogram[mask]>=0);
        ++histogram[mask];
        if(it%100==0) validate(n,e,x);
    }
    for(int a:histogram) if(a>=0) assert(a>=3700 && a<=4500);
}

int main() {
    std::mt19937_64 rng(124895);
    std::minstd_rand rng2(5611);
    distribution(rng);
    distribution(rng2);
    for(int it=0;it<3400;++it) {
        const int n=rng()%22,m=n?rng()%70:0;
        std::vector<std::pair<int,int>> e;
        for(int i=0;i<m;++i) e.emplace_back(rng()%n,rng()%n);
        validate(n,e,sample_uniform_spanning_forest(n,e,rng));
    }
    constexpr int n=170000;
    std::vector<std::pair<int,int>> chain;
    for(int i=0;i+1<n;++i) chain.emplace_back(i,i+1);
    auto snapshot=rng;
    const auto path=sample_uniform_spanning_forest(n,chain,rng);
    assert(rng==snapshot && path.edges.size()==chain.size() && path.roots==std::vector<int>{0});
    for(int i=1;i<n;++i) assert(path.parent[i]==i-1 && path.parent_edge[i]==static_cast<std::size_t>(i-1));
}
