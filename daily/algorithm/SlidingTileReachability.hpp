#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SlidingTileReachability.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SlidingTileReachability.hpp.html
#include "detail/grid_operation_base.inc"
namespace eez::daily::board {
// A rectangular board containing a permutation of 0..HW-1. Zero is the only blank.
inline bool sliding_tile_reachable(const Matrix& p,const Matrix& q){
    auto [h,w]=detail::shape(p);if(detail::shape(q)!=detail::Shape{h,w})return false;
    const int n=h*w;if(!n)return true;
    auto inverse=[&](const Matrix& x){std::vector<int> pos(n,-1);for(int i=0;i<h;++i)for(int j=0;j<w;++j){auto v=x[i][j];if(v<0||v>=n||pos[v]>=0)throw std::invalid_argument("not a tile permutation");pos[v]=i*w+j;}return pos;};
    auto a=inverse(p),b=inverse(q);
    if(h==1||w==1){int s=0;for(auto const& row:p)for(auto v:row)if(v){while(q[s/w][s%w]==0)++s;if(q[s/w][s%w]!=v)return false;++s;}return true;}
    std::vector<bool> seen(n);int cycles=0;for(int k=0;k<n;++k)if(!seen[k]){++cycles;int x=k;while(!seen[x]){seen[x]=true;x=b[p[x/w][x%w]];}}
    return ((n-cycles)&1)==(((a[0]/w)^(a[0]%w)^(b[0]/w)^(b[0]%w))&1);
}
}
