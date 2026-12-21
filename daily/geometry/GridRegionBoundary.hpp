#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/GridRegionBoundary.hpp
// https://28q.github.io/eezCPLibrary/daily/geometry/GridRegionBoundary.hpp.html
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

using GridCorner=std::pair<std::size_t,std::size_t>; // (row,column), row grows with y

// Contours oriented with occupied cells on the left. At diagonal contacts use 4-connectivity.
inline std::vector<std::vector<GridCorner>>
grid_region_boundary(const std::vector<std::vector<bool>>& occupied){
    const auto h=occupied.size(), w=occupied.empty()?0:occupied.front().size();
    constexpr auto limit=std::numeric_limits<std::size_t>::max();
    if(w==limit||h==limit||h+1>limit/(w+1))throw std::length_error("grid boundary dimensions");
    for(const auto& a:occupied)if(a.size()!=w)throw std::invalid_argument("ragged boundary grid");
    if(h==0||w==0)return {};
    const auto stride=w+1,n=(h+1)*stride;
    std::vector<std::uint8_t> out(n),visited(n);
    const auto index=[&](std::size_t r,std::size_t c){return r*stride+c;};
    for(std::size_t r=0;r<h;++r)for(std::size_t c=0;c<w;++c)if(occupied[r][c]){
        if(r==0||!occupied[r-1][c])out[index(r,c)]|=1;
        if(c+1==w||!occupied[r][c+1])out[index(r,c+1)]|=2;
        if(r+1==h||!occupied[r+1][c])out[index(r+1,c+1)]|=4;
        if(c==0||!occupied[r][c-1])out[index(r+1,c)]|=8;
    }
    const auto advance=[&](std::size_t v,int d){
        if(d==0)return v+1;
        if(d==1)return v+stride;
        if(d==2)return v-1;
        return v-stride;
    };
    std::vector<std::vector<GridCorner>> answer;
    for(std::size_t i=0;i<n;++i)for(int start=0;start<4;++start){
        const auto mask=(1u<<start);
        if(!(out[i]&mask)||(visited[i]&mask))continue;
        auto v=i;int d=start;
        auto& ring=answer.emplace_back();
        do{
            ring.emplace_back(v/stride,v%stride);
            visited[v]|=1u<<d;
            v=advance(v,d);
            for(int turn:{1,0,3}){
                auto k=(d+turn)%4;
                if(out[v]&(1u<<k)){d=k;break;}
            }
        }while(v!=i||d!=start);
    }
    return answer;
}

} // namespace eez::daily
