#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/GridIslandStats.hpp
// https://28q.github.io/eezCPLibrary/daily/geometry/GridIslandStats.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

struct GridIsland {
    std::uint64_t area,perimeter;
    std::size_t top,bottom,left,right;
};
struct GridIslandStats {
    static constexpr auto none=std::numeric_limits<std::size_t>::max();
    std::vector<std::vector<std::size_t>> labels;
    std::vector<GridIsland> islands;
};

// Four-neighbor islands of true cells; perimeter includes sides bordering holes.
inline GridIslandStats grid_island_stats(const std::vector<std::vector<bool>>& occupied){
    const auto h=occupied.size(),w=occupied.empty()?0:occupied.front().size();
    constexpr std::uint64_t lim=std::numeric_limits<std::uint64_t>::max()/4;
    if(w&&h>lim/w)throw std::length_error("island grid too large");
    GridIslandStats out;
    out.labels.reserve(h);
    for(const auto& row:occupied){
        if(row.size()!=w)throw std::invalid_argument("ragged island grid");
        out.labels.emplace_back(w,GridIslandStats::none);
    }
    std::vector<std::pair<std::size_t,std::size_t>> q;
    for(std::size_t i=0;i<h;++i)for(std::size_t j=0;j<w;++j){
        if(!occupied[i][j]||out.labels[i][j]!=GridIslandStats::none)continue;
        const auto id=out.islands.size();
        GridIsland shape{0,0,i,i+1,j,j+1};
        out.labels[i][j]=id;
        q.clear();q.emplace_back(i,j);
        const auto enqueue=[&](auto r,auto c){
            if(!occupied[r][c]){++shape.perimeter;return;}
            if(out.labels[r][c]==GridIslandStats::none){
                out.labels[r][c]=id;q.emplace_back(r,c);
            }
        };
        for(std::size_t k=0;k<q.size();++k){
            auto [r,c]=q[k];
            ++shape.area;
            shape.top=std::min(shape.top,r);shape.bottom=std::max(shape.bottom,r+1);
            shape.left=std::min(shape.left,c);shape.right=std::max(shape.right,c+1);
            if(r==0)++shape.perimeter;else enqueue(r-1,c);
            if(r+1==h)++shape.perimeter;else enqueue(r+1,c);
            if(c==0)++shape.perimeter;else enqueue(r,c-1);
            if(c+1==w)++shape.perimeter;else enqueue(r,c+1);
        }
        out.islands.push_back(shape);
    }
    return out;
}

} // namespace eez::daily
