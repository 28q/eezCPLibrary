#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EqualAverageBipartition.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/EqualAverageBipartition.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
namespace same_average_bag_subset_detail {
using U = std::uint64_t;
inline void check(std::size_t n) {
    if (n > std::numeric_limits<std::uint32_t>::max())
        throw std::length_error("label or item count exceeds UINT32_MAX");
}
} // namespace same_average_bag_subset_detail
inline std::optional<std::vector<std::size_t>>
same_average_bag_subset(std::span<const std::uint32_t> a) {
    using namespace same_average_bag_subset_detail;

    check(a.size());
    if (a.size() > 32)
        throw std::length_error("at most 32 items");
    if (a.size() < 2)
        return std::nullopt;
    unsigned n = a.size(), l = n / 2, r = n - l;
    std::int64_t total = 0;
    for (auto x : a)
        total += x;
    auto sums = [&](unsigned start, unsigned count) {
        std::vector<std::int64_t> s(1u << count);
        for (unsigned j = 0; j < count; ++j) {
            auto w = std::int64_t(n) * a[start + j] - total;
            for (unsigned m = 0; m < (1u << j); ++m)
                s[m | (1u << j)] = s[m] + w;
        }
        return s;
    };
    auto left = sums(0, l), right = sums(l, r);
    std::map<std::int64_t, std::pair<unsigned, unsigned>> dict;
    for (unsigned m = 0; m < left.size(); ++m) {
        auto [it, inserted] = dict.emplace(left[m], std::pair{m, m});
        if (!inserted)
            it->second.second = m;
    }
    for (unsigned m = 0; m < right.size(); ++m) {
        auto it = dict.find(-right[m]);
        if (it == dict.end())
            continue;
        for (unsigned t : {it->second.first, it->second.second}) {
            if ((!m && !t) || (m + 1 == right.size() && t + 1 == left.size()))
                continue;
            std::vector<std::size_t> ans;
            for (unsigned i = 0; i < l; ++i)
                if (t >> i & 1)
                    ans.push_back(i);
            for (unsigned j = 0; j < r; ++j)
                if (m >> j & 1)
                    ans.push_back(l + j);
            return ans;
        }
    }
    return std::nullopt;
}
} // namespace eez::daily
