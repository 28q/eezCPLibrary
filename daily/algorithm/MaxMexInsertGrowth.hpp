#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MaxMexInsertGrowth.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/MaxMexInsertGrowth.hpp.html
#include <algorithm>
#include <cstdint>
#include <span>
#include <vector>

namespace eez::daily {
inline std::uint64_t max_mex_cardinality(std::span<const std::uint32_t> values,std::uint32_t steps) {
    std::vector<std::uint32_t> a(values.begin(),values.end());
    std::sort(a.begin(),a.end());
    a.erase(std::unique(a.begin(),a.end()),a.end());
    const std::uint64_t count=a.size();
    if (!steps) return count;
    if (a.empty() || count==std::uint64_t(a.back())+1) return count+steps;
    std::uint64_t mex=0;
    for(auto x:a){if(x!=mex) break; ++mex;}
    const auto candidate=std::uint32_t((std::uint64_t(a.back())+mex+1)/2);
    return count+!std::binary_search(a.begin(),a.end(),candidate);
}
} // namespace eez::daily
