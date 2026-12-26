// https://28q.github.io/eezCPLibrary/daily/algorithm/LateralCostRowSelection.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LateralCostRowSelection.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::int64_t lateral_cost_row_selection(const Matrix& points,const std::vector<std::int32_t>& costs){
    auto [h,w]=detail::shape(points);if(!h||!w||costs.size()!=static_cast<std::size_t>(h-1))throw std::invalid_argument("shape");
    std::vector<std::int64_t> dp(points[0].begin(),points[0].end());
    for(int i=1;i<h;++i){
        int c=costs[i-1];if(c<0)throw std::invalid_argument("negative cost");
        for(int j=1;j<w;++j)dp[j]=std::max(dp[j],dp[j-1]-c);
        for(int j=w-1;j>0;--j)dp[j-1]=std::max(dp[j-1],dp[j]-c);
        for(int j=0;j<w;++j)dp[j]+=points[i][j];
    }
    return *std::max_element(dp.begin(),dp.end());
}
} // namespace eez::daily::board
