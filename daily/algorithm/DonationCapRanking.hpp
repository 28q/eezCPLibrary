#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DonationCapRanking.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DonationCapRanking.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <queue>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct DonationCapPlan {
    std::size_t rank;
    std::vector<std::pair<std::size_t, std::uint64_t>> transfers;
};
inline DonationCapPlan
donation_cap_ranking(std::uint64_t own, std::span<const std::pair<std::uint64_t, std::uint64_t>> opponents) {
    using U = std::uint64_t;
    using T = std::pair<U, std::size_t>;
    if (own > 1000000000000000000ULL)
        throw std::out_of_range("own score");
    auto n = opponents.size();
    std::vector<std::size_t> p(n);
    for (std::size_t i = 0; i < n; ++i) {
        auto [s, c] = opponents[i];
        if (s > c || c > 1000000000000000000ULL)
            throw std::invalid_argument("score range");
        p[i] = i;
    }
    std::sort(p.begin(), p.end(), [&](auto i, auto j) { return opponents[i].first > opponents[j].first; });
    std::priority_queue<T, std::vector<T>, std::greater<>> q;
    std::size_t j = 0, best = n + 1, take = 0;
    std::vector<std::pair<std::size_t, U>> trace;
    for (;;) {
        while (j < n && opponents[p[j]].first > own) {
            auto i = p[j++];
            q.emplace(opponents[i].second - opponents[i].first + 1, i);
        }
        if (q.size() + 1 < best) {
            best = q.size() + 1;
            take = trace.size();
        }
        if (q.empty() || q.top().first > own)
            break;
        auto [c, i] = q.top();
        q.pop();
        own -= c;
        trace.emplace_back(i, c);
    }
    trace.resize(take);
    return {best, trace};
}
} // namespace eez::daily
