#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BudgetRadiusPowerFloor.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/BudgetRadiusPowerFloor.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <set>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct RadiusPowerPlan{std::int64_t floor;std::vector<int> additions;};
// A unit bought at t raises every original level p[i] with |i-t|<=radius.
inline std::optional<RadiusPowerPlan> budget_radius_power_floor(
        std::span<const int> p,int radius,std::span<const int> cap,int budget){
    if(radius<0 || budget<0 || p.empty() || p.size()!=cap.size())return std::nullopt;
    if(p.size()>std::size_t(std::numeric_limits<int>::max()))throw std::length_error("sequence too long");
    for(int c:cap)if(c<0)return std::nullopt;
    const int n=int(p.size());
    auto check=[&](std::int64_t goal,std::vector<int>& used){
        std::set<int> available;used.assign(n,0);std::vector<int> expire(n);int active=0,spent=0;
        for(int t=0;t<n;++t)if(cap[t])available.insert(t);
        for(int i=0;i<n;++i){
            active-=expire[i];
            const int r=int(std::min<std::int64_t>(n-1,std::int64_t(i)+radius));
            while(std::int64_t(p[i])+active<goal){
                auto it=available.upper_bound(r);if(it==available.begin())return false;--it;
                const int t=*it;if(t<i-radius || spent==budget)return false;
                const int take=int(std::min<std::int64_t>({goal-p[i]-active,budget-spent,cap[t]-used[t]}));
                used[t]+=take;active+=take;spent+=take;
                const auto end=std::int64_t(t)+radius+1;if(end<n)expire[std::size_t(end)]+=take;
                if(used[t]==cap[t])available.erase(it);
            }
        }return true;
    };
    std::int64_t lo=*std::min_element(p.begin(),p.end()),hi=lo+budget;
    std::vector<int> used;
    while(lo<hi){const auto mid=lo+(hi-lo+1)/2;if(check(mid,used))lo=mid;else hi=mid-1;}
    check(lo,used);return RadiusPowerPlan{lo,used};
}
}  // namespace eez::daily
