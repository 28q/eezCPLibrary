#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/Tile2048Swipe.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/Tile2048Swipe.hpp.html
#include "detail/grid_operation_base.inc"
namespace eez::daily::board {
using Tile2048Board=std::vector<std::vector<std::uint64_t>>;
struct Swipe2048Result{Tile2048Board board;bool changed;std::optional<std::uint64_t> score;};
// Exactly one ordinary move, without a random spawn. Rows/columns read from the destination edge.
inline Swipe2048Result tile_2048_swipe(const Tile2048Board& p,char direction){
    auto [h,w]=detail::shape(p);if(direction!='L'&&direction!='R'&&direction!='U'&&direction!='D')throw std::invalid_argument("invalid direction");
    const bool hor=direction=='L'||direction=='R',rev=direction=='R'||direction=='D';auto q=p;
    std::optional<std::uint64_t> score=0;auto val=[&](int k,int j)->std::uint64_t&{if(rev)j=(hor?w:h)-1-j;return hor?q[k][j]:q[j][k];};
    for(int k=0;k<(hor?h:w);++k){int n=hor?w:h;std::vector<std::uint64_t> v;for(int i=0;i<n;++i){auto x=val(k,i);if(x&&!std::has_single_bit(x))throw std::invalid_argument("tile is not a power of two");if(x)v.push_back(x);val(k,i)=0;}
        int j=0;for(std::size_t i=0;i<v.size();++i){auto x=v[i];if(i+1<v.size()&&v[i+1]==x){if(x>UINT64_MAX/2)throw std::overflow_error("merged tile exceeds uint64_t");x*=2;++i;if(score){if(*score>UINT64_MAX-x)score.reset();else *score+=x;}}val(k,j++)=x;}}
    bool changed=q!=p;return {std::move(q),changed,score};
}
}
