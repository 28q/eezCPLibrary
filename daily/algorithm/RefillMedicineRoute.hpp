// https://28q.github.io/eezCPLibrary/daily/algorithm/RefillMedicineRoute.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RefillMedicineRoute.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include "detail/board_maze_cells.inc"
namespace eez::daily::board {
struct BoardMedicine {Cell cell;int energy;};
inline bool refill_medicine_route(const Bits& g,Cell start,Cell goal,const std::vector<BoardMedicine>& drugs){
    detail::MazeCells m(g);int s=m.open(start),t=m.open(goal);
    int n=static_cast<int>(m.cells.size());
    std::vector<int> energy(n,-1);
    for(auto [c,e]:drugs){
        int v=m.open(c);if(e<0)throw std::invalid_argument("negative medicine");energy[v]=std::max(energy[v],e);
    }
    std::vector<int> active(1,s),visited(n,-1),dist(n),q;
    std::vector<char> used(n);used[s]=1;
    for(std::size_t a=0;a<active.size();++a){
        int x=active[a];q.assign(1,x);visited[x]=x;dist[x]=0;
        for(std::size_t i=0;i<q.size();++i){
            int v=q[i];if(v==t)return true;
            if(!used[v]&&energy[v]>=0){used[v]=1;active.push_back(v);}
            if(dist[v]>=energy[x])continue;
            for(int u:m.to[v])if(u>=0&&visited[u]!=x){visited[u]=x;dist[u]=dist[v]+1;q.push_back(u);}
        }
    }
    return false;
}
} // namespace eez::daily::board
