// https://28q.github.io/eezCPLibrary/daily/algorithm/RightDownJumpVisits.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RightDownJumpVisits.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <functional>
namespace eez::daily::board {
inline int right_down_jump_visits(const Matrix& g){
    auto [h,w]=detail::shape(g);if(!h||!w)throw std::invalid_argument("empty");
    using Hit=std::pair<int,int>;
    using Queue=std::priority_queue<Hit,std::vector<Hit>,std::greater<Hit>>;
    std::vector<Queue> cols(w);int result=-1;
    for(int r=0;r<h;++r){
        Queue row;
        for(int c=0;c<w;++c){
            int step=g[r][c];if(step<0)throw std::invalid_argument("negative jump");
            while(!row.empty()&&row.top().second<c)row.pop();
            while(!cols[c].empty()&&cols[c].top().second<r)cols[c].pop();
            int d=(!r&&!c)?1:-1;
            if(!row.empty())d=row.top().first+1;
            if(!cols[c].empty())d=d<0?cols[c].top().first+1:std::min(d,cols[c].top().first+1);
            if(d>=0&&step){
                row.emplace(d,c+std::min(step,w-1-c));cols[c].emplace(d,r+std::min(step,h-1-r));
            }
            result=d;
        }
    }
    return result;
}
} // namespace eez::daily::board
