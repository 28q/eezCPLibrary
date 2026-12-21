#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/geometry/IntegerLineEnvelope.hpp
// https://28q.github.io/eezCPLibrary/fast/geometry/IntegerLineEnvelope.hpp.html
#include <cstdint>
#include <optional>
#include <type_traits>
#include <utility>
#include <vector>

namespace eez::fast {

struct IntegerLineRun {
    using Line = std::pair<std::int32_t, std::int32_t>; // slope, intercept
    std::int64_t first, last;                          // inclusive
    Line line;
    __int128_t value_at(std::int64_t x) const {
        return __int128_t(line.first) * x + line.second;
    }
    bool operator==(const IntegerLineRun&) const = default;
};

namespace integer_line_detail {
// ask(x) returns the lexicographically first optimal (slope, intercept).
template<bool Max, class Ask>
std::vector<IntegerLineRun> runs(std::int64_t l, std::int64_t r, Ask ask) {
    using I = std::int64_t;
    using Line = IntegerLineRun::Line;
    static_assert(std::is_same_v<decltype(ask(l)), std::optional<Line>>,
                  "support must return optional<pair<int32_t,int32_t>>");
    std::vector<IntegerLineRun> out;
    if (l > r) return out;
    std::optional<Line> start = ask(l);
    if (!start) return out;

    struct Range { I l, r; Line a, b; };
    std::vector<Range> todo{{l, r, *start, r == l ? *start : *ask(r)}};
    while (!todo.empty()) {
        const auto [lo, hi, a, b] = todo.back();
        todo.pop_back();
        if (a == b) {
            if (!out.empty() && out.back().line == a) out.back().last = hi;
            else out.push_back({lo, hi, a});
            continue;
        }
        // t = first integer where b wins over a, necessarily lo < t <= hi.
        // For minimum, b has a smaller slope and wins equality; for maximum
        // it has a larger slope and must win strictly. Differences fit in i64.
        const I n = Max ? I(a.second) - b.second : I(b.second) - a.second;
        const I d = Max ? I(b.first) - a.first : I(a.first) - b.first;
        const I t = n / d + (Max ? 1 - (n % d < 0) : (n % d > 0));
        const Line left = t - 1 == lo ? a : *ask(t - 1);
        const Line right = t == hi ? b : *ask(t);
        todo.push_back({t, hi, right, b});
        todo.push_back({lo, t - 1, a, left});
    }
    return out;
}
} // namespace integer_line_detail

template<class Hull>
std::vector<IntegerLineRun> minimum_line_runs(const Hull& h, std::int64_t l, std::int64_t r) {
    return integer_line_detail::runs<false>(l, r, [&](auto x) { return h.minimum(x, 1); });
}

template<class Hull>
std::vector<IntegerLineRun> maximum_line_runs(const Hull& h, std::int64_t l, std::int64_t r) {
    return integer_line_detail::runs<true>(l, r, [&](auto x) { return h.maximum(x, 1); });
}
} // namespace eez::fast
