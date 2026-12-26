#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MajorityDominantRunner.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/MajorityDominantRunner.hpp.html
#include <cstddef>
#include <cstdint>
#include <optional>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::optional<std::size_t> majority_dominant_runner(const std::vector<std::vector<std::int32_t>>& rows){
    if(rows.empty())return std::nullopt;
    const auto d=rows.front().size();if(!d)throw std::invalid_argument("no events");
    for(const auto& row:rows)if(row.size()!=d)throw std::invalid_argument("ranking dimensions");
    auto beats=[&](auto i,auto j){std::size_t votes=0;for(std::size_t t=0;t<d;++t)votes+=rows[i][t]<rows[j][t];return votes>d/2;};
    std::size_t candidate=0;for(std::size_t i=1;i<rows.size();++i)if(beats(i,candidate))candidate=i;
    for(std::size_t i=0;i<rows.size();++i)if(i!=candidate && !beats(candidate,i))return std::nullopt;
    return candidate;
}
} // namespace eez::daily
