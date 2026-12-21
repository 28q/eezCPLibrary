#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/MinimumUniqueAbbreviation.hpp
// https://28q.github.io/eezCPLibrary/daily/string/MinimumUniqueAbbreviation.hpp.html
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace eez::daily {

struct UniqueAbbreviation {
    std::uint32_t keep_mask;
    std::string text;
};

// Decimal omitted-run lengths count by digits, literal bytes count by one.
inline std::optional<UniqueAbbreviation> minimum_unique_abbreviation(
    std::string_view target, std::span<const std::string_view> dictionary) {
    const auto n = target.size();
    if (n > 22) throw std::length_error("unique abbreviation target length exceeds 22");
    const auto full = (std::uint32_t{1} << n) - 1;
    std::vector<std::uint32_t> constraints;
    for (auto word : dictionary) if (word.size() == n) {
        std::uint32_t diff = 0;
        for (std::size_t i = 0; i < n; ++i)
            if (word[i] != target[i]) diff |= std::uint32_t{1} << i;
        if (!diff) return std::nullopt;
        constraints.push_back(diff);
    }
    if (constraints.empty()) return UniqueAbbreviation{0, n ? std::to_string(n) : std::string{}};
    std::vector<unsigned char> bad(std::size_t(full) + 1);
    for (auto d : constraints) bad[d] = 1;
    for (std::uint32_t step = 1; step <= full; step <<= 1)
        for (std::uint32_t mask = 0; mask <= full; mask += 2 * step)
            for (std::uint32_t i = 0; i < step; ++i) bad[mask + step + i] |= bad[mask + i];
    std::size_t best = std::numeric_limits<std::size_t>::max();
    std::uint32_t keep = full;
    for (std::uint32_t m = 0; m <= full; ++m) if (!bad[full ^ m]) {
        std::size_t cost = 0, run = 0;
        for (std::size_t i = 0; i < n; ++i)
            if (m >> i & 1) {
                cost += 1 + (run != 0) + (run >= 10);
                run = 0;
            } else ++run;
        cost += (run != 0) + (run >= 10);
        if (cost < best) { best = cost; keep = m; }
    }
    std::string text;
    text.reserve(best);
    std::size_t run = 0;
    for (std::size_t i = 0; i < n; ++i)
        if (keep >> i & 1) {
            if (run) text += std::to_string(run);
            text += target[i];
            run = 0;
        } else ++run;
    if (run) text += std::to_string(run);
    return UniqueAbbreviation{keep, std::move(text)};
}

} // namespace eez::daily
