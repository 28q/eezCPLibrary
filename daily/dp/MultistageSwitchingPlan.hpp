#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/dp/MultistageSwitchingPlan.hpp
// https://28q.github.io/eezCPLibrary/daily/dp/MultistageSwitchingPlan.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

struct MultistageSwitchingPlan {
    std::int64_t cost;
    std::vector<std::size_t> states;
};

inline std::optional<MultistageSwitchingPlan> multistage_switching_plan(
    std::span<const std::int64_t> positions,
    const std::vector<std::vector<std::optional<std::int64_t>>>& fees,
    std::span<const std::uint64_t> rates) {
    using I=std::int64_t;
    using U=std::uint64_t;
    const auto k=positions.size(),t=fees.size();
    if(rates.size()!=(t?t-1:0))throw std::invalid_argument("switching rate count");
    if(!std::is_sorted(positions.begin(),positions.end()))throw std::invalid_argument("unsorted switching positions");
    for(const auto& row:fees)if(row.size()!=k)throw std::invalid_argument("ragged switching fees");
    if(!t)return MultistageSwitchingPlan{0,{}};
    if(!k)return std::nullopt;
    const auto add=[](I a,I b){
        if((b>0&&a>std::numeric_limits<I>::max()-b)||(b<0&&a<std::numeric_limits<I>::min()-b))
            throw std::overflow_error("switching total cost");
        return a+b;
    };
    // Compute signed cost plus an unsigned move cost without requiring
    // the move cost itself to fit in a signed integer.
    const auto move=[&](I base,std::size_t i,std::size_t j,U rate)->I{
        const auto diff=U(positions[j])-U(positions[i]); // j >= i
        constexpr auto hi=std::numeric_limits<I>::max();
        const U allowance=U(hi)-U(base);
        if(diff&&rate>allowance/diff)throw std::overflow_error("switching move cost");
        const U v=rate*diff;
        if(v<=U(hi))return add(base,I(v));
        // This can only fit if base is negative; remove its magnitude first.
        return I(v-(U(0)-U(base)));
    };
    using Best=std::optional<std::pair<I,std::size_t>>;
    std::vector<std::optional<I>> dp=fees.front();
    std::vector<std::vector<std::size_t>> pred(t,std::vector<std::size_t>(k));
    std::vector<Best> left(k);
    for(std::size_t s=1;s<t;++s){
        const auto rate=rates[s-1];
        Best best;
        for(std::size_t i=0;i<k;++i){
            if(best)best->first=move(best->first,i-1,i,rate);
            if(dp[i]){
                const auto now=std::pair{*dp[i],i};
                if(!best||now<*best)best=now;
            }
            left[i]=best;
        }
        best=std::nullopt;
        for(std::size_t i=k;i--;){
            if(best)best->first=move(best->first,i,i+1,rate);
            if(dp[i]){
                const auto now=std::pair{*dp[i],i};
                if(!best||now<*best)best=now;
            }
            const auto candidate=left[i]&&best?Best{std::min(*left[i],*best)}:left[i]?left[i]:best;
            dp[i]=std::nullopt;
            if(candidate&&fees[s][i]){
                dp[i]=add(candidate->first,*fees[s][i]);pred[s][i]=candidate->second;
            }
        }
    }
    Best best;
    for(std::size_t i=0;i<k;++i)if(dp[i]){
        const auto now=std::pair{*dp[i],i};
        if(!best||now<*best)best=now;
    }
    if(!best)return std::nullopt;
    MultistageSwitchingPlan res{best->first,std::vector<std::size_t>(t)};
    for(auto i=best->second,s=t;s--;){res.states[s]=i;i=pred[s][i];}
    return res;
}

} // namespace eez::daily
