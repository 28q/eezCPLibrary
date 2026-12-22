#include "../fast/geometry/RectangleIntersectionComponents.hpp"
#include <algorithm>
#include <array>
#include <cassert>
#include <chrono>
#include <cstdint>
#include <iostream>
#include <random>
#include <utility>
#include <vector>

using I=std::int64_t;
using Rect=eez::daily::IntersectionRectangle;
using Mode=eez::daily::RectangleIntersectionMode;
using Backend=eez::fast::RectangleComponentsBackend;

static void bench(const char* name,std::vector<Rect> p) {
    std::mt19937 rng(90125);std::shuffle(p.begin(),p.end(),rng);
    std::array<std::vector<double>,3> time;
    std::vector<int> expected;std::size_t c=0;
    constexpr std::array mode{Backend::report_pairs,Backend::automatic,Backend::interval_tree};
    for(int trial=0;trial<5;++trial)for(int phase=0;phase<3;++phase){
        int k=(trial+phase)%3;
        auto a=std::chrono::steady_clock::now();
        auto r=eez::fast::rectangle_intersection_components(p,Mode::positive_area,mode[k]);
        auto b=std::chrono::steady_clock::now();
        time[k].push_back(std::chrono::duration<double,std::milli>(b-a).count());
        if(expected.empty()){expected=r.component_of;c=r.component_count;}
        else assert(expected==r.component_of&&c==r.component_count);
    }
    for(auto&v:time)std::sort(v.begin(),v.end());
    std::cout<<name<<" N="<<p.size()<<" comps="<<c<<" report/auto/tree "
             <<time[0][2]<<'/'<<time[1][2]<<'/'<<time[2][2]<<" ms\n";
}

int main(){
    {
        constexpr int k=3000;
        std::vector<Rect>p;
        for(int g=0;g<2;++g){
            I s=I(4*k)*g;
            for(int i=0;i<k;++i)p.push_back({s,s+2*k,2*i,2*i+1});
            for(int i=0;i<k;++i)p.push_back({s+2*i,s+2*i+1,0,2*k});
        }
        bench("disconnected dense comb (18,000,000 intersections)",std::move(p));
    }
    {
        const int n=19000;
        std::vector<Rect>p;std::mt19937 g(8701);
        for(int i=0;i<n;++i){
            I a=I(g()%35000),b=I(g()%35000),wx=1800+g()%25000,wy=1600+g()%25000;
            if(i%11==0)a+=80000;
            p.push_back({a,a+wx,b,b+wy});
        }
        bench("staggered dense/isolated cluster",std::move(p));
    }
    {
        const int n=48000;
        std::vector<Rect>p;
        for(int i=0;i<n;++i)p.push_back({3*i,3*i+1,I((17*i)%n),I((17*i)%n)+9});
        bench("x-separated rectangles (0 intersections)",std::move(p));
    }
    {
        const int n=48000;
        std::vector<Rect>p;
        for(int i=0;i<n;++i)p.push_back({i,i+2,i,i+2});
        bench("sparse diagonal chain",std::move(p));
    }
    {
        const int n=24;
        std::vector<Rect>p;
        for(int i=0;i<n;++i)p.push_back({i,i+2,i,i+2});
        bench("tiny diagonal chain",std::move(p));
    }
}
