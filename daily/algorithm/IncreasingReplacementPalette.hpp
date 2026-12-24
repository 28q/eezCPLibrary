#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IncreasingReplacementPalette.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/IncreasingReplacementPalette.hpp.html
#include <algorithm>
#include <cstddef>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct IncreasingPalettePlan{int moves;std::vector<int> result;};
// Replace individual elements with values from a common reusable bank.
inline std::optional<IncreasingPalettePlan> increasing_replacement_palette(
        std::span<const int> p,std::span<const int> bank,std::size_t budget=8'000'000){
    if(p.empty())return IncreasingPalettePlan{0,{}};
    if(p.size()>=std::size_t(std::numeric_limits<int>::max()))throw std::length_error("sequence too long");
    std::vector<int> vals(p.begin(),p.end());vals.insert(vals.end(),bank.begin(),bank.end());
    std::sort(vals.begin(),vals.end());vals.erase(std::unique(vals.begin(),vals.end()),vals.end());
    if(vals.size()<p.size())return std::nullopt;
    if(vals.size()>=std::size_t(std::numeric_limits<int>::max()) || vals.size()>budget/p.size())
        throw std::length_error("palette DP budget");
    const int w=int(vals.size()),inf=int(p.size())+1;
    std::vector<char> has(w);for(int x:bank)has[std::lower_bound(vals.begin(),vals.end(),x)-vals.begin()]=1;
    std::vector<int> dp(w,inf),next(w),back(p.size()*vals.size());
    for(std::size_t i=0;i<p.size();++i){
        int best=i?inf:0,who=-1;
        for(int j=0;j<w;++j){
            next[j]=inf;
            if(best<inf && (vals[j]==p[i] || has[j])){
                back[i*w+j]=who;next[j]=best+int(vals[j]!=p[i]);
            }
            if(dp[j]<best){best=dp[j];who=j;}
        }dp.swap(next);
    }
    const auto it=std::min_element(dp.begin(),dp.end());if(*it==inf)return std::nullopt;
    IncreasingPalettePlan out{*it,std::vector<int>(p.size())};int v=int(it-dp.begin());
    for(auto i=p.size();i>0;){--i;out.result[i]=vals[v];v=back[i*w+v];}
    return out;
}
}  // namespace eez::daily
