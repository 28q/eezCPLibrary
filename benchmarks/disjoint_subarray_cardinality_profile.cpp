#include "../fast/dp/DisjointSubarrayCardinalityProfile.hpp"
#include <chrono>
#include <cstdlib>
#include <iostream>
#include <random>
#include <string_view>
using S=eez::fast::DisjointSubarrayCardinalityProfile;
using I=S::I64;using W=S::Wide;using V=std::vector<I>;
static std::vector<W> rolling(const V& a,int limit){
    int n=int(a.size());
    std::vector<W> prev(n+1),cur(n+1),out(limit+1);
    for(int k=1;k<=limit;++k){
        W end=-(W(1)<<120);cur[k-1]=end;
        for(int i=k;i<=n;++i){
            end=std::max(end,prev[i-1])+a[i-1];cur[i]=std::max(cur[i-1],end);
        }
        out[k]=cur[n];prev.swap(cur);
    }
    return out;
}
static void compare(std::string_view name,const V& a,int limit){
    std::vector<double> samples[3];
    auto run=[&](int path){
        auto begin=std::chrono::steady_clock::now();
        std::vector<W> out;
        if(path==0)out=rolling(a,limit);
        else{
            const S s(a,path==2);
            auto all=s.exact_scores();
            out.assign(all.begin(),all.begin()+limit+1);
        }
        samples[path].push_back(std::chrono::duration<double,std::milli>(
            std::chrono::steady_clock::now()-begin).count());
        return out;
    };
    for(int t=0;t<5;++t){
        std::vector<W> base;
        for(int j=0;j<3;++j){
            auto x=run((t+j)%3);
            if(j==0)base=std::move(x);else if(x!=base)std::abort();
        }
    }
    for(auto& x:samples)std::sort(x.begin(),x.end());
    std::cout<<name<<" N="<<a.size()<<" requested_through="<<limit
        <<" dp="<<samples[0][2]<<" ms profile(no plans)="<<samples[1][2]
        <<" ms profile(plans)="<<samples[2][2]<<" ms\n";
}
int main(){
    std::mt19937 rng(601969);
    auto sample=[&](int n){V a(n);for(auto& x:a)x=int(rng()%401)-200;return a;};
    compare("full",sample(12000),12000);
    compare("broad-counts",sample(25000),2000);
    compare("few-counts",sample(65000),3);
    V a(16000);for(std::size_t i=0;i<a.size();++i)a[i]=i%2?-1:1;
    compare("alternating-full",a,int(a.size()));
}
