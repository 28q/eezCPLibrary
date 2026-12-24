#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThresholdVoucherAssignment.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ThresholdVoucherAssignment.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
namespace minimum_voucher_checkout_detail {
using U = std::uint64_t;
inline void check(std::size_t n) {
    if (n > std::numeric_limits<std::uint32_t>::max())
        throw std::length_error("label or item count exceeds UINT32_MAX");
}
} // namespace minimum_voucher_checkout_detail
inline std::uint64_t minimum_voucher_checkout(std::span<const std::uint32_t> prices,
                                              std::span<const std::uint32_t> low,
                                              std::span<const std::uint32_t> discount) {
    using namespace minimum_voucher_checkout_detail;

    check(prices.size());
    check(low.size());
    check(discount.size());
    if (low.size() != discount.size())
        throw std::invalid_argument("voucher lengths differ");
    std::vector<std::pair<U, U>> v;
    for (std::size_t i = 0; i < low.size(); ++i) {
        if (discount[i] > low[i])
            throw std::invalid_argument("discount exceeds threshold");
        v.emplace_back(low[i], discount[i]);
    }
    std::sort(v.begin(), v.end());
    std::vector<std::uint32_t> a(prices.begin(), prices.end());
    std::sort(a.begin(), a.end());
    std::vector<U> heap;
    std::size_t i = 0;
    U cost = 0;
    for (U x : a) {
        while (i < v.size() && v[i].first <= x) {
            heap.push_back(v[i++].second);
            std::push_heap(heap.begin(), heap.end());
        }
        cost += x;
        if (!heap.empty()) {
            std::pop_heap(heap.begin(), heap.end());
            cost -= heap.back();
            heap.pop_back();
        }
    }
    return cost;
}
} // namespace eez::daily
