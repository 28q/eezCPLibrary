// https://28q.github.io/eezCPLibrary/daily/algorithm/RowQuotaHarvest.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RowQuotaHarvest.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::int64_t row_quota_harvest(const Matrix& value,const std::vector<int>& limit){
    auto [h,w]=detail::shape(value);
    if(h==0||w==0||static_cast<std::size_t>(h)!=limit.size())throw std::invalid_argument("invalid dimensions");
    constexpr auto inf=std::numeric_limits<std::int64_t>::min();
    std::vector<std::int64_t> above(w,inf);above[0]=0;
    for(int r=0;r<h;++r){
        if(limit[r]<0)throw std::invalid_argument("negative quota");
        int k=std::min(w,limit[r]);std::vector<std::int64_t> left(k+1,inf);
        for(int c=0;c<w;++c){
            left[0]=std::max(left[0],above[c]);
            for(int j=k;j>0;--j)if(left[j-1]!=inf)left[j]=std::max(left[j],left[j-1]+value[r][c]);
            above[c]=*std::max_element(left.begin(),left.end());
        }
    }
    return above.back();
}
} // namespace eez::daily::board
