#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SingleBoxPushMaze.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SingleBoxPushMaze.hpp.html
#include "detail/grid_operation_base.inc"
#include "detail/board_maze_cells.inc"
namespace eez::daily::board {
// Minimize box pushes; free player walking is implicit between printed push directions.
inline MazePlan single_box_push_maze(const Bits& field,Cell player,Cell box,Cell goal,std::size_t max_states=200000){
    detail::MazeCells g(field);int a=g.open(player),b=g.open(box),t=g.open(goal);if(a==b)throw std::invalid_argument("player overlaps box");
    if(b==t)return {MazeVerdict::solved,{}};
    if(!max_states)return {MazeVerdict::state_limit,{}};
    struct Node{int p,b;std::size_t parent;int d;};std::vector<Node> q{{a,b,0,-1}};std::map<std::pair<int,int>,std::size_t> seen{{{a,b},0}};
    for(std::size_t k=0;k<q.size();++k){auto cur=q[k];std::vector<char> reach(g.cells.size());std::vector<int> walk{cur.p};reach[cur.p]=1;
        for(std::size_t i=0;i<walk.size();++i)for(int y:g.to[walk[i]])if(y>=0&&y!=cur.b&&!reach[y]){reach[y]=1;walk.push_back(y);}
        for(int d=0;d<4;++d){int front=g.to[cur.b][d],back=g.to[cur.b][d^2];if(front<0||back<0||!reach[back])continue;
            if(front==t){std::string s(1,"URDL"[d]);for(std::size_t u=k;q[u].d>=0;u=q[u].parent)s.push_back("URDL"[q[u].d]);std::reverse(s.begin(),s.end());return {MazeVerdict::solved,std::move(s)};}
            auto key=std::pair{cur.b,front};if(seen.contains(key))continue;if(q.size()==max_states)return {MazeVerdict::state_limit,{}};
            seen.emplace(key,q.size());q.push_back({cur.b,front,k,d});}
    }
    return {MazeVerdict::impossible,{}};
}
}
