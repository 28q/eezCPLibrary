#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ReplicableExtractionPattern.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ReplicableExtractionPattern.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <map>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct ExtractionPattern {
    std::size_t copies;
    std::vector<std::int32_t> items;
};
inline std::optional<ExtractionPattern> replicable_extraction_pattern(std::span<const std::int32_t> a,
                                                                      std::size_t k) {
    if (!k)
        throw std::invalid_argument("positive pattern size");
    if (k > a.size())
        return std::nullopt;
    std::map<std::int32_t, std::size_t> f;
    for (auto x : a)
        ++f[x];
    std::size_t l = 1, h = a.size() / k;
    while (l < h) {
        auto t = l + (h - l) / 2 + (h - l) % 2;
        std::size_t slots = 0;
        for (auto [x, c] : f) {
            (void)x;
            slots += c / t;
        }
        if (slots >= k)
            l = t;
        else
            h = t - 1;
    }
    ExtractionPattern z{l, {}};
    for (auto [x, c] : f) {
        z.items.insert(z.items.end(), std::min(k - z.items.size(), c / l), x);
        if (z.items.size() == k)
            break;
    }
    return z;
}
} // namespace eez::daily
