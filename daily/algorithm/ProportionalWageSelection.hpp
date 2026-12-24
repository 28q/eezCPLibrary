#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ProportionalWageSelection.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ProportionalWageSelection.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <numeric>
#include <utility>
#include <vector>

namespace eez::daily {
namespace minimum_proportional_pay_detail {
using U = std::uint64_t;
inline void check(std::size_t n) {
    if (n > std::numeric_limits<std::uint32_t>::max())
        throw std::length_error("label or item count exceeds UINT32_MAX");
}
} // namespace minimum_proportional_pay_detail
inline std::optional<std::pair<std::uint64_t, std::uint64_t>>
minimum_proportional_pay(std::span<const std::uint32_t> q, std::span<const std::uint32_t> w,
                         std::uint32_t k) {
    using namespace minimum_proportional_pay_detail;

    check(q.size());
    check(w.size());
    if (q.size() != w.size())
        throw std::invalid_argument("different lengths");
    U total = 0, top = 0;
    std::vector<std::size_t> ord;
    for (std::size_t i = 0; i < q.size(); ++i) {
        if (!q[i])
            throw std::invalid_argument("quality must be positive");
        total += q[i];
        top = std::max<U>(top, w[i]);
        ord.push_back(i);
    }
    if (k > q.size())
        return std::nullopt;
    if (!k)
        return std::pair<U, U>{0, 1};
    if (top && total > std::numeric_limits<U>::max() / top)
        throw std::length_error("wage numerator bound");
    std::sort(ord.begin(), ord.end(), [&](auto i, auto j) {
        U a = U(w[i]) * q[j], b = U(w[j]) * q[i];
        return a != b ? a < b : i < j;
    });
    std::vector<std::uint32_t> heap;
    U sum = 0;
    std::optional<std::pair<U, U>> best;
    for (auto i : ord) {
        heap.push_back(q[i]);
        sum += q[i];
        std::push_heap(heap.begin(), heap.end());
        if (heap.size() > k) {
            std::pop_heap(heap.begin(), heap.end());
            sum -= heap.back();
            heap.pop_back();
        }
        if (heap.size() == k) {
            U n = sum * w[i], d = q[i];
            if (!best || n / d < best->first / best->second ||
                (n / d == best->first / best->second &&
                 (n % d) * best->second < (best->first % best->second) * d))
                best = std::pair{n, d};
        }
    }
    U g = std::gcd(best->first, best->second);
    best->first /= g;
    best->second /= g;
    return best;
}
} // namespace eez::daily
