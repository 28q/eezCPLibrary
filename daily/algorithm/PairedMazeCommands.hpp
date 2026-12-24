#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PairedMazeCommands.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/PairedMazeCommands.hpp.html
#include "detail/grid_operation_base.inc"
#include "detail/board_maze_cells.inc"
namespace eez::daily::board {
// Both walkers receive the SAME compass command; each blocked walker stays individually.
inline MazePlan paired_maze_commands(const Bits& field,Cell first,Cell second,std::size_t max_states=500000){
    detail::MazeCells g(field);int a=g.open(first),b=g.open(second);if(a==b)return {MazeVerdict::solved,{}};
    if(!max_states)return {MazeVerdict::state_limit,{}};
    if(a>b)std::swap(a,b);
    struct Node{int a,b;std::size_t parent;int d;};std::vector<Node> q{{a,b,0,-1}};std::map<std::pair<int,int>,std::size_t> seen{{{a,b},0}};
    for(std::size_t i=0;i<q.size();++i){auto n=q[i];for(int d=0;d<4;++d){
        int x=g.to[n.a][d],y=g.to[n.b][d];if(x<0)x=n.a;if(y<0)y=n.b;
        if(x==y){std::string s(1,"URDL"[d]);for(auto k=i;q[k].d>=0;k=q[k].parent)s.push_back("URDL"[q[k].d]);std::reverse(s.begin(),s.end());return {MazeVerdict::solved,std::move(s)};}
        if(x>y)std::swap(x,y);
        auto key=std::pair{x,y};if(seen.contains(key))continue;if(q.size()==max_states)return {MazeVerdict::state_limit,{}};
        seen.emplace(key,q.size());q.push_back({x,y,i,d});
    }}
    return {MazeVerdict::impossible,{}};
}
}
