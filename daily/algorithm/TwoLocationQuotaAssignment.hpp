#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoLocationQuotaAssignment.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoLocationQuotaAssignment.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <numeric>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
inline std::vector<std::size_t> first_site_assignment(std::span<const std::pair<std::uint32_t,std::uint32_t>> costs,std::size_t k){
    if(k>costs.size())throw std::invalid_argument("site quota");
    std::vector<std::size_t> ids(costs.size());std::iota(ids.begin(),ids.end(),std::size_t{0});
    auto delta=[&](auto i){return std::int64_t(costs[i].first)-costs[i].second;};
    std::sort(ids.begin(),ids.end(),[&](auto i,auto j){return delta(i)<delta(j);});ids.resize(k);return ids;
}
} // namespace eez::daily
