#include "../fast/data-structure/OfflineTripleOrderPatterns.hpp"
#include <chrono>
#include <cstdlib>
#include <iostream>
#include <random>
#include <tuple>
using S=eez::fast::OfflineTripleOrderPatterns;
using Q=std::vector<S::Query>;using M=S::Method;using W=S::Wide;
static void stress() {
    constexpr int n=100000,qn=60000;
    std::mt19937_64 rng(6514422);
    std::vector<int> a(n);Q q(qn);
    for(auto& v:a)v=rng()%14000;
    for(auto& x:q){x.l=rng()%(n-2);x.r=x.l+3+rng()%(n-x.l-2);}
    auto begin=std::chrono::steady_clock::now();
    auto ans=S::solve(std::span<const int>(a),q);
    double ms=std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-begin).count();
    for(int i=0;i<qn;++i){
        W n=q[i].r-q[i].l,sum=0;
        for(W x:ans[i]){if(x<0)std::abort();sum+=x;}
        if(sum>n*(n-1)*(n-2)/6)std::abort();
        if(i%2713==0){
            const auto x=S::solve(std::span<const int>(a),Q{q[i]},M::direct);
            if(x[0]!=ans[i])std::abort();
        }
    }
    std::cout<<"N100000 Q60000 broad random "<<ms<<" ms, all count bounds + 23 direct checks passed\n";
    std::iota(a.begin(),a.end(),0);
    begin=std::chrono::steady_clock::now();
    ans=S::solve(std::span<const int>(a),q);
    ms=std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-begin).count();
    for(int i=0;i<qn;++i){
        W n=q[i].r-q[i].l;
        if(ans[i]!=S::Counts({n*(n-1)*(n-2)/6,0,0,0,0,0}))std::abort();
    }
    std::cout<<"N100000 Q60000 increasing "<<ms<<" ms, all exact bin checks passed\n";
}
int main(int argc,char**){
    if(argc>1){stress();return 0;}
    std::mt19937_64 rng(415729);
    for(auto [n,qn,sigma,shape]:std::vector<std::tuple<int,int,int,int>>{
        {18000,4200,4096,0},{32000,9000,32,0},
        {18000,4200,4096,1},{26000,6000,5,2},{18000,6,4096,0},{26000,6000,56,3}
    }){
        std::vector<int> a(n);for(auto& v:a)v=rng()%sigma;
        Q q(qn);
        for(auto& x:q){
            x.l=rng()%(n/2);
            if(shape==0)x.r=x.l+n/3+rng()%(n/8);
            if(shape==1)x.r=x.l+1+rng()%12;
            if(shape==2)x.r=x.l+1+rng()%256;
            if(shape==3){x.l=0;x.r=1+rng()%n;}
        }
        std::vector<double> time[3];
        const M methods[]{M::direct,M::automatic,M::mo};
        const int runs=shape==0 && qn>1000?3:5;
        for(int i=0;i<runs;++i){
            std::vector<S::Counts> answer[3];
            for(int j=0;j<3;++j){
                int route=(i+j)%3;
                if(shape==3 && route==0)continue; // not a fair shared-endpoint comparison
                auto begin=std::chrono::steady_clock::now();
                answer[route]=S::solve(std::span<const int>(a),q,methods[route]);
                time[route].push_back(std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-begin).count());
            }
            if(answer[1]!=answer[2] || (shape!=3 && answer[0]!=answer[1]))std::abort();
        }
        for(auto& x:time)std::sort(x.begin(),x.end());
        std::cout<<"N="<<n<<" Q="<<qn<<" sigma="<<sigma<<" shape="<<shape;
        if(shape!=3)std::cout<<" direct="<<time[0][runs/2]<<" ms";
        std::cout<<" auto="<<time[1][runs/2]<<" ms Mo="<<time[2][runs/2]<<" ms"<<std::endl;
    }
}
