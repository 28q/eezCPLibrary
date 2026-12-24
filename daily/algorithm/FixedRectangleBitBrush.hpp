#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FixedRectangleBitBrush.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/FixedRectangleBitBrush.hpp.html
#include "detail/grid_operation_base.inc"
namespace eez::daily::board {
// Toggle every cell in a fixed a-by-b rectangle, without wrapping.
inline std::optional<std::vector<Cell>> fixed_rectangle_bit_brush(const Bits& p,const Bits& q,int a,int b){
    detail::positive(a,b); auto [h,w]=detail::bits(p); if(detail::bits(q)!=detail::Shape{h,w}) return {};
    std::vector<Cell> out; std::vector<std::vector<char>> d(h,std::vector<char>(w)); std::vector<char> col(w);
    for(int i=0;i<h;++i){
        char cur=0;
        for(int j=0;j<w;++j){
            col[j]^=d[i][j]; cur^=col[j];
            if((p[i][j]!=q[i][j])==bool(cur)) continue;
            if(a>h-i||b>w-j) return {};
            out.push_back({i,j});cur^=1;col[j]^=1;
            if(j<w-b) d[i][j+b]^=1;
            if(i<h-a){d[i+a][j]^=1;if(j<w-b)d[i+a][j+b]^=1;}
        }
    }
    return out;
}
}
