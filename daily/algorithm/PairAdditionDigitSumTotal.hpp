#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PairAdditionDigitSumTotal.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/PairAdditionDigitSumTotal.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::uint64_t pair_addition_digit_sum_total(std::span<const std::uint64_t> a, unsigned base = 10) {
    using U = std::uint64_t;
    if (base < 2 || base > 36 || a.size() > 1000000)
        throw std::invalid_argument("digit sum bounds");
    U hi = 0, ds = 0;
    for (auto v : a) {
        if (v > 1000000000000000ULL)
            throw std::out_of_range("values <=1e15");
        hi = std::max(hi, v);
        while (v) {
            ds += v % base;
            v /= base;
        }
    }
    U answer = 2 * a.size() * ds;
    std::vector<U> r;
    r.reserve(a.size());
    for (U p = base; p <= 2 * hi;) {
        r.clear();
        for (auto v : a)
            r.push_back(v % p);
        std::sort(r.begin(), r.end());
        std::size_t j = r.size();
        U carry = 0;
        for (auto x : r) {
            while (j && r[j - 1] + x >= p)
                --j;
            carry += r.size() - j;
        }
        answer -= (base - 1) * carry;
        if (p > 2 * hi / base)
            break;
        p *= base;
    }
    return answer;
}
} // namespace eez::daily
