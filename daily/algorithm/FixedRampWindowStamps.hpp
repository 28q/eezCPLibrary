#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FixedRampWindowStamps.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/FixedRampWindowStamps.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct RampWindowAnswer {std::int64_t moves;std::vector<std::int64_t> times;};
enum class RampGoal {exact,at_least};
// Every full width-k stamp adds [1,2,...,k] in that order.
inline std::optional<RampWindowAnswer> fixed_ramp_window_stamps(
        std::span<const int> p,std::span<const int> q,std::size_t k,RampGoal goal=RampGoal::exact){
    const auto n=p.size();if(q.size()!=n || !k)return std::nullopt;
    if(n>std::size_t(std::numeric_limits<int>::max()))throw std::length_error("sequence too long");
    RampWindowAnswer a{0,std::vector<std::int64_t>(n)};
    if(k>n){for(std::size_t i=0;i<n;++i)if(goal==RampGoal::exact?p[i]!=q[i]:p[i]<q[i])return std::nullopt;return a;}
    std::int64_t height=0,slope=0;
    if(goal==RampGoal::exact){
        for(std::size_t i=0;i<n;++i){
            if(i>=k){const auto done=a.times[i-k];height-=done*std::int64_t(k);slope-=done;}
            height+=slope;
            const auto need=std::int64_t(q[i])-p[i]-height;
            if(need<0 || (need && i>n-k))return std::nullopt;
            a.times[i]=need;a.moves+=need;height+=need;slope+=need;
        }
    }else{
        for(std::size_t i=n;i--;){
            const auto left=i+1>=k?i+1-k:0;const auto width=std::int64_t(i-left+1);
            const auto need=std::int64_t(q[i])-p[i]-height;
            if(need>0){
                const auto count=(need+width-1)/width;a.times[left]+=count;
                a.moves+=count;height+=width*count;slope+=count;
            }
            height-=slope;slope-=a.times[i];
        }
    }
    return a;
}
}  // namespace eez::daily
