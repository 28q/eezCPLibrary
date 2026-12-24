#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SingleFloodRecolor.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SingleFloodRecolor.hpp.html
#include "detail/grid_operation_base.inc"
namespace eez::daily::board {
struct FloodStroke{Cell seed;std::int32_t color;};
// Whole maximal 4-connected equal-color component; zero as ordinary color.
inline std::optional<std::vector<FloodStroke>> single_flood_recolor(const Matrix& p,const Matrix& q){
    auto [h,w]=detail::shape(p);if(detail::shape(q)!=detail::Shape{h,w})return {};
    Cell start{-1,-1};int diff=0;for(int i=0;i<h;++i)for(int j=0;j<w;++j)if(p[i][j]!=q[i][j]){if(!diff)start={i,j};++diff;}
    if(!diff)return std::vector<FloodStroke>{};
    const auto old=p[start.r][start.c],color=q[start.r][start.c];std::vector<bool> seen(h*w);
    std::vector<Cell> todo{start};seen[start.r*w+start.c]=true;
    for(std::size_t i=0;i<todo.size();++i){auto [r,c]=todo[i];if(q[r][c]!=color)return {};
        for(int k=0;k<4;++k){int y=r+detail::dr[k],x=c+detail::dc[k];if(y<0||y>=h||x<0||x>=w||seen[y*w+x]||p[y][x]!=old)continue;seen[y*w+x]=true;todo.push_back({y,x});}}
    if(todo.size()!=static_cast<std::size_t>(diff))return {};
    return std::vector<FloodStroke>{{start,color}};
}
}
