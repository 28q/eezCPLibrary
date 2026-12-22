#include "fast/geometry/WeightedBoxMaximumDepth.hpp"
#include <chrono>
#include <cstdlib>
#include <iostream>
#include <random>

using S=eez::fast::WeightedBoxMaximumDepth;
int main(){
    std::mt19937_64 g(482442);
    for(auto [n,mode]:{std::pair{750,0},{1300,0},{2300,0},{2000,1},{2000,2},{2000,3},{160,0}}){
        std::vector<S::Box> b(n);
        for(auto& a:b){
            for(int d=0;d<3;++d){
                S::Coordinate span=mode==0?35000:mode==1?5000:mode==2?9:150;
                S::Coordinate first=g()%50000;
                if(mode==1 && d==2){first=0;span=1;}
                if(mode==3 && d==1){first=g()%130;span=40;}
                a.lower[d]=first;
                a.upper[d]=first+span+g()%std::max<S::Coordinate>(1,span/2);
            }
            a.weight=S::Coordinate(g()%65)-20;
        }
        std::array<std::array<double,3>,3> times{};
        for(int i=0;i<3;++i){
            std::array<S::Wide,3> values{};
            for(int j=0;j<3;++j){
                const int k=(i+j)%3;
                const auto mode_=std::array{S::Backend::ActiveSections,S::Backend::Slabs,S::Backend::Automatic}[k];
                const auto from=std::chrono::steady_clock::now();
                const auto p=S::solve(b,{mode_,0});
                times[k][i]=std::chrono::duration<double,std::milli>(
                    std::chrono::steady_clock::now()-from).count();
                S::Wide score=0;
                for(const auto& a:b){
                    bool inside=true;
                    for(int d=0;d<3;++d)inside &= a.lower[d]<=p.point[d] && p.point[d]<a.upper[d];
                    if(inside)score+=a.weight;
                }
                if(score!=p.value)std::abort();
                values[k]=p.value;
            }
            if(values[0]!=values[1]||values[0]!=values[2])std::abort();
        }
        for(auto& a:times)std::sort(a.begin(),a.end());
        std::cout<<n<<" shape "<<mode<<" sections/slabs/auto ms "
                 <<times[0][1]<<" "<<times[1][1]<<" "<<times[2][1]<<'\n'<<std::flush;
    }
}
