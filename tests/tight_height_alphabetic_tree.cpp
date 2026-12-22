#include "../fast/dp/TightHeightAlphabeticTree.hpp"
#include <cassert>
#include <iostream>
#include <random>
using S=eez::fast::TightHeightAlphabeticTree;
using I=S::I64;using W=S::Wide;using V=std::vector<I>;
using C=S::Cost;using Table=std::vector<std::vector<C>>;
constexpr W inf=W(1)<<120;
using Shapes=std::vector<std::vector<int>>;
static std::vector<Shapes> shapes(int n) {
    std::vector<Shapes> out(n+1);out[0].push_back({});out[1].push_back({0});
    for(int m=2;m<=n;++m)for(int l=1;l<m;++l){
        for(const auto& a:out[l])for(const auto& b:out[m-l]){
            std::vector<int> depths;
            for(int x:a)depths.push_back(x+1);
            for(int x:b)depths.push_back(x+1);
            out[m].push_back(std::move(depths));
        }
    }
    return out;
}
template<class F> static W shape_optimum(const Shapes& shapes,F cost,int h){
    W best=inf;
    for(const auto& d:shapes){
        W sum=0;
        for(int i=0;i<int(d.size());++i){
            W v=d[i]<=h?cost(i,d[i]):inf;
            if(v==inf){sum=inf;break;}
            sum+=v;
        }
        best=std::min(sum,best);
    }
    return best;
}
static W direct_split(const Table& a,int h) {
    int n=int(a.size());if(!n)return 0;
    std::vector<std::vector<W>> dp(h+1,std::vector<W>(std::size_t(n)*n,inf));
    for(int d=h;d>=0;--d)for(int l=0;l<n;++l){
        if(a[l][d])dp[d][std::size_t(l)*n+l]=*a[l][d];
        if(d==h)continue;
        for(int r=l+1;r<n;++r)for(int mid=l;mid<r;++mid){
            W x=dp[d+1][std::size_t(l)*n+mid],y=dp[d+1][std::size_t(mid+1)*n+r];
            if(x!=inf && y!=inf)dp[d][std::size_t(l)*n+r]=std::min(dp[d][std::size_t(l)*n+r],x+y);
        }
    }
    return dp[0][n-1];
}
template<class F> static void witness(const S::Result& out,int n,int h,F cost) {
    assert(int(out.depths.size())==n);
    W w=0;std::vector<int> stack;
    for(int i=0;i<n;++i){
        int depth=out.depths[i];assert(depth>=0 && depth<=h);
        W v=cost(i,depth);assert(v!=inf);w+=v;
        stack.push_back(depth);
        while(stack.size()>1 && stack[stack.size()-2]==stack.back()){
            stack.pop_back();assert(stack.back()>0);--stack.back();
        }
    }
    assert(w==out.cost && stack==(n?std::vector<int>{0}:std::vector<int>{}));
}
static void check(const Table& a,int h,W best){
    auto cost=[&](int i,int d){return a[i][d];};
    auto r=S::solve(a.size(),h,cost);
    auto z=S::solve(a.size(),h,cost,{false});
    assert(bool(r)==(best!=inf) && bool(z)==bool(r));
    if(r){
        assert(r->cost==best && z->cost==best && z->depths.empty());
        witness(*r,int(a.size()),h,[&](int i,int d){return cost(i,d)?W(*cost(i,d)):inf;});
    }
}
int main(){
    const auto full=shapes(9);
    std::mt19937_64 gen(9765);
    for(int t=0;t<4300;++t){
        int n=gen()%10,h=gen()%8;
        Table a(n,std::vector<C>(h+1));
        for(auto& row:a)for(auto& p:row)if(t%3 || gen()%5){
            p=I(gen()%45)-21;
            if(t%7==0 && gen()%3==0)p=gen()%2?INT64_MIN:INT64_MAX;
        }
        auto at=[&](int i,int d){return a[i][d]?W(*a[i][d]):inf;};
        check(a,h,shape_optimum(full[n],at,h));
    }
    for(int t=0;t<415;++t){
        int h=3+gen()%5,n=8+gen()%39;
        if(t%5==0)n=std::min(55,(1<<h)-int(gen()%4));
        Table a(n,std::vector<C>(h+1));
        for(auto& row:a)for(auto& p:row)if(t%4 || gen()%4)p=I(gen()%1289)-662;
        check(a,h,direct_split(a,h));
    }
    for(V w:{V{},V{INT64_MAX},V{1,2},V{INT64_MIN,1,INT64_MAX},V{-4,-7,4,9,2}}){
        for(int h=0;h<=7;++h){
            auto at=[&](int i,int d){return W(w[i])*d;};
            W best=shape_optimum(full[w.size()],at,h);
            auto r=S::weighted(w,h);
            assert(bool(r)==(best!=inf));
            if(r){assert(r->cost==best);witness(*r,int(w.size()),h,at);}
        }
    }
    check(Table(3,std::vector<C>{std::nullopt,std::nullopt,1}),2,inf);
    {
        int n=8191,h=13;
        auto cost=[&](int i,int d)->C{
            if(d==h)return 10;
            if(d==h-1)return i%2?I(-999):I(i);
            return std::nullopt;
        };
        auto r=S::solve(n,h,cost);
        assert(r && r->cost==I(n-1)*10 && r->depths[0]==h-1);
        witness(*r,n,h,[&](int i,int d){return cost(i,d)?W(*cost(i,d)):inf;});
    }
    int calls=0;
    auto f=[&](int i,int d){++calls;return I(i)-d;};
    assert(S::solve(0,62,f)->cost==0 && calls==0);
    assert(S::solve(1,62,f,{true,0,0})->depths==std::vector<int>{0});
    assert(S::solve(2,62,f,{true,0,0})->depths==std::vector<int>({1,1}));
    bool caught=false;calls=0;
    try{(void)S::solve(80,62,f);}catch(const std::length_error&){caught=true;}
    assert(caught && calls==0);caught=false;
    try{(void)S::solve(17,5,f,{false,100,50});}catch(const std::length_error&){caught=true;}
    assert(caught && calls==0);caught=false;
    try{(void)S::solve(0,63,f);}catch(const std::invalid_argument&){caught=true;}
    assert(caught);
    std::cout<<"4300 enumerated-shape and 415 independent split oracles, signed and guard cases passed\n";
}
