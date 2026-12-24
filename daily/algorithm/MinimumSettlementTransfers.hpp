#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MinimumSettlementTransfers.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/MinimumSettlementTransfers.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>
#include <bit>
namespace eez::daily {
struct SettlementTransfer {
    int from, to;
    std::uint32_t amount;
};
// Transfer any positive amount from one nonnegative account to another; minimize transfer count.
inline std::optional<std::vector<SettlementTransfer>>
minimum_settlement_transfers(std::span<const std::uint32_t> p, std::span<const std::uint32_t> q) {
    using namespace transport_detail;
    check(p.size() == q.size());
    const int n = size(p.size());
    using I = std::int64_t;
    std::vector<I> d;
    std::vector<int> ids;
    I total = 0;
    for (int i = 0; i < n; ++i)
        if (p[i] != q[i]) {
            d.push_back(I(p[i]) - q[i]);
            ids.push_back(i);
            total += d.back();
        }
    if (total)
        return std::nullopt;
    if (d.size() > 20)
        throw std::length_error("settlement: more than 20 nonzero balances");
    unsigned bound = 1U << d.size();
    std::vector<I> sum(bound);
    std::vector<unsigned char> dp(bound), pick(bound);
    for (unsigned s = 1; s < bound; ++s) {
        unsigned low = s & -s;
        sum[s] = sum[s - low] + d[std::countr_zero(low)];
        int best = -1;
        for (unsigned v = s; v; v &= v - 1) {
            int j = std::countr_zero(v);
            int score = dp[s ^ (1U << j)];
            if (score > best) {
                best = score;
                pick[s] = static_cast<unsigned char>(j);
            }
        }
        dp[s] = static_cast<unsigned char>(best + (sum[s] == 0));
    }
    std::vector<int> order;
    for (unsigned s = bound - 1; s;) {
        int i = pick[s];
        order.push_back(i);
        s ^= 1U << i;
    }
    std::reverse(order.begin(), order.end());
    std::vector<int> pos, neg;
    std::vector<SettlementTransfer> ans;
    I bal = 0;
    for (int v : order) {
        bal += d[v];
        (d[v] > 0 ? pos : neg).push_back(v);
        if (bal)
            continue;
        while (!pos.empty()) {
            int a = pos.back(), b = neg.back();
            I x = std::min(d[a], -d[b]);
            ans.push_back({ids[a], ids[b], static_cast<std::uint32_t>(x)});
            d[a] -= x;
            d[b] += x;
            if (!d[a])
                pos.pop_back();
            if (!d[b])
                neg.pop_back();
        }
    }
    return ans;
}
} // namespace eez::daily
