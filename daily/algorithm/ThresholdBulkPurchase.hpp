#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThresholdBulkPurchase.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ThresholdBulkPurchase.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
namespace minimum_threshold_purchase_cost_detail {
using U = std::uint64_t;
inline void check(std::size_t n) {
    if (n > std::numeric_limits<std::uint32_t>::max())
        throw std::length_error("label or item count exceeds UINT32_MAX");
}
} // namespace minimum_threshold_purchase_cost_detail
inline std::uint64_t minimum_threshold_purchase_cost(std::span<const std::uint32_t> q,
                                                     std::span<const std::uint32_t> b) {
    using namespace minimum_threshold_purchase_cost_detail;

    check(q.size());
    check(b.size());
    if (q.size() != b.size())
        throw std::invalid_argument("length mismatch");
    std::vector<std::pair<U, U>> a;
    U total = 0;
    for (std::size_t i = 0; i < q.size(); ++i)
        if (q[i]) {
            a.emplace_back(b[i], q[i]);
            total += q[i];
        }
    std::sort(a.begin(), a.end());
    std::size_t l = 0, r = a.size();
    U got = 0, extra = 0;
    while (l < r) {
        if (got >= a[l].first) {
            got += a[l++].second;
            continue;
        }
        U take = std::min(a[l].first - got, a[r - 1].second);
        got += take;
        extra += take;
        a[r - 1].second -= take;
        if (!a[r - 1].second)
            --r;
    }
    if (extra > std::numeric_limits<U>::max() - total)
        throw std::overflow_error("cost overflow");
    return total + extra;
}
} // namespace eez::daily
