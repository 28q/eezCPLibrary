#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThreeCornerBoardFlips.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ThreeCornerBoardFlips.hpp.html
#include "detail/grid_operation_base.inc"
#include <array>
namespace eez::daily::board {
using TripleFlip=std::array<Cell,3>;
// A move toggles exactly three distinct cells in one adjacent 2x2 square.
inline std::optional<std::vector<TripleFlip>> three_corner_board_flips(const Bits& p,const Bits& q){
    auto [h,w]=detail::bits(p);if(detail::bits(q)!=detail::Shape{h,w})return {};
    std::vector<TripleFlip> out;if(h<2||w<2)return p==q?std::optional(out):std::nullopt;
    Bits d=p;for(int i=0;i<h;++i)for(int j=0;j<w;++j)d[i][j]=char(p[i][j]!=q[i][j]);
    auto flip=[&](Cell x,Cell y,Cell z){out.push_back({x,y,z});for(auto c:out.back())d[c.r][c.c]^=1;};
    for(int i=0;i<h-2;++i)for(int j=0;j<w;++j)if(d[i][j])flip({i,j},{i+1,j},{i+1,j+1<w?j+1:j-1});
    int i=h-2;for(int j=0;j<w-2;++j){int a=d[i][j],b=d[i+1][j];if(a&&b)flip({i,j},{i+1,j},{i,j+1});
        else if(a||b)flip({a?i:i+1,j},{i,j+1},{i+1,j+1});}
    for(;;){std::vector<Cell> one,zero;for(int r=h-2;r<h;++r)for(int c=w-2;c<w;++c)(d[r][c]?one:zero).push_back({r,c});
        if(one.empty())break;
        if(one.size()>=3)flip(one[0],one[1],one[2]);else flip(one[0],zero[0],zero[1]);}
    return out;
}
}
