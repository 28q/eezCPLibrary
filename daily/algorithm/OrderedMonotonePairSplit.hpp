#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedMonotonePairSplit.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedMonotonePairSplit.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct MonotonePairPlan {
    std::uint32_t count;
    std::vector<int> increasing, decreasing;
};
// Split p[i]=a[i]+b[i] into NONNEGATIVE rails: a weakly rising, b weakly falling.
// The allowed inclusive range for a[i] is [lo[i],hi[i]]. Count modulo mod and give one witness.
inline std::optional<MonotonePairPlan>
ordered_monotone_pair_split(std::span<const int> p, std::span<const int> lo,
                            std::span<const int> hi, std::uint32_t mod,
                            std::size_t budget = 20'000'000) {
    if (!mod || p.size() != lo.size() || p.size() != hi.size())
        return std::nullopt;
    MonotonePairPlan out{std::uint32_t(1 % mod), {}, {}};
    if (p.empty())
        return out;
    int bound = 0, prev = 0;
    for (std::size_t i = 0; i < p.size(); ++i) {
        if (p[i] < 0 || lo[i] < 0 || hi[i] < lo[i] || hi[i] > p[i])
            return std::nullopt;
        const auto rise = i ? std::max<std::int64_t>(0, std::int64_t(p[i]) - p[i - 1]) : 0;
        const auto a = std::max<std::int64_t>(lo[i], prev + rise);
        if (a > hi[i])
            return std::nullopt;
        prev = int(a);
        out.increasing.push_back(prev);
        out.decreasing.push_back(p[i] - prev);
        bound = std::max(bound, hi[i]);
    }
    if (bound == std::numeric_limits<int>::max() || std::size_t(bound) + 1 > budget / p.size())
        throw std::length_error("monotone split DP budget");
    std::vector<std::uint32_t> dp(bound + 1), next(bound + 1);
    for (int x = lo[0]; x <= hi[0]; ++x)
        dp[x] = std::uint32_t(1 % mod);
    for (std::size_t i = 1; i < p.size(); ++i) {
        const auto gap = std::max(0, p[i] - p[i - 1]);
        std::uint64_t sum = 0;
        for (int x = 0; x <= bound; ++x) {
            if (x >= gap) {
                sum += dp[x - gap];
                if (sum >= mod)
                    sum -= mod;
            }
            next[x] = (lo[i] <= x && x <= hi[i]) ? std::uint32_t(sum) : 0;
        }
        dp.swap(next);
    }
    std::uint64_t sum = 0;
    for (auto x : dp) {
        sum += x;
        if (sum >= mod)
            sum -= mod;
    }
    out.count = std::uint32_t(sum);
    return out;
}
} // namespace eez::daily
