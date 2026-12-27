#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SubsetExtremaProductTotal.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SubsetExtremaProductTotal.hpp.html
#include <algorithm>
#include <cstdint>
#include <vector>

namespace eez::daily {
inline std::uint32_t subset_extrema_product_total(std::vector<std::int64_t> a){
    constexpr std::int64_t p=998244353;std::sort(a.begin(),a.end());std::int64_t s=0,ans=0;
    for(auto x:a){x%=p;if(x<0)x+=p;ans=(ans+x*(s+x))%p;s=(2*s+x)%p;}return std::uint32_t(ans);
}
} // namespace eez::daily
