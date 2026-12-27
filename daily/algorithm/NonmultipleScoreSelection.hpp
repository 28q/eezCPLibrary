#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NonmultipleScoreSelection.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/NonmultipleScoreSelection.hpp.html
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>

namespace eez::daily {
struct NonmultipleScore{std::uint64_t sum;std::optional<std::size_t> discarded;};
inline std::optional<NonmultipleScore> nonmultiple_score_selection(std::span<const std::uint32_t>a,std::uint32_t d){
    if(!d)throw std::invalid_argument("positive divisor");
    if(a.size()>std::numeric_limits<std::uint32_t>::max())throw std::length_error("bag size");
    std::uint64_t sum=0;std::optional<std::size_t> id;for(std::size_t i=0;i<a.size();++i){sum+=a[i];if(a[i]%d&&(!id||a[i]<a[*id]))id=i;}
    if(sum%d)return NonmultipleScore{sum,std::nullopt};
    if(!id)return std::nullopt;
    return NonmultipleScore{sum-a[*id],id};
}
} // namespace eez::daily
