// https://28q.github.io/eezCPLibrary/daily/algorithm/DungeonInitialHealth.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DungeonInitialHealth.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::int64_t dungeon_initial_health(const Matrix& delta){
    auto [h,w]=detail::shape(delta);if(!h||!w)throw std::invalid_argument("empty");
    std::vector<std::int64_t> need(w,std::numeric_limits<std::int64_t>::max());need.back()=1;
    for(int r=h-1;r>=0;--r)for(int c=w-1;c>=0;--c){
        auto exit=need[c];if(c+1<w)exit=std::min(exit,need[c+1]);
        need[c]=std::max<std::int64_t>(1,exit-delta[r][c]);
    }
    return need[0];
}
} // namespace eez::daily::board
