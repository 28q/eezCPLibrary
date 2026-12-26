// https://28q.github.io/eezCPLibrary/daily/algorithm/MonotoneSignedBoardGame.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MonotoneSignedBoardGame.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::int64_t monotone_signed_board_game(const Matrix& score){
    auto [h,w]=detail::shape(score);if(!h||!w)throw std::invalid_argument("empty");
    std::vector<std::int64_t> dp(w);
    for(int r=h-1;r>=0;--r)for(int c=w-1;c>=0;--c){
        if(r==h-1&&c==w-1)continue;
        std::int64_t best=std::numeric_limits<std::int64_t>::min();
        if(c+1<w)best=std::max(best,std::int64_t(score[r][c+1])-dp[c+1]);
        if(r+1<h)best=std::max(best,std::int64_t(score[r+1][c])-dp[c]);
        dp[c]=best;
    }
    return dp[0];
}
} // namespace eez::daily::board
