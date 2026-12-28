#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LeftmostEqualMergeNormalForm.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/LeftmostEqualMergeNormalForm.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
inline std::vector<std::pair<std::size_t, std::uint64_t>>
leftmost_equal_merge_normal_form(std::span<const std::uint64_t> a) {
    using U = std::uint64_t;
    std::map<U, std::vector<std::size_t>> b;
    for (std::size_t i = 0; i < a.size(); ++i) {
        if (!a[i])
            throw std::invalid_argument("positive values");
        b[a[i]].push_back(i);
    }
    std::vector<std::pair<std::size_t, U>> z;
    while (!b.empty()) {
        auto it = b.begin();
        auto x = it->first;
        auto ids = std::move(it->second);
        b.erase(it);
        std::sort(ids.begin(), ids.end());
        if (ids.size() > 1) {
            if (x > std::numeric_limits<U>::max() / 2)
                throw std::overflow_error("merge");
            auto &q = b[2 * x];
            for (std::size_t j = 1; j < ids.size(); j += 2)
                q.push_back(ids[j]);
        }
        if (ids.size() % 2)
            z.emplace_back(ids.back(), x);
    }
    std::sort(z.begin(), z.end());
    return z;
}
} // namespace eez::daily
