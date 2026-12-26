#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BudgetedSkillPartitions.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/BudgetedSkillPartitions.hpp.html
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
inline std::uint32_t budgeted_skill_partitions(std::span<const std::int32_t> values,std::uint32_t budget,std::uint32_t mod=1000000007){
    using U=std::uint64_t;if(!mod)throw std::invalid_argument("positive modulus");if(values.size()>=std::numeric_limits<std::uint32_t>::max())throw std::length_error("group count");
    U w=U(budget)+1;auto n=values.size();if(n+1>std::numeric_limits<std::size_t>::max()/w)throw std::length_error("DP dimensions");
    std::vector<std::int32_t> a(values.begin(),values.end());std::sort(a.begin(),a.end());std::vector<std::uint32_t> dp((n+1)*w),nxt(dp.size());dp[0]=1%mod;
    auto plus=[&](auto&dest,U val){dest=std::uint32_t((dest+val)%mod);};
    for(std::size_t i=0;i<n;++i){std::fill(nxt.begin(),nxt.end(),0);U gap=i?U(std::int64_t(a[i])-a[i-1]):0;
        for(std::size_t j=0;j<=i;++j){U inc=gap*j;if(inc>budget)continue;for(U cost=0;cost+inc<=budget;++cost){
            U v=dp[j*w+cost];if(!v)continue;auto idx=j*w+cost+inc;plus(nxt[idx],(j+1)*v);plus(nxt[idx+w],v);if(j)plus(nxt[idx-w],j*v);}}dp.swap(nxt);}
    U total=0;for(U s=0;s<w;++s)total=(total+dp[s])%mod;return std::uint32_t(total);
}
} // namespace eez::daily
