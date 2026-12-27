#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CommonInkQuota.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/CommonInkQuota.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::optional<std::vector<std::uint32_t>>
common_ink_quota(std::span<const std::vector<std::uint32_t>> caps, std::uint64_t total) {
    if (caps.empty())
        throw std::invalid_argument("need a printer");
    auto color = caps[0];
    for (auto const &v : caps) {
        if (v.size() != color.size())
            throw std::invalid_argument("same color count");
        for (std::size_t j = 0; j < v.size(); ++j)
            color[j] = std::min(color[j], v[j]);
    }
    for (auto &x : color) {
        x = static_cast<std::uint32_t>(std::min<std::uint64_t>(x, total));
        total -= x;
    }
    if (total)
        return std::nullopt;
    return color;
}
} // namespace eez::daily
