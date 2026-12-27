#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FixedFeeDeadlineRecruitment.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/FixedFeeDeadlineRecruitment.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <numeric>
#include <optional>
#include <queue>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct FixedFeeRecruitment {
    std::size_t days;
    std::uint64_t fee;
    std::vector<std::size_t> assigned;
};
inline std::optional<FixedFeeRecruitment>
fixed_fee_deadline_recruitment(std::span<const std::uint32_t> tasks,
                               std::span<const std::pair<std::uint32_t, std::uint32_t>> workers,
                               std::uint64_t budget) {
    using T = std::pair<std::uint32_t, std::size_t>;
    auto n = tasks.size(), m = workers.size();
    if (n > 1000000 || m > 1000000)
        throw std::length_error("recruit size");
    if (!n)
        return FixedFeeRecruitment{0, 0, {}};
    std::vector<std::size_t> p(n), w(m);
    std::iota(p.begin(), p.end(), std::size_t{});
    std::iota(w.begin(), w.end(), std::size_t{});
    std::sort(p.begin(), p.end(), [&](auto i, auto j) { return tasks[i] > tasks[j]; });
    std::sort(w.begin(), w.end(), [&](auto i, auto j) { return workers[i].first > workers[j].first; });
    auto plan = [&](std::size_t d) -> std::optional<FixedFeeRecruitment> {
        std::priority_queue<T, std::vector<T>, std::greater<>> q;
        std::size_t j = 0;
        FixedFeeRecruitment z{d, 0, std::vector<std::size_t>(n)};
        for (std::size_t i = 0; i < n; i += d) {
            while (j < m && workers[w[j]].first >= tasks[p[i]]) {
                auto t = w[j++];
                q.emplace(workers[t].second, t);
            }
            if (q.empty() || q.top().first > budget - z.fee)
                return std::nullopt;
            auto [fee, t] = q.top();
            q.pop();
            z.fee += fee;
            for (std::size_t y = i; y < std::min(n, i + d); ++y)
                z.assigned[p[y]] = t;
        }
        return z;
    };
    std::size_t l = 1, r = n + 1;
    while (l < r) {
        auto d = l + (r - l) / 2;
        if (plan(d))
            r = d;
        else
            l = d + 1;
    }
    if (l == n + 1)
        return std::nullopt;
    return plan(l);
}
} // namespace eez::daily
