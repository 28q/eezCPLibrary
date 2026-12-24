#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RequestedGroupSizes.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/RequestedGroupSizes.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
namespace requested_size_teams_detail {
using U = std::uint64_t;
inline void check(std::size_t n) {
    if (n > std::numeric_limits<std::uint32_t>::max())
        throw std::length_error("label or item count exceeds UINT32_MAX");
}
} // namespace requested_size_teams_detail
inline std::vector<std::vector<std::size_t>>
requested_size_teams(std::span<const std::uint32_t> sizes) {
    using namespace requested_size_teams_detail;

    check(sizes.size());
    std::map<std::uint32_t, std::vector<std::size_t>> bins;
    std::vector<std::vector<std::size_t>> ans;
    for (std::size_t i = 0; i < sizes.size(); ++i)
        if (auto s = sizes[i]) {
            auto &v = bins[s];
            v.push_back(i);
            if (v.size() == s) {
                ans.push_back({});
                ans.back().swap(v);
            }
        }
    return ans;
}
} // namespace eez::daily
