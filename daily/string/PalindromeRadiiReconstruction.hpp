#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/PalindromeRadiiReconstruction.hpp
// https://28q.github.io/eezCPLibrary/daily/string/PalindromeRadiiReconstruction.hpp.html
#include "../data-structure/UnionFind.hpp"
#include "Manacher.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {

// Reconstructs integer labels realizing both exact Manacher arrays, if possible.
inline std::optional<std::vector<std::int32_t>>
reconstruct_palindrome_radii(std::span<const std::size_t> odd,
                            std::span<const std::size_t> even) {
    const auto n = odd.size();
    if (even.size() != n) return std::nullopt;
    if (n > std::size_t(std::numeric_limits<std::int32_t>::max()))
        throw std::length_error("palindrome radii reconstruction length");
    for (std::size_t i = 0; i < n; ++i) {
        if (odd[i] == 0 || odd[i] > std::min(i + 1, n - i) ||
            even[i] > std::min(i, n - i)) return std::nullopt;
    }
    UnionFind eq(static_cast<std::uint32_t>(n));
    const auto constrain = [&]<bool Odd>(std::span<const std::size_t> rad) {
        for (std::size_t i = 0, l = 0, r = 0; i < n; ++i) {
            auto k = std::size_t(Odd);
            const auto target = rad[i];
            if (i < r) {
                const auto mirror = l + (r - 1 - i) + !Odd;
                k = std::min(r - i, rad[mirror]);
                if (target < k) return false;
                if (k < r - i) {
                    // The reflected maximal palindrome ends strictly inside [l,r).
                    if (target != k) return false;
                    continue;
                }
            }
            for (; k < target; ++k)
                eq.merge(static_cast<std::int32_t>(i - k - !Odd),
                         static_cast<std::int32_t>(i + k));
            if (i + target > r) {
                l = i - (target - Odd);
                r = i + target;
            }
        }
        return true;
    };
    if (!constrain.template operator()<true>(odd) ||
        !constrain.template operator()<false>(even))
        return std::nullopt;

    std::vector<std::int32_t> labels(n, -1), word(n);
    std::int32_t next = 0;
    for (std::size_t i = 0; i < n; ++i) {
        auto& q = labels[eq.leader(static_cast<std::int32_t>(i))];
        if (q < 0) q = next++;
        word[i] = q;
    }
    const Manacher check(word);
    if (!std::equal(odd.begin(), odd.end(), check.odd().begin()) ||
        !std::equal(even.begin(), even.end(), check.even().begin())) return std::nullopt;
    return word;
}

} // namespace eez::daily
