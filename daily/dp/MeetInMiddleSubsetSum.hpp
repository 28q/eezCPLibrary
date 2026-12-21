#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/dp/MeetInMiddleSubsetSum.hpp
// https://28q.github.io/eezCPLibrary/daily/dp/MeetInMiddleSubsetSum.hpp.html
#include <algorithm>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <vector>

namespace eez::daily {
class MeetInMiddleSubsetSum {
    struct Entry { long long sum; std::uint32_t mask; };
    std::vector<Entry> left_, right_;
    std::size_t split_;

    static std::vector<Entry> build(const std::vector<long long>& a, std::size_t l, std::size_t r) {
        const auto n = std::uint32_t{1} << (r - l);
        std::vector<Entry> e(n);
        for (std::uint32_t m = 1; m < n; ++m)
            e[m] = {e[m & (m - 1)].sum + a[l + std::countr_zero(m)], m};
        return e;
    }

    // Counts via comparisons to (bound - x), avoiding overflow on a wide query.
    auto cut(long long bound, long long x, bool inclusive) const {
        if (x > 0 && bound < std::numeric_limits<long long>::min() + x) return right_.begin();
        if (x < 0 && bound > std::numeric_limits<long long>::max() + x) return right_.end();
        const auto y = bound - x;
        if (inclusive)
            return std::upper_bound(right_.begin(), right_.end(), y,
                                    [](long long t, const Entry& e) { return t < e.sum; });
        return std::lower_bound(right_.begin(), right_.end(), y,
                                [](const Entry& e, long long t) { return e.sum < t; });
    }

public:
    explicit MeetInMiddleSubsetSum(const std::vector<long long>& a) : split_(a.size() / 2) {
        if (a.size() > 44) throw std::invalid_argument("meet-in-the-middle subset count");
        left_ = build(a, 0, split_);
        right_ = build(a, split_, a.size());
        std::sort(right_.begin(), right_.end(), [](auto a, auto b) { return a.sum < b.sum; });
    }

    // Closed interval; counts subsets of indices, including the empty subset.
    std::uint64_t count(long long lo, long long hi) const {
        if (lo > hi) return 0;
        std::uint64_t answer = 0;
        for (auto [x, m] : left_) answer += cut(hi, x, true) - cut(lo, x, false);
        return answer;
    }
    std::uint64_t count(long long target) const { return count(target, target); }

    std::optional<std::uint64_t> find(long long target) const {
        for (auto [x, m] : left_) {
            auto it = cut(target, x, false);
            if (it != cut(target, x, true))
                return std::uint64_t(m) | (std::uint64_t(it->mask) << split_);
        }
        return std::nullopt;
    }
};
} // namespace eez::daily
