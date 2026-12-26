#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LabelSelfFrequency.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/LabelSelfFrequency.hpp.html
#include <cstddef>
#include <cstdint>
#include <map>
#include <span>

namespace eez::daily {
inline std::size_t minimum_self_frequency_deletions(std::span<const std::uint32_t> values){
    std::map<std::uint32_t,std::size_t> f;for(auto x:values)++f[x];
    auto removed=values.size();for(auto [x,c]:f)if(c>=x)removed-=x;
    return removed;
}
} // namespace eez::daily
