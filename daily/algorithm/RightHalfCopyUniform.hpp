#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RightHalfCopyUniform.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/RightHalfCopyUniform.hpp.html
#include <algorithm>
#include <cstddef>
#include <optional>
#include <span>
#include <vector>

namespace eez::daily {
struct RightHalfCopyStep{std::size_t left,half;};
// Copy the right half of an even-length interval onto its left half.
inline std::optional<std::vector<RightHalfCopyStep>> right_half_copy_uniform(
        std::span<const int> p,int value){
    std::vector<RightHalfCopyStep> answer;
    if(p.empty())return answer;
    if(p.back()!=value)return std::nullopt;
    std::size_t end=p.size()-1;
    while(end){
        if(p[end-1]==value){--end;continue;}
        const auto k=std::min(end,p.size()-end);
        answer.push_back({end-k,k});end-=k;
    }
    return answer;
}
}  // namespace eez::daily
