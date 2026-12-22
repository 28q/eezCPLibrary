#include "../fast/optimization/ForestIsotonicRegression.hpp"
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <iostream>
#include <limits>
#include <numeric>
#include <optional>
#include <random>
#include <vector>
using S=eez::fast::ForestIsotonicRegression;
using I=S::Coordinate;
using U=S::Cost;
using W=__int128_t;
using Vert=S::Vertex;
using Obs=S::Observation;
constexpr U inf=U(1)<<125;

static U objective(const std::vector<I>& y,const std::vector<Obs>& terms){
    U cost=0;
    for(auto t:terms){
        const W d=W(y[t.vertex])-t.target;
        cost+=d<0?U(-d)*t.below:U(d)*t.above;
    }
    return cost;
}
static bool feasible(const std::vector<I>& y,const std::vector<Vert>& v){
    for(std::size_t i=0;i<v.size();i++){
        if(y[i]<v[i].lower||y[i]>v[i].upper)return false;
        if(v[i].parent>=0&&W(y[i])<W(y[v[i].parent])+v[i].gap)return false;
    }
    return true;
}
static std::optional<S::Result> brute(const std::vector<Vert>& v,const std::vector<Obs>& t){
    std::vector<I> y(v.size()),ans;
    U best=inf;
    const auto dfs=[&](auto&& rec,std::size_t i)->void {
        if(i==v.size()){
            if(!feasible(y,v))return;
            auto z=objective(y,t);
            if(z<best){best=z;ans=y;}
            else if(z==best)for(std::size_t j=0;j<y.size();j++)ans[j]=std::min(ans[j],y[j]);
            return;
        }
        for(I x=v[i].lower;x<=v[i].upper;x++){y[i]=x;rec(rec,i+1);}
    };
    dfs(dfs,0);
    if(best==inf)return std::nullopt;
    return S::Result{ans,best};
}
static std::optional<S::Result> label_dp(const std::vector<Vert>& v,const std::vector<Obs>& t){
    std::vector<std::vector<std::size_t>> ch(v.size());
    std::vector<std::size_t> order;
    for(std::size_t i=0;i<v.size();i++){
        if(v[i].parent<0)order.push_back(i);else ch[v[i].parent].push_back(i);
    }
    for(std::size_t k=0;k<order.size();k++)
        for(auto c:ch[order[k]])order.push_back(c);
    std::vector<std::vector<U>> value(v.size());
    for(std::size_t k=order.size();k--;){
        const auto i=order[k];
        for(I x=v[i].lower;x<=v[i].upper;x++){
            U now=0;
            for(auto q:t)if(q.vertex==int(i)){
                W d=W(x)-q.target;
                now+=d<0?U(-d)*q.below:U(d)*q.above;
            }
            for(auto c:ch[i]){
                U best=inf;
                for(I y=std::max(v[c].lower,x+v[c].gap);y<=v[c].upper;y++)
                    best=std::min(best,value[c][std::size_t(y-v[c].lower)]);
                if(best==inf){now=inf;break;}
                now+=best;
            }
            value[i].push_back(now);
        }
    }
    S::Result out{std::vector<I>(v.size()),U(0)};
    for(auto i:order){
        U best=inf;
        const auto p=v[i].parent;
        for(I x=p<0?v[i].lower:std::max(v[i].lower,out.labels[p]+v[i].gap);x<=v[i].upper;x++){
            auto q=value[i][std::size_t(x-v[i].lower)];
            if(q<best){best=q;out.labels[i]=x;}
        }
        if(best==inf)return std::nullopt;
        if(p<0)*out.cost+=best;
    }
    return out;
}
static void compare(const std::vector<Vert>& v,const std::vector<Obs>& t,bool exhaustive){
    const auto a=S::solve(v,t),b=label_dp(v,t);
    assert(bool(a)==bool(b));
    if(a){
        assert(a->labels==b->labels&&a->cost==b->cost);
        assert(feasible(a->labels,v)&&a->cost==objective(a->labels,t));
    }
    if(exhaustive){
        const auto r=brute(v,t);
        assert(bool(a)==bool(r));
        if(a)assert(a->labels==r->labels&&a->cost==r->cost);
    }
}
int main(){
    compare({}, {}, true);
    std::mt19937_64 rng(18754911);
    for(int tc=0;tc<9700;tc++){
        const int n=tc<1200?int(rng()%7):int(rng()%42);
        std::vector<Vert> v(n);
        std::vector<Obs> t;
        std::vector<int> ix(n);
        std::iota(ix.begin(),ix.end(),0);
        std::shuffle(ix.begin(),ix.end(),rng);
        for(int i=0;i<n;i++){
            const int p=i&&rng()%4?ix[rng()%i]:-1;
            I l=I(rng()%9)-4,r=I(rng()%9)-4;
            if(tc%4==0||tc%4==1){l=-4;r=4;}
            if(l>r)std::swap(l,r);
            v[ix[i]]={p,tc%4==0?0:I(rng()%7)-3,l,r};
            for(auto k=rng()%5;k;k--)
                t.push_back({ix[i],I(rng()%15)-7,rng()%7,rng()%7});
        }
        std::shuffle(t.begin(),t.end(),rng);
        compare(v,t,tc<1200);
    }
    constexpr I L=std::numeric_limits<I>::min(),R=std::numeric_limits<I>::max();
    constexpr auto M=std::numeric_limits<S::Weight>::max();
    {
        const std::vector<Vert> v{{-1,100,R,R},{-1,100,R,R}};
        const std::vector<Obs> one{{0,L,M,M}},two{{0,L,M,M},{1,L,M,M}};
        auto a=S::solve(v,one),b=S::solve(v,two);
        assert(a&&b&&a->cost==U(M)*M&&!b->cost);
        assert(a->labels==std::vector<I>({R,R})&&b->labels==a->labels);
    }
    {
        const std::vector<Vert> v{{1,R,0,R},{2,R,-1,R},{-1,0,L,L}};
        const auto a=S::solve(v,std::vector<Obs>{{0,L,0,0},{1,R,M,0},{1,L,0,M}});
        assert(a&&a->labels==std::vector<I>({R-1,-1,L}));
        assert(a->cost==U(M)*M);
    }
    {
        const std::vector<Vert> v{{-1,0,1,2},{0,R,-10,-9}};
        assert(!S::solve(v,{}));
        bool cycle=false,bad=false;
        try { S::solve(std::vector<Vert>{{1},{0}},{}); }
        catch(const std::invalid_argument&){cycle=true;}
        try { S::solve(std::vector<Vert>{{}},std::vector<Obs>{{1,0}}); }
        catch(const std::invalid_argument&){bad=true;}
        assert(cycle&&bad);
    }
    {
        constexpr int n=180000;
        std::vector<Vert> v(n);
        std::vector<Obs> t;
        t.reserve(n);
        for(int i=0;i<n;i++){v[i].parent=i-1;t.push_back({i,n-i,1,1});}
        auto a=S::solve(v,t);
        assert(a&&a->labels.front()==n/2&&a->labels.back()==n/2&&a->cost==U(n/2)*(n/2));
    }
    std::cout<<"9701 independent bounded forest optimizations (1201 exhaustive) and signed-limit/deep checks\n";
}
