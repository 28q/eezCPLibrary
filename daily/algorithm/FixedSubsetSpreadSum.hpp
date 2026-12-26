#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FixedSubsetSpreadSum.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/FixedSubsetSpreadSum.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <optional>
#include <set>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
inline std::uint32_t fixed_subset_spread_sum(std::span<const std::int32_t> values,std::size_t k){
    using U=std::uint64_t;constexpr U p=1000000007;const auto n=values.size();if(n>=p)throw std::length_error("size below modulus required");
    if(k<=1||k>n)return 0;
    std::vector<std::int32_t> a(values.begin(),values.end());std::sort(a.begin(),a.end());std::vector<U> inv(n+1);inv[1]=1;
    for(std::size_t i=2;i<=n;++i)inv[i]=p-p/i*inv[p%i]%p;
    U choose=1,sum=0;for(std::size_t i=k-1;i<n;++i){auto diff=std::int64_t(a[i])-a[n-1-i];U v=U((diff%std::int64_t(p)+std::int64_t(p))%std::int64_t(p));sum=(sum+v*choose)%p;
        if(i+1<n)choose=choose*(i+1)%p*inv[i+2-k]%p;}
    return std::uint32_t(sum);
}
} // namespace eez::daily
