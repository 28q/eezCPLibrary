// https://28q.github.io/eezCPLibrary/daily/algorithm/TorusRayMaximumWord.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TorusRayMaximumWord.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct TorusRayWord{std::string digits;Cell start,step;};
inline TorusRayWord torus_ray_maximum_word(const Bits& g){
    auto [n,w]=detail::shape(g);if(!n||n!=w)throw std::invalid_argument("not square");
    for(const auto& row:g)for(char c:row)if(c<'0'||c>'9')throw std::invalid_argument("digit");
    TorusRayWord best{};std::string cur(n,'0');
    auto wrap=[n](int x){return x<0?n-1:x==n?0:x;};
    for(int i=0;i<n;++i)for(int j=0;j<n;++j)for(int dr=-1;dr<=1;++dr)for(int dc=-1;dc<=1;++dc)if(dr||dc){
        int r=i,c=j;for(int k=0;k<n;++k){cur[k]=g[r][c];r=wrap(r+dr);c=wrap(c+dc);}
        if(cur>best.digits)best={cur,{i,j},{dr,dc}};
    }
    return best;
}
} // namespace eez::daily::board
