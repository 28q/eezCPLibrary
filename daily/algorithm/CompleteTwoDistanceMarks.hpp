#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CompleteTwoDistanceMarks.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/CompleteTwoDistanceMarks.hpp.html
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
inline std::vector<std::uint32_t> complete_two_distance_marks(std::span<const std::uint32_t> marks,std::uint32_t l,std::uint32_t dx,std::uint32_t dy){
    using U=std::uint64_t;if(!dx||!dy||dx>l||dy>l)throw std::invalid_argument("distances in 1..length");std::set<std::uint32_t> old(marks.begin(),marks.end());
    if(!old.contains(0)||!old.contains(l)||*old.rbegin()>l)throw std::invalid_argument("both endpoints in bounded marks");
    auto partner=[&](std::uint32_t p,std::uint32_t d){return (p>=d&&old.contains(p-d))||(U(p)+d<=l&&old.contains(p+d));};bool x=false,y=false;for(auto p:old){x|=partner(p,dx);y|=partner(p,dy);}
    if(x&&y)return {};
    if(!x&&y)return {dx};
    if(x&&!y)return {dy};
    for(auto p:old){if(p>=dx&&partner(p-dx,dy))return {p-dx};if(U(p)+dx<=l&&partner(p+dx,dy))return {p+dx};}
    return {dx,dy};
}
} // namespace eez::daily
