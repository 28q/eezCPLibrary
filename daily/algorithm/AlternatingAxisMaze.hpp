// https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingAxisMaze.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AlternatingAxisMaze.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include "detail/board_maze_cells.inc"
namespace eez::daily::board {
inline std::optional<std::vector<Cell>> alternating_axis_maze(const Bits& g,Cell start,Cell goal){
    detail::MazeCells m(g);int s=m.open(start),t=m.open(goal);
    if(m.cells.size()>static_cast<std::size_t>(std::numeric_limits<int>::max()/2))throw std::length_error("too many states");
    int n=static_cast<int>(m.cells.size());std::vector<int> prev(2*n,-2),q{s*2,s*2+1};
    prev[s*2]=prev[s*2+1]=-1;
    for(std::size_t i=0;i<q.size();++i){
        int state=q[i],v=state/2;
        if(v==t){std::vector<Cell> path;for(int p=state;p>=0;p=prev[p])path.push_back(m.cells[p/2]);
            std::reverse(path.begin(),path.end());return path;}
        for(int d=(state&1);d<4;d+=2){int u=m.to[v][d];if(u<0)continue;int next=2*u+1-(state&1);
            if(prev[next]==-2){prev[next]=state;q.push_back(next);}}
    }
    return std::nullopt;
}
} // namespace eez::daily::board
