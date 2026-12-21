#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/dp/GridIndependentSets.hpp
// https://28q.github.io/eezCPLibrary/daily/dp/GridIndependentSets.hpp.html
#include <algorithm>
#include <cstddef>
#include <stdexcept>
#include <vector>

namespace eez::daily {

// True cells may be selected. Counts all sets without an orthogonal adjacency.
template<class Count>
Count grid_independent_sets(const std::vector<std::vector<bool>>& permitted,Count one) {
    const auto h=permitted.size(),w=h?permitted.front().size():0;
    for (const auto& row:permitted) if (row.size()!=w) throw std::invalid_argument("ragged independent-set grid");
    if (!h || !w) return one;
    const auto width=std::min(h,w),height=std::max(h,w);
    if (width>20) throw std::length_error("independent-set grid is too wide");
    const auto size=std::size_t{1}<<width;
    std::vector<Count> dp(size),z(size);
    dp[0]=one;
    std::vector<std::size_t> row_masks;
    for (std::size_t s=0;s<size;++s) if (!(s&(s<<1))) row_masks.push_back(s);
    for (std::size_t i=0;i<height;++i) {
        std::size_t allowed=0;
        for (std::size_t j=0;j<width;++j)
            if (h>=w?permitted[i][j]:permitted[j][i]) allowed|=std::size_t{1}<<j;
        z=dp;
        for (std::size_t bit=1;bit<size;bit<<=1)
            for (std::size_t s=0;s<size;++s)
                if (s&bit) z[s]+=z[s^bit];
        for (auto s:row_masks) dp[s]=((s&allowed)==s)?z[(size-1)^s]:Count{};
    }
    Count ans{};
    for (auto s:row_masks) ans+=dp[s];
    return ans;
}

} // namespace eez::daily
