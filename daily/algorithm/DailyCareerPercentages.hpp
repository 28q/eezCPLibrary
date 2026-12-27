#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DailyCareerPercentages.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DailyCareerPercentages.hpp.html
#include <algorithm>
#include <cstdint>
#include <numeric>
#include <optional>
#include <stdexcept>

namespace eez::daily {
struct DailyCareerRecord{unsigned today_wins,today_losses,past_wins,past_losses;};
inline std::optional<DailyCareerRecord> daily_career_percentages(std::uint64_t limit,unsigned day,unsigned all){
    if(day>100||all>100)throw std::invalid_argument("percentage 0..100");
    unsigned gd=std::gcd(day,100u),ga=std::gcd(all,100u),n=100/gd,w=day/gd,l=n-w,p=all/ga,q=(100-all)/ga;
    if(n>limit||(!p&&w)||(!q&&l))return std::nullopt;
    unsigned k=std::max(p?(w+p-1)/p:0u,q?(l+q-1)/q:0u);return DailyCareerRecord{w,l,k*p-w,k*q-l};
}
} // namespace eez::daily
