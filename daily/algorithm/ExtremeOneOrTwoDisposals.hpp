#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExtremeOneOrTwoDisposals.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ExtremeOneOrTwoDisposals.hpp.html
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
struct ExtremeDisposal{std::int64_t retained;std::size_t doubles;};
inline std::optional<ExtremeDisposal> extreme_one_two_disposals(std::span<const std::int32_t> values,std::size_t k){
    if(values.size()>std::numeric_limits<std::uint32_t>::max())throw std::length_error("item count");
    auto n=values.size();if(k>n)return std::nullopt;std::vector<std::int32_t>a(values.begin(),values.end());std::sort(a.begin(),a.end());std::vector<std::int64_t> s(n+1);
    for(std::size_t i=0;i<n;++i)s[i+1]=s[i]+a[i];
    ExtremeDisposal best{s[n-k],0};for(std::size_t t=1;t<=std::min(n-k,k);++t){auto v=s[n-k+t]-s[2*t];if(v>best.retained)best={v,t};}return best;
}
} // namespace eez::daily
