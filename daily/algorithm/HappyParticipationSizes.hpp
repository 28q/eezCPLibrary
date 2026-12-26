#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/HappyParticipationSizes.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/HappyParticipationSizes.hpp.html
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
inline std::vector<std::size_t> happy_participation_sizes(std::span<const std::int32_t> thresholds){
    if(thresholds.size()>std::numeric_limits<std::uint32_t>::max())throw std::length_error("participants");
    std::vector<std::int32_t>a(thresholds.begin(),thresholds.end());std::sort(a.begin(),a.end());std::vector<std::size_t> out;
    for(std::size_t k=0;;++k){auto n=std::int64_t(k);if((!k||a[k-1]<n)&&(k==a.size()||n<a[k]))out.push_back(k);if(k==a.size())break;}return out;
}
} // namespace eez::daily
