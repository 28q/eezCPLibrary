#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MinesweeperRevealPlan.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/MinesweeperRevealPlan.hpp.html
#include "detail/grid_operation_base.inc"
namespace eez::daily::board {
// Known board: '1' is a mine. Starting entirely hidden, reveal all safe cells in minimum clicks.
inline std::vector<Cell> minesweeper_reveal_plan(const Bits& mines){
    auto [h,w]=detail::bits(mines);std::vector<char> zero(h*w),revealed(h*w);std::vector<Cell> clicks;
    auto around=[&](int r,int c,auto f){for(int i=std::max(0,r-1);i<=std::min(h-1,r+1);++i)for(int j=std::max(0,c-1);j<=std::min(w-1,c+1);++j)f(i,j);};
    for(int i=0;i<h;++i)for(int j=0;j<w;++j)if(mines[i][j]=='0'){bool ok=true;around(i,j,[&](int r,int c){if(mines[r][c]=='1')ok=false;});zero[i*w+j]=ok;}
    for(int i=0;i<h;++i)for(int j=0;j<w;++j)if(zero[i*w+j]&&!revealed[i*w+j]){clicks.push_back({i,j});std::vector<Cell> q{{i,j}};revealed[i*w+j]=1;
        for(std::size_t k=0;k<q.size();++k)around(q[k].r,q[k].c,[&](int r,int c){auto u=r*w+c;if(revealed[u])return;revealed[u]=1;if(zero[u])q.push_back({r,c});});}
    for(int i=0;i<h;++i)for(int j=0;j<w;++j)if(mines[i][j]=='0'&&!revealed[i*w+j])clicks.push_back({i,j});
    return clicks;
}
}
