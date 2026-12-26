// https://28q.github.io/eezCPLibrary/daily/algorithm/ResidueMonotonePathCount.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ResidueMonotonePathCount.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline int residue_monotone_path_count(const Matrix& a,int k,int target,int mod){
    auto [h,w]=detail::shape(a);if(!h||!w||k<=0||mod<=0)throw std::invalid_argument("invalid shape/modulus");
    auto norm=[k](int x){int y=x%k;return y<0?y+k:y;};
    std::vector<std::vector<int>> dp(w,std::vector<int>(k));std::vector<int> next(k);
    for(int r=0;r<h;++r)for(int c=0;c<w;++c){
        int shift=norm(a[r][c]);if(r==0&&c==0){dp[0][shift]=1%mod;continue;}
        for(int j=0;j<k;++j){
            auto ways=std::int64_t(dp[c][j])+(c?dp[c-1][j]:0);
            int at=j>=k-shift?j-(k-shift):j+shift;
            next[at]=static_cast<int>(ways>=mod?ways-mod:ways);
        }
        dp[c].swap(next);
    }
    return dp.back()[norm(target)];
}
} // namespace eez::daily::board
