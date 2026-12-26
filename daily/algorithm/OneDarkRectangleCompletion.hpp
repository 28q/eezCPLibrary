// https://28q.github.io/eezCPLibrary/daily/algorithm/OneDarkRectangleCompletion.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OneDarkRectangleCompletion.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct DarkRect{int top,left,bottom,right;};
inline std::optional<DarkRect> one_dark_rectangle_completion(const Bits& g){
    auto [h,w]=detail::shape(g);DarkRect z{h,w,0,0};Cell free{-1,-1};
    for(int i=0;i<h;++i)for(int j=0;j<w;++j)switch(g[i][j]){
        case '#':z.top=std::min(z.top,i);z.left=std::min(z.left,j);z.bottom=std::max(z.bottom,i+1);z.right=std::max(z.right,j+1);break;
        case '?':free={i,j};break;case '.':break;default:throw std::invalid_argument("cell");
    }
    if(z.bottom==0){if(free.r<0)return std::nullopt;return DarkRect{free.r,free.c,free.r+1,free.c+1};}
    for(int i=z.top;i<z.bottom;++i)for(int j=z.left;j<z.right;++j)if(g[i][j]=='.')return std::nullopt;
    return z;
}
} // namespace eez::daily::board
