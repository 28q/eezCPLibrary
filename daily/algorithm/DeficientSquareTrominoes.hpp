#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DeficientSquareTrominoes.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DeficientSquareTrominoes.hpp.html
#include "detail/grid_operation_base.inc"
#include <array>
namespace eez::daily::board {
// Tile a 2^k square with exactly one absent cell using L-shaped trominoes.
inline std::vector<std::array<Cell,3>> deficient_square_trominoes(int n,Cell hole){
    if(n<=0||!std::has_single_bit(static_cast<unsigned>(n)))throw std::invalid_argument("side must be power of two");
    if(std::int64_t(n)*n>std::numeric_limits<int>::max()-1)throw std::length_error("board size limit");
    if(hole.r<0||hole.c<0||hole.r>=n||hole.c>=n)throw std::invalid_argument("hole outside square");
    std::vector<std::array<Cell,3>> out;
    auto solve=[&](auto&& self,int r,int c,int len,Cell x)->void{if(len==1)return;int m=len/2,excluded=2*(x.r>=r+m)+(x.c>=c+m);std::array<Cell,4> centers;
        std::array<Cell,3> tile{};int t=0;for(int k=0;k<4;++k){centers[k]={r+m-1+k/2,c+m-1+k%2};if(k!=excluded)tile[t++]=centers[k];}out.push_back(tile);
        for(int k=0;k<4;++k)self(self,r+(k/2)*m,c+(k%2)*m,m,k==excluded?x:centers[k]);};
    solve(solve,0,0,n,hole);return out;
}
}
