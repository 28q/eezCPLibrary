#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SuffixHalvingKeyPlan.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SuffixHalvingKeyPlan.hpp.html
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct SuffixKeyPlan {
    std::int64_t gain;
    std::vector<bool> halves;
};
// Process chests left to right. A paid key collects the current amount minus price;
// a free key first halves this and all subsequent chests (round down), then collects.
inline std::optional<SuffixKeyPlan> suffix_halving_key_plan(std::span<const int> p, int price) {
    if (price < 0)
        return std::nullopt;
    for (int x : p)
        if (x < 0)
            return std::nullopt;
    if (p.size() > std::size_t(std::numeric_limits<int>::max()))
        throw std::length_error("chest length");
    std::array<std::int64_t, 32> next{};
    std::vector<std::uint32_t> choice(p.size());
    for (auto j = p.size(); j > 0;) {
        --j;
        auto row = next;
        for (int h = 0; h <= 31; ++h) {
            const int step = std::min(31, h + 1);
            const auto paid = next[h] + (p[j] >> h) - price;
            const auto free = next[step] + (p[j] >> step);
            if (free > paid) {
                row[h] = free;
                choice[j] |= (std::uint32_t(1) << h);
            } else
                row[h] = paid;
        }
        next = row;
    }
    SuffixKeyPlan out{next[0], {}};
    int h = 0;
    for (auto c : choice) {
        const bool b = ((c >> h) & 1) != 0;
        out.halves.push_back(b);
        if (b)
            h = std::min(31, h + 1);
    }
    return out;
}
} // namespace eez::daily
