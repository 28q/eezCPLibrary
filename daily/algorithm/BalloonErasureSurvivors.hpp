#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BalloonErasureSurvivors.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/BalloonErasureSurvivors.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct BalloonErasureAnswer {std::int64_t reward;std::vector<std::size_t> erase;};
// Erasing i earns current_left * current_value * current_right; outside neighbors
// have value one. Keep exactly the requested subsequence (identities need not be unique).
inline std::optional<BalloonErasureAnswer> balloon_erasure_survivors(
        std::span<const int> p,std::span<const int> q,std::size_t limit=250){
    const auto n=p.size(),m=q.size();if(m>n)return std::nullopt;
    if(n>limit || n>500)throw std::length_error("balloon DP budget");
    std::vector<int> a{1};for(int v:p){if(v<0 || v>10000)throw std::out_of_range("balloon value range");a.push_back(v);}a.push_back(1);
    const auto w=n+2;std::vector<std::int64_t> value(w*w);std::vector<std::size_t> split(w*w);
    for(std::size_t len=2;len<w;++len)for(std::size_t l=0;l+len<w;++l){
        const auto r=l+len;std::int64_t best=-1;
        for(auto k=l+1;k<r;++k){
            auto v=value[l*w+k]+value[k*w+r]+std::int64_t(a[l])*a[k]*a[r];
            if(v>best){best=v;split[l*w+r]=k;}
        }
        value[l*w+r]=best;
    }
    std::vector<std::int64_t> dp((m+1)*w,-1);std::vector<std::size_t> back((m+1)*w);dp[0]=0;
    for(std::size_t j=0;j<m;++j)for(std::size_t l=0;l<=n;++l)if(dp[j*w+l]>=0){
        for(auto r=l+1;r<=n;++r)if(a[r]==q[j]){
            auto v=dp[j*w+l]+value[l*w+r];if(v>dp[(j+1)*w+r]){dp[(j+1)*w+r]=v;back[(j+1)*w+r]=l;}
        }
    }
    std::int64_t best=-1;std::size_t last=0;
    for(std::size_t i=0;i<=n;++i)if(dp[m*w+i]>=0 && dp[m*w+i]+value[i*w+n+1]>best){best=dp[m*w+i]+value[i*w+n+1];last=i;}
    if(best<0)return std::nullopt;
    std::vector<std::size_t> keep{n+1,last};for(auto j=m;j>0;--j){last=back[j*w+last];keep.push_back(last);}
    std::reverse(keep.begin(),keep.end());BalloonErasureAnswer result{best,{}};
    auto build=[&](auto&& self,std::size_t l,std::size_t r)->void{
        if(r-l<2)return;
        auto k=split[l*w+r];self(self,l,k);self(self,k,r);result.erase.push_back(k-1);
    };
    for(std::size_t i=1;i<keep.size();++i)build(build,keep[i-1],keep[i]);
    return result;
}
}  // namespace eez::daily
