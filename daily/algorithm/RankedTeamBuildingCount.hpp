#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RankedTeamBuildingCount.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/RankedTeamBuildingCount.hpp.html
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
inline std::uint32_t ranked_team_building_count(std::span<const std::int32_t> own,std::span<const std::int32_t> rival,std::size_t k,std::uint32_t mod=1000000009){
    using U=std::uint64_t;if(!mod)throw std::invalid_argument("positive modulus");if(!k)return 1%mod;
    auto n=own.size(),m=rival.size();if(k>std::min(n,m))return 0;if(n==std::numeric_limits<std::size_t>::max()||m==std::numeric_limits<std::size_t>::max()||n+1>std::numeric_limits<std::size_t>::max()/(m+1))throw std::length_error("selection table");
    std::vector<std::int32_t>a(own.begin(),own.end()),b(rival.begin(),rival.end());std::sort(a.begin(),a.end());std::sort(b.begin(),b.end());
    auto w=m+1;std::vector<std::uint32_t> previous((n+1)*w,1%mod),next(previous.size());
    for(std::size_t t=1;t<=k;++t){std::fill(next.begin(),next.end(),0);for(std::size_t i=t;i<=n;++i)for(std::size_t j=t;j<=m;++j){auto id=i*w+j;
            U v=U(next[id-w])+next[id-1]+mod-next[id-w-1];if(a[i-1]>b[j-1])v+=previous[id-w-1];next[id]=std::uint32_t(v%mod);}
        previous.swap(next);}
    return previous.back();
}
} // namespace eez::daily
