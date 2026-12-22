#include "fast/data-structure/OfflineSubarrayExtremaRanges.hpp"
#include <chrono>
#include <cstdlib>
#include <iostream>
#include <random>
#include <tuple>

using S=eez::fast::OfflineSubarrayExtremaRanges;
int main(){
    std::mt19937_64 rng(221214);
    for(auto [n,q,shape,k,u]:std::vector<std::tuple<int,int,int,int,int>>{
        {24000,5200,0,12,950}, {24000,5200,0,1,24000}, {24000,5200,1,1,24000},
        {24000,5200,0,11,11}, {60000,3300,2,1,60000}, {24000,4,0,1,24000}}){
        std::vector<S::Value> a(n);
        for(auto& x:a)x=S::Value(rng()%200001)-100000;
        std::vector<S::Query> queries(q);
        for(auto& [l,r]:queries){
            l=rng()%(n/2);
            r=shape==2?n:shape==1?l+1+int(rng()%12):l+n/3+int(rng()%(n/8));
        }
        std::array<std::array<double,3>,2> ms{};
        for(int trial=0;trial<3;++trial){
            std::array<std::vector<S::Result>,2> result;
            for(int i=0;i<2;++i){
                const int j=(trial+i)%2;
                const auto now=std::chrono::steady_clock::now();
                result[j]=S::solve(a,queries,{k,u,j?S::Backend::Automatic:S::Backend::Direct});
                ms[j][trial]=std::chrono::duration<double,std::milli>(
                    std::chrono::steady_clock::now()-now).count();
            }
            if(result[0]!=result[1])std::abort();
        }
        for(auto& v:ms)std::sort(v.begin(),v.end());
        std::cout<<n<<" / "<<q<<" shape="<<shape<<" "<<k<<".."<<u
                 <<" direct/auto median ms "<<ms[0][1]<<" "<<ms[1][1]<<'\n';
    }
}
