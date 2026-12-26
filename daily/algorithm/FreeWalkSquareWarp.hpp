// https://28q.github.io/eezCPLibrary/daily/algorithm/FreeWalkSquareWarp.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FreeWalkSquareWarp.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include "detail/board_maze_cells.inc"
#include <deque>
namespace eez::daily::board {
inline int free_walk_square_warp(const Bits& g,Cell start,Cell goal){
    detail::MazeCells m(g);int s=m.open(start),t=m.open(goal);
    std::vector<int> dist(m.cells.size(),-1);std::vector<char> done(m.cells.size());
    std::deque<int> q(1,s);dist[s]=0;
    while(!q.empty()){
        int v=q.front();q.pop_front();if(done[v])continue;done[v]=1;if(v==t)break;
        auto relax=[&](int u,int c){if(u>=0&&(dist[u]==-1||dist[u]>dist[v]+c)){
            dist[u]=dist[v]+c;if(c)q.push_back(u);else q.push_front(u);
        }};
        for(int u:m.to[v])relax(u,0);
        auto [r,c]=m.cells[v];
        for(int i=std::max(0,r-2);i<=std::min<std::int64_t>(m.h-1,std::int64_t(r)+2);++i)
            for(int j=std::max(0,c-2);j<=std::min<std::int64_t>(m.w-1,std::int64_t(c)+2);++j)relax(m.index[i*m.w+j],1);
    }
    return dist[t];
}
} // namespace eez::daily::board
