#include "../fast/geometry/OrthogonalSegmentNearest.hpp"
#include <algorithm>
#include <array>
#include <cassert>
#include <chrono>
#include <cstdint>
#include <iostream>
#include <optional>
#include <random>
#include <tuple>
#include <vector>

using S=eez::fast::OrthogonalSegmentNearest;
using I=std::int64_t;

int main(){
    std::mt19937_64 rng(913561);
    for(auto[n,q,shape]:{std::tuple{8500,9000,0},std::tuple{16000,8000,1},
                         std::tuple{18000,8000,2},std::tuple{20000,12,3},
                         std::tuple{9000,6200,4}}){
        std::vector<S::Segment>s;
        std::vector<S::Point>p;
        for(int i=0;i<n;i++){
            I a=I(rng()%40000),b=I(rng()%40000),len=shape==1?20:shape==2?19000:23000;
            I w=shape==2?I(rng()%82000)-41000:0;
            if(shape==4){
                I center=I(rng()%2000000000)-1000000000;
                s.push_back({{center-2000000000,I(2*i)},{center+2000000000,I(2*i)},0});
                continue;
            }
            if(shape==0){if(i%2)a=-a;if(i%3)b=-b;}
            if(i%2)s.push_back({{a,b},{a+len,b},w});else s.push_back({{a,b},{a,b+len},w});
        }
        for(int i=0;i<q;i++)p.push_back({shape==4?0:I(rng()%41000)-500,
                                        shape==4?I(2*(rng()%n)+1):I(rng()%41000)-500});
        constexpr std::array modes{S::Backend::direct,S::Backend::box_tree,
                                   S::Backend::sweep,S::Backend::automatic};
        std::array<std::vector<double>,4>times;
        std::vector<std::optional<S::Answer>>expected;
        std::size_t tr=0,sw=0;
        for(int i=0;i<5;i++)for(int j=0;j<4;j++){
            int k=(i+j)%4;
            auto start=std::chrono::steady_clock::now();
            auto answer=S::solve(s,p,S::Metric::chebyshev,{modes[k]});
            auto end=std::chrono::steady_clock::now();
            times[k].push_back(std::chrono::duration<double,std::milli>(end-start).count());
            if(expected.empty())expected=answer.at;else assert(expected==answer.at);
            if(modes[k]==S::Backend::automatic){tr=answer.tree_queries;sw=answer.sweep_queries;}
        }
        for(auto& t:times)std::sort(t.begin(),t.end());
        std::cout<<"n="<<n<<" q="<<q<<" shape="<<shape<<" direct/BVH/sweep/auto "
                 <<times[0][2]<<'/'<<times[1][2]<<'/'<<times[2][2]<<'/'<<times[3][2]
                 <<"ms; auto tree="<<tr<<" sweep="<<sw<<'\n'<<std::flush;
    }
}
