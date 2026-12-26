// https://28q.github.io/eezCPLibrary/daily/algorithm/ToroidalTurningAnt.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ToroidalTurningAnt.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct TurningAntState{Bits board;Cell position;int direction;};
inline TurningAntState toroidal_turning_ant(Bits g,Cell p,int d,std::uint64_t steps){
    auto [h,w]=detail::bits(g);if(p.r<0||p.r>=h||p.c<0||p.c>=w||d<0||d>=4)throw std::invalid_argument("ant");
    for(std::uint64_t i=0;i<steps;++i){char& b=g[p.r][p.c];d=(d+(b=='0'?1:3))%4;b=b=='0'?'1':'0';p.r+=detail::dr[d];p.c+=detail::dc[d];
        if(p.r<0)p.r=h-1;else if(p.r==h)p.r=0;
        if(p.c<0)p.c=w-1;else if(p.c==w)p.c=0;}
    return {std::move(g),p,d};
}
} // namespace eez::daily::board
