#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AdversarialCardSupplement.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/AdversarialCardSupplement.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::optional<std::uint32_t> adversarial_card_supplement(std::span<const std::uint32_t> opponent,
                                                                std::span<const std::uint32_t> own,
                                                                std::uint32_t deck, std::size_t wins) {
    using U = std::uint32_t;
    auto n = opponent.size();
    if (!n || n > 1000000 || own.size() != n - 1 || wins > n)
        throw std::invalid_argument("hands");
    std::vector<U> a(opponent.begin(), opponent.end()), b(own.begin(), own.end()), occupied = a;
    occupied.insert(occupied.end(), b.begin(), b.end());
    std::sort(a.begin(), a.end());
    std::sort(b.begin(), b.end());
    std::sort(occupied.begin(), occupied.end());
    if (!occupied.front() || occupied.back() > deck ||
        std::adjacent_find(occupied.begin(), occupied.end()) != occupied.end())
        throw std::invalid_argument("rank range or repetition");
    auto enough = [&](U x) {
        std::vector<U> p = b;
        p.insert(std::lower_bound(p.begin(), p.end(), x), x);
        std::size_t loss = 0;
        for (auto y : a)
            if (loss < n && p[loss] <= y)
                ++loss;
        return n - loss >= wins;
    };
    std::uint64_t l = 1, r = std::uint64_t(deck) + 1;
    while (l < r) {
        auto m = l + (r - l) / 2;
        if (enough(static_cast<U>(m)))
            r = m;
        else
            l = m + 1;
    }
    for (auto it = std::lower_bound(occupied.begin(), occupied.end(), l); it != occupied.end() && *it == l;
         ++it)
        ++l;
    if (l > deck)
        return std::nullopt;
    return static_cast<U>(l);
}
} // namespace eez::daily
