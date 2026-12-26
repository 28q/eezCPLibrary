#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CoordinateMaximumSelection.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/CoordinateMaximumSelection.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::optional<std::vector<std::size_t>> coordinate_maximum_selection(const std::vector<std::vector<std::int32_t>>& candidates,std::span<const std::int32_t> target){
    std::vector<std::size_t> out;std::vector<bool> done(target.size());std::size_t missing=done.size();
    for(std::size_t i=0;i<candidates.size();++i){
        const auto& v=candidates[i];if(v.size()!=target.size())throw std::invalid_argument("coordinate dimension");
        bool ok=true;for(std::size_t j=0;j<v.size();++j)if(v[j]>target[j])ok=false;
        if(!ok)continue;
        bool used=false;for(std::size_t j=0;j<v.size();++j)if(!done[j] && v[j]==target[j]){done[j]=true;--missing;used=true;}
        if(used || (target.empty() && out.empty()))out.push_back(i);
    }
    if(missing||out.empty())return std::nullopt;
    return out;
}
} // namespace eez::daily
