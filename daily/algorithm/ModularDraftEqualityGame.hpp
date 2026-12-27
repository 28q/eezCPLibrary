#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ModularDraftEqualityGame.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ModularDraftEqualityGame.hpp.html
#include <cstdint>
#include <map>
#include <span>
#include <stdexcept>

namespace eez::daily {
inline bool modular_draft_second_equal(std::uint32_t m, std::span<const std::uint32_t> a) {
    if (m < 2 || a.size() % 2)
        throw std::invalid_argument("even number of cards and m>=2");
    auto width = m % 2 ? m : m / 2;
    std::map<std::uint32_t, bool> odd;
    bool phase = false;
    for (auto x : a) {
        auto r = x % m, c = r % width;
        odd[c] = !odd[c];
        phase ^= r >= width;
    }
    for (auto [_, v] : odd)
        if (v)
            return false;
    return !phase;
}
} // namespace eez::daily
