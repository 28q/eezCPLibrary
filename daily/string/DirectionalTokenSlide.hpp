#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/DirectionalTokenSlide.hpp
// https://28q.github.io/eezCPLibrary/daily/string/DirectionalTokenSlide.hpp.html
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <string_view>
#include <vector>

namespace eez::daily {

// A token walks from 'from' to 'to', one cell at a time, in the current board.
struct DirectionalTokenSlideRun {
    std::size_t from, to;
};
struct DirectionalTokenSlidePlan {
    std::uint64_t moves;
    std::vector<DirectionalTokenSlideRun> runs;
};

namespace directional_token_slide_detail {
template<class OnMove>
inline std::optional<std::uint64_t> scan(std::string_view p, std::string_view q, OnMove on_move) {
    if (p.size() != q.size()) return std::nullopt;
    const std::size_t n = p.size();
    std::uint64_t moves = 0;
    bool overflow = false;
    std::size_t i = 0, j = 0;
    for (;;) {
        while (i < n && p[i] == '_') ++i;
        while (j < n && q[j] == '_') ++j;
        if (i == n || j == n) {
            if (i != j) return std::nullopt;
            if (overflow) throw std::overflow_error("directional token slide count");
            return moves;
        }
        const char t = p[i];
        if ((t != 'L' && t != 'R') || t != q[j]) return std::nullopt;
        if ((t == 'L' && j > i) || (t == 'R' && j < i)) return std::nullopt;
        if (i != j) {
            const std::size_t d = i < j ? j - i : i - j;
            if (d > std::numeric_limits<std::uint64_t>::max() - moves) overflow = true;
            else moves += static_cast<std::uint64_t>(d);
            on_move(DirectionalTokenSlideRun{i, j});
        }
        ++i;
        ++j;
    }
}
} // namespace directional_token_slide_detail

// Exactly the two unit moves "_L" -> "L_" and "R_" -> "_R" are allowed.
inline std::optional<std::uint64_t> directional_token_slide_distance(
    std::string_view source, std::string_view target) {
    return directional_token_slide_detail::scan(source, target, [](DirectionalTokenSlideRun) {});
}

inline std::optional<DirectionalTokenSlidePlan> directional_token_slide_plan(
    std::string_view source, std::string_view target) {
    DirectionalTokenSlidePlan plan{};
    std::vector<DirectionalTokenSlideRun> right;
    const auto distance = directional_token_slide_detail::scan(source, target, [&](auto run) {
        (run.from > run.to ? plan.runs : right).push_back(run);
    });
    if (!distance) return std::nullopt;
    plan.moves = *distance;
    // Left movers first, left to right. Right movers next, right to left.
    plan.runs.insert(plan.runs.end(), right.rbegin(), right.rend());
    return plan;
}
} // namespace eez::daily
