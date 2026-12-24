#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GrowingComponentFloodPaint.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/GrowingComponentFloodPaint.hpp.html
#include <algorithm>
#include <array>
#include <cstddef>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct GrowingFloodAnswer{std::size_t seed;std::vector<int> colors;};
// Choose a seed once. Recolor its ENTIRE current maximal monochromatic run.
inline GrowingFloodAnswer growing_component_flood_paint(
        std::span<const int> p,int final_color,std::size_t run_limit=1500){
    if(p.empty())return {0,{}};
    std::vector<int> c;std::vector<std::size_t> first;
    for(std::size_t i=0;i<p.size();++i)if(!i || p[i]!=p[i-1]){c.push_back(p[i]);first.push_back(i);}
    const auto n=c.size();if(n>run_limit || n>20000)throw std::length_error("flood interval DP budget");
    using Cell=std::array<int,2>;std::vector<Cell>d(n*n);
    auto at=[&](std::size_t l,std::size_t r)->Cell&{return d[l*n+r];};
    for(std::size_t len=2;len<=n;++len)for(std::size_t l=0;l+len<=n;++l){
        auto r=l+len-1;const auto a=at(l+1,r),b=at(l,r-1);
        at(l,r)={std::min(a[0]+(c[l]!=c[l+1]),a[1]+(c[l]!=c[r])),
                 std::min(b[0]+(c[r]!=c[l]),b[1]+(c[r]!=c[r-1]))};
    }
    std::size_t l=0,r=n-1;const auto pair=at(l,r);
    int side=(pair[1]+(c[r]!=final_color)<pair[0]+(c[l]!=final_color));std::vector<int> reverse;
    if(c[side?r:l]!=final_color)reverse.push_back(final_color);
    while(l<r){
        const int terminal=c[side?r:l],old=at(l,r)[side];
        if(side)--r;else ++l;
        const auto smaller=at(l,r);
        side=smaller[0]+(c[l]!=terminal)==old?0:1;
        if(c[side?r:l]!=terminal)reverse.push_back(terminal);
    }
    std::reverse(reverse.begin(),reverse.end());return {first[l],reverse};
}
}  // namespace eez::daily
