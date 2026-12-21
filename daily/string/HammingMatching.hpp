#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/HammingMatching.hpp
// https://28q.github.io/eezCPLibrary/daily/string/HammingMatching.hpp.html
#include "SuffixIndex.hpp"
#include <concepts>
#include <cstddef>
#include <limits>
#include <numeric>
#include <optional>
#include <span>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>

namespace eez::daily {

class HammingIndex {
    SuffixIndex index_;

    template<class Visit>
    std::optional<int> scan(int a, int b, int length, int limit, Visit&& visit) const {
        if (a < 0 || b < 0 || length < 0 || a > size() - length || b > size() - length || limit < 0)
            throw std::out_of_range("substring or mismatch limit");
        int count = 0;
        for (int k = 0; k < length;) {
            const auto equal = index_.lce(a + k, b + k);
            if (equal >= length - k) break;
            k += equal;
            if (count == limit) return std::nullopt;
            ++count;
            visit(k++);
        }
        return count;
    }

public:
    explicit HammingIndex(std::string_view s) : index_(s) {}
    template<std::integral T, std::size_t Extent>
    explicit HammingIndex(std::span<T, Extent> s) : index_(s) {}
    int size() const { return index_.size(); }
    std::optional<int> distance_at_most(int a, int b, int length, int limit) const {
        return scan(a, b, length, limit, [](int) {});
    }
    std::optional<std::vector<int>> mismatch_positions(int a, int b, int length, int limit) const {
        std::vector<int> out;
        if (!scan(a, b, length, limit, [&](int k) { out.push_back(k); })) return std::nullopt;
        return out;
    }
};

inline std::vector<int> hamming_matches(std::string_view text, std::string_view pattern, int limit) {
    if (limit < 0) throw std::out_of_range("mismatch limit");
    const auto n = text.size(), m = pattern.size();
    if (m > n) return {};
    constexpr std::size_t max = std::numeric_limits<int>::max() - 1;
    if (n > max) throw std::length_error("text too large");
    if (std::size_t(limit) >= m) {
        std::vector<int> out(n - m + 1);
        std::iota(out.begin(), out.end(), 0);
        return out;
    }
    if (m > max - n) throw std::length_error("combined text and pattern too large");
    std::string joined(text);
    joined.append(pattern);
    const HammingIndex index(joined);
    std::vector<int> out;
    for (auto i = 0; i <= static_cast<int>(n - m); ++i)
        if (index.distance_at_most(i, static_cast<int>(n), static_cast<int>(m), limit)) out.push_back(i);
    return out;
}

} // namespace eez::daily
