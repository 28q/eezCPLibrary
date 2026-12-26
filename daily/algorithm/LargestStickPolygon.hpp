#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LargestStickPolygon.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/LargestStickPolygon.hpp.html
#include <algorithm>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::optional<std::uint64_t> max_polygon_perimeter(std::span<const std::uint32_t> sticks){
    std::vector<std::uint32_t> a(sticks.begin(),sticks.end());std::sort(a.begin(),a.end());
    std::uint64_t sum=0;for(auto v:a){if(!v)throw std::invalid_argument("zero side");if(v>std::numeric_limits<std::uint64_t>::max()-sum)throw std::overflow_error("perimeter");sum+=v;}
    while(a.size()>=3){if(a.back()<sum-a.back())return sum;sum-=a.back();a.pop_back();}
    return std::nullopt;
}
} // namespace eez::daily
