#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/SquareCount2D.hpp
// https://28q.github.io/eezCPLibrary/daily/geometry/SquareCount2D.hpp.html
#include "IntegerGeometry.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {

inline std::uint64_t count_point_set_squares(std::span<const IntPoint> points){
    std::vector<IntPoint> p(points.begin(),points.end());
    std::sort(p.begin(),p.end());
    p.erase(std::unique(p.begin(),p.end()),p.end());
    std::uint64_t count=0;
    for(std::size_t i=0;i<p.size();++i)for(std::size_t j=i+1;j<p.size();++j){
        const auto a=p[i],b=p[j];
        for(auto sign:{-1,1}){
            const auto x=sign*(a.y-b.y),y=sign*(b.x-a.x);
            const IntPoint c{b.x+x,b.y+y},d{a.x+x,a.y+y};
            // Count only from the smallest vertex along its smaller adjacent vertex.
            if(!(a<c&&b<d))continue;
            if(!std::binary_search(p.begin(),p.end(),c)||!std::binary_search(p.begin(),p.end(),d))continue;
            if(count==std::numeric_limits<std::uint64_t>::max())throw std::overflow_error("grid square count");
            ++count;
        }
    }
    return count;
}

} // namespace eez::daily
