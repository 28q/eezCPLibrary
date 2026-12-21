#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/RunLengthPatternMatching.hpp
// https://28q.github.io/eezCPLibrary/daily/string/RunLengthPatternMatching.hpp.html
#include "PrefixFunction.hpp"
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

template<class T>
struct TextRun {
    T symbol;
    std::uint64_t length;
    friend bool operator==(const TextRun&, const TextRun&) = default;
};

namespace run_length_pattern_detail {
template<class T>
std::pair<std::vector<TextRun<T>>, std::vector<std::uint64_t>> normalized(std::span<const TextRun<T>> input) {
    std::vector<TextRun<T>> runs;
    std::vector<std::uint64_t> ends{0};
    for (const auto& r : input) {
        if (!r.length) continue;
        if (r.length > std::numeric_limits<std::uint64_t>::max() - ends.back())
            throw std::length_error("decoded length too large");
        if (!runs.empty() && runs.back().symbol == r.symbol) {
            runs.back().length += r.length;
            ends.back() += r.length;
        } else {
            runs.push_back(r);
            ends.push_back(ends.back() + r.length);
        }
    }
    return {std::move(runs), std::move(ends)};
}
} // namespace run_length_pattern_detail

// Result consists of inclusive intervals of starting positions, in order.
template<class T>
std::vector<std::pair<std::uint64_t, std::uint64_t>>
run_length_occurrences(std::span<const TextRun<T>> text, std::span<const TextRun<T>> pattern) {
    const auto [t, ends] = run_length_pattern_detail::normalized(text);
    const auto [p, pends] = run_length_pattern_detail::normalized(pattern);
    if (p.empty()) return {{0, ends.back()}};
    if (pends.back() > ends.back()) return {};
    std::vector<std::pair<std::uint64_t, std::uint64_t>> result;
    if (p.size() == 1) {
        for (std::size_t i = 0; i < t.size(); ++i)
            if (t[i].symbol == p[0].symbol && t[i].length >= p[0].length)
                result.emplace_back(ends[i], ends[i + 1] - p[0].length);
        return result;
    }
    const auto mid = std::span<const TextRun<T>>(p).subspan(1, p.size() - 2);
    for (const auto j : kmp_occurrences(t, mid)) {
        const std::size_t k = j + mid.size();
        if (j == 0 || k == t.size()) continue;
        if (t[j - 1].symbol == p.front().symbol && t[j - 1].length >= p.front().length &&
            t[k].symbol == p.back().symbol && t[k].length >= p.back().length) {
            const auto start = ends[j] - p.front().length;
            result.emplace_back(start, start);
        }
    }
    return result;
}

} // namespace eez::daily
