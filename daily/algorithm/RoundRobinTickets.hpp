#pragma once
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RoundRobinTickets.hpp |
// https://28q.github.io/eezCPLibrary/daily/algorithm/RoundRobinTickets.hpp.html
#include "detail/TransportTree.hpp"
namespace eez::daily {
// All clients queue at time zero. One ticket per tick then go to the back if more are needed.
inline std::vector<std::uint64_t> round_robin_tickets(std::span<const std::uint32_t> need) {
    using namespace transport_detail;
    int n = size(need.size());
    std::vector<int> ord;
    for (int i = 0; i < n; ++i)
        if (need[i])
            ord.push_back(i);
    std::sort(ord.begin(), ord.end(), [&](int a, int b) { return need[a] < need[b]; });
    std::vector<int> bit(std::size_t(n) + 1);
    auto add = [&](std::size_t i, int v) {
        for (++i; i < bit.size(); i += i & -i)
            bit[i] += v;
    };
    auto prefix = [&](std::size_t i) {
        int s = 0;
        for (++i; i; i -= i & -i)
            s += bit[i];
        return s;
    };
    for (int i : ord)
        add(i, 1);
    std::vector<U> ans(n);
    U small = 0;
    for (std::size_t j = 0; j < ord.size();) {
        std::size_t k = j;
        auto val = need[ord[j]];
        while (k < ord.size() && need[ord[k]] == val)
            ++k;
        U before = small + U(ord.size() - j) * (val - 1);
        for (auto i = j; i < k; ++i) {
            int id = ord[i];
            ans[id] = before + prefix(id);
        }
        for (auto i = j; i < k; ++i)
            add(ord[i], -1);
        small += U(k - j) * val;
        j = k;
    }
    return ans;
}
} // namespace eez::daily
