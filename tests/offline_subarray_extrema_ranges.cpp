#include "fast/data-structure/OfflineSubarrayExtremaRanges.hpp"
#include <array>
#include <cstdlib>
#include <iostream>
#include <random>

using S=eez::fast::OfflineSubarrayExtremaRanges;
using W=S::Value;
using I=S::Wide;
static std::vector<S::Result> brute(std::span<const W> a,
                                   std::span<const S::Query> qs,int k,int u){
    std::vector<S::Result> result;
    for(auto [l,r]:qs){
        S::Result one;
        for(int i=l;i<r;++i){
            W x=a[i],y=a[i];
            for(int j=i;j<r && j-i<u;++j){
                x=std::min(x,a[j]); y=std::max(y,a[j]);
                if(j-i+1>=k){one.sum_minimum+=x;one.sum_maximum+=y;}
            }
        }
        result.push_back(one);
    }
    return result;
}

static void check(std::span<const W> a,std::span<const S::Query> qs,int k,int u){
    const auto expected=brute(a,qs,k,u);
    for(auto backend:{S::Backend::Automatic,S::Backend::Direct,S::Backend::Sweep}){
        const auto got=S::solve(a,qs,{k,u,backend});
        if(got!=expected)std::abort();
        for(std::size_t i=0;i<got.size();++i)
            if(got[i].sum_spread()!=expected[i].sum_maximum-expected[i].sum_minimum)
                std::abort();
    }
}

int main(){
    constexpr W mn=std::numeric_limits<W>::min(),mx=std::numeric_limits<W>::max();
    constexpr int imax=std::numeric_limits<int>::max();
    int count=0;
    for(int n=0,p=1;n<=6;++n,p*=3){
        for(int mask=0;mask<p;++mask){
            std::vector<W> a(n);
            int code=mask;
            for(W& x:a){x=std::array<W,3>{mn,0,mx}[code%3];code/=3;}
            std::vector<S::Query> q;
            for(int l=0;l<=n;++l)for(int r=l;r<=n;++r)q.push_back({l,r});
            for(auto [k,u]:{std::pair{1,imax},{2,2},{2,5},{4,6},{imax,imax}}){
                check(a,q,k,u);count+=static_cast<int>(q.size());
            }
        }
    }
    std::mt19937_64 rng(221214);
    for(int j=0;j<1900;++j){
        int n=5+rng()%38,k=1+rng()%11,u=k+rng()%29;
        std::vector<W> a(n);
        for(W& x:a)x=j%7==0?(rng()%2?mn:mx):W(rng()%101)-50;
        std::vector<S::Query> q(1+rng()%38);
        const int shape=j%4;
        for(auto& [l,r]:q){
            l=shape==1?2:rng()%(n+1);
            r=shape==2?n-1:l+rng()%(n+1-l);
            l=std::min(l,r);
        }
        check(a,q,k,u);check(a,q,1,imax);check(a,q,k,k);
        count+=3*static_cast<int>(q.size());
    }
    // Dispatcher now takes fixed-length, shared-left, shared-right,
    // unrestricted clock, and bounded general paths, in five big-width batches.
    for(int mode=0;mode<5;++mode){
        std::vector<W> a(900);
        for(W& x:a)x=rng()%5==0?mn:rng()%7==0?mx:W(rng()%101)-50;
        std::vector<S::Query> q(150);
        for(auto& [l,r]:q){
            l=mode==1?23:19+int(rng()%130);
            r=mode==2?838:670+int(rng()%145);
        }
        const int k=mode==0?11:mode==4?8:1,u=mode==0?11:mode==4?73:imax;
        check(a,q,k,u);count+=static_cast<int>(q.size());
    }
    const std::vector<W> constant(70000,mn);
    const std::array<S::Query,1> q{{{0,70000}}};
    const auto got=S::solve(constant,q)[0];
    if(got.sum_minimum!=I(mn)*70000*70001/2 || got.sum_maximum!=got.sum_minimum ||
       got.sum_spread()!=0)std::abort();
    const std::vector<W> a{2,-1,3};
    for(const auto& invalid:std::array<S::Query,3>{S::Query{-1,0},S::Query{2,1},S::Query{0,4}}){
        const std::array<S::Query,1> bad{invalid};
        try{(void)S::solve(a,bad,{99,100});std::abort();}
        catch(const std::out_of_range&){}
    }
    try{(void)S::solve(a,q,{0,0});std::abort();}catch(const std::invalid_argument&){}
    try{(void)S::solve(a,q,{3,2});std::abort();}catch(const std::invalid_argument&){}
    try{(void)S::solve({}, {}, {1,2,static_cast<S::Backend>(-1)});std::abort();}
    catch(const std::invalid_argument&){}
    std::cout<<count<<" direct min/max/spread oracle windows across all routes\n";
}
