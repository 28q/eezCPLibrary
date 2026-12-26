#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExercisePlateStackMoves.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ExercisePlateStackMoves.hpp.html
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <numeric>
#include <optional>
#include <set>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
inline std::uint64_t exercise_plate_stack_moves(std::span<const std::vector<std::uint32_t>> counts){
    using U=std::uint64_t;auto n=counts.size();if(!n)return 0;auto w=counts[0].size();U all=0;for(auto const& row:counts){if(row.size()!=w)throw std::invalid_argument("equal row widths");for(auto x:row){if(x>std::numeric_limits<U>::max()/2-all)throw std::overflow_error("total repetitions");all+=x;}}
    std::vector<std::vector<U>> common(n,std::vector<U>(n)),dp=common;for(std::size_t i=0;i<n;++i){auto mn=counts[i];for(std::size_t j=i;j<n;++j){U sum=0;for(std::size_t k=0;k<w;++k){mn[k]=std::min(mn[k],counts[j][k]);sum+=mn[k];}common[i][j]=sum;}}
    for(std::size_t len=1;len<=n;++len)for(std::size_t l=0;l<=n-len;++l){auto r=l+len-1;if(l==r){dp[l][r]=2*common[l][r];continue;}U best=std::numeric_limits<U>::max();
        for(auto k=l;k<r;++k)best=std::min(best,dp[l][k]+dp[k+1][r]-2*common[l][r]);
        dp[l][r]=best;}
    return dp[0][n-1];
}
} // namespace eez::daily
