#include "../fast/tree/ActiveForestBestPair.hpp"
#include <algorithm>
#include <bit>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <limits>
#include <optional>
#include <random>
#include <tuple>
#include <utility>
#include <vector>

using S=eez::fast::ActiveForestBestPair;
using I=S::I;
using W=S::Wide;
using E=S::Edge;
using P=S::Pair;
using C=std::uint8_t;
constexpr W absent=W(1)<<120;

static std::vector<W> paths(int n,const std::vector<E>& edge){
    std::vector<std::vector<std::pair<int,I>>> adj(n);
    for(auto [a,b,w]:edge){adj[a].push_back({b,w});adj[b].push_back({a,w});}
    std::vector<W> out(std::size_t(n)*n,absent);
    for(int v=0;v<n;v++){
        std::vector<int> visit{v};
        out[v*n+v]=0;
        for(std::size_t i=0;i<visit.size();i++){
            const int u=visit[i];
            for(auto [a,w]:adj[u])if(out[v*n+a]==absent){
                out[v*n+a]=out[v*n+u]+w;visit.push_back(a);
            }
        }
    }
    return out;
}
static std::pair<std::optional<P>,std::optional<P>> brute(int n,
              const std::vector<W>& distance,const std::vector<I>& fees,
              const std::vector<C>& groups,const std::vector<bool>& a){
    std::optional<P> lo,hi;
    for(int i=0;i<n;i++)if(a[i])for(int j=i+1;j<n;j++)if(a[j]){
        if(distance[i*n+j]==absent||(!groups.empty()&&groups[i]==groups[j]))continue;
        const W d=distance[i*n+j]+fees[i]+fees[j];
        if(!lo||d<lo->value)lo=P{d,i,j};
        if(!hi||d>hi->value)hi=P{d,i,j};
    }
    return {lo,hi};
}
static std::size_t checked=0;
static void compare(int n,const std::vector<W>& w,const std::vector<I>& f,const std::vector<C>& c,
                    const std::vector<bool>& a,const S& low,const S& high){
    const auto [lo,hi]=brute(n,w,f,c,a);
    assert(low.best()==lo&&high.best()==hi);
    ++checked;
}
static void all_subsets(int n,const std::vector<E>& e,const std::vector<I>& f,const std::vector<C>& c){
    const auto w=paths(n,e);
    S low(n,e,f,c),high(n,e,f,c,S::Objective::maximum);
    std::vector<bool>a(n);
    for(unsigned z=0;z<(1u<<n);z++){
        if(z){
            const int i=std::countr_zero(z);
            a[i]=!a[i];
            assert(low.set_active(i,a[i])&&high.set_active(i,a[i]));
            assert(low.active(i)==a[i]&&high.active(i)==a[i]);
        }
        compare(n,w,f,c,a,low,high);
    }
}
int main(){
    constexpr I L=std::numeric_limits<I>::min(),H=std::numeric_limits<I>::max();
    all_subsets(0,{}, {},{});
    all_subsets(6,{{0,1,L},{1,2,H},{1,3,L},{4,5,H}},{L,H,L,H,H,L},{});
    all_subsets(6,{{0,1,L},{1,2,H},{1,3,L},{4,5,H}},{L,H,L,H,H,L},{0,1,1,0,1,0});
    all_subsets(8,{{0,1,0},{1,2,0},{2,3,0},{3,4,0},{4,5,0},{5,6,0},{6,7,0}},
                std::vector<I>(8),{0,1,1,0,0,1,0,1});
    all_subsets(8,{{0,1,1},{0,2,1},{0,3,1},{0,4,1},{0,5,1},{0,6,1},{0,7,1}},
                std::vector<I>(8),{0,1,1,0,0,1,0,1});
    std::mt19937_64 gen(433082711);
    for(int k=0;k<2400;k++){
        const int n=1+int(gen()%47);
        std::vector<E> e;
        std::vector<I> f(n);
        std::vector<C> c(k%2?n:0);
        for(int i=1;i<n;i++)if(gen()%6!=0)
            e.push_back({i,int(gen()%i),k%17==0?(gen()%2?L:H):I(gen()%41)-20});
        for(auto& a:f)a=k%19==0?(gen()%2?L:H):I(gen()%63)-31;
        for(auto& a:c)a=static_cast<C>(gen()%2);
        const auto w=paths(n,e);
        S low(n,e,f,c),high(n,e,f,c,S::Objective::maximum);
        std::vector<bool> a(n);
        for(int j=0;j<61;j++){
            const int i=int(gen()%n);
            const bool on=gen()%2;
            const bool changed=a[i]!=on;
            a[i]=on;
            assert(low.set_active(i,on)==changed&&high.set_active(i,on)==changed);
            assert(low.active(i)==on&&high.active(i)==on);
            compare(n,w,f,c,a,low,high);
        }
    }
    {
        constexpr int n=65000;
        std::vector<E> path;
        for(int i=1;i<n;i++)path.push_back({i-1,i,H});
        std::vector<I> f(n,L);
        S idx(n,path,f,{},S::Objective::maximum);
        idx.set_active(0);idx.set_active(n-1);idx.set_active(7);
        assert((idx.best()==P{W(n-1)*H+W(2)*L,0,n-1}));
        idx.set_active(0,false);
        assert((idx.best()==P{W(n-8)*H+W(2)*L,7,n-1}));
    }
    bool cyc=false,side=false,bad=false;
    try {S x(4,std::vector<E>{{0,1,0},{1,2,0},{0,2,0}});}
    catch(const std::invalid_argument&){cyc=true;}
    try {S x(1,{}, {},std::vector<C>{2});}
    catch(const std::invalid_argument&){side=true;}
    try { S x(2,{}); x.set_active(2);}
    catch(const std::out_of_range&){bad=true;}
    assert(cyc&&side&&bad);
    std::cout<<checked<<" independent signed forest states, both objectives; 65k full-range path\n";
}
