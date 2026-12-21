#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/ParallelogramCount.hpp
// https://28q.github.io/eezCPLibrary/daily/geometry/ParallelogramCount.hpp.html
#include "IntegerGeometry.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <numeric>
#include <span>
#include <stdexcept>
#include <tuple>
#include <vector>

namespace eez::daily {

inline std::uint64_t count_nondegenerate_parallelograms(std::span<const IntPoint> points) {
    using I=std::int64_t;
    using U=std::uint64_t;
    std::vector<IntPoint> p(points.begin(),points.end());
    std::sort(p.begin(),p.end());
    p.erase(std::unique(p.begin(),p.end()),p.end());
    struct Diagonal { I sx,sy,dx,dy; };
    std::vector<Diagonal> d;
    for(std::size_t i=0;i<p.size();++i)for(std::size_t j=i+1;j<p.size();++j){
        auto a=p[i],b=p[j];
        auto x=b.x-a.x,y=b.y-a.y;
        // Sorting the endpoints already makes (x,y) lexicographically positive.
        auto g=std::gcd(x,y);
        d.push_back({a.x+b.x,a.y+b.y,x/g,y/g});
    }
    std::sort(d.begin(),d.end(),[](auto a,auto b) {
        return std::tie(a.sx,a.sy,a.dx,a.dy)<std::tie(b.sx,b.sy,b.dx,b.dy);
    });
    U ans=0;
    for(std::size_t i=0,start=0,run=0;i<d.size();++i) {
        if(i==0||d[i].sx!=d[i-1].sx||d[i].sy!=d[i-1].sy)start=run=i;
        else if(d[i].dx!=d[i-1].dx||d[i].dy!=d[i-1].dy)run=i;
        const U add=run-start;
        if(add>std::numeric_limits<U>::max()-ans)
            throw std::overflow_error("parallelogram count");
        ans+=add;
    }
    return ans;
}

} // namespace eez::daily
