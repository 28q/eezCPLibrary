// https://28q.github.io/eezCPLibrary/daily/algorithm/SparseWallCommandWalk.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SparseWallCommandWalk.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <iterator>
namespace eez::daily::board {
struct WallWalkCommand{char direction;int steps;};
inline std::vector<Cell> sparse_wall_command_walk(int h,int w,const std::vector<Cell>& walls,Cell start,const std::vector<WallWalkCommand>& commands){
    auto valid=[&](Cell p){return p.r>=0&&p.r<h&&p.c>=0&&p.c<w;};
    if(!valid(start))throw std::invalid_argument("start");
    std::map<int,std::vector<int>> rows,cols;
    for(auto p:walls){if(!valid(p)||p==start)throw std::invalid_argument("wall");rows[p.r].push_back(p.c);cols[p.c].push_back(p.r);}
    for(auto& [_,v]:rows)std::sort(v.begin(),v.end());
    for(auto& [_,v]:cols)std::sort(v.begin(),v.end());
    Cell p=start;std::vector<Cell> out;
    for(auto [d,s]:commands){
        if(s<0||(d!='U'&&d!='D'&&d!='L'&&d!='R'))throw std::invalid_argument("command");
        bool horiz=d=='L'||d=='R',next=d=='R'||d=='D';
        int& x=horiz?p.c:p.r;int lim=horiz?w:h;const auto& mp=horiz?rows:cols;auto line=mp.find(horiz?p.r:p.c);
        int wall=next?lim:-1;
        if(line!=mp.end()){
            auto& v=line->second;auto it=std::lower_bound(v.begin(),v.end(),x);
            if(next&&it!=v.end())wall=*it;
            if(!next&&it!=v.begin())wall=*std::prev(it);
        }
        if(next)x+=std::min(s,wall-x-1);else x-=std::min(s,x-(wall+1));
        out.push_back(p);
    }
    return out;
}
} // namespace eez::daily::board
