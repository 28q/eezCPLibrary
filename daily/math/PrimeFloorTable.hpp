#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/PrimeFloorTable.hpp
// https://28q.github.io/eezCPLibrary/daily/math/PrimeFloorTable.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

template<class T>
class PrimeFloorTable {
    using U = std::uint64_t;
    using Size = std::size_t;
    U n_, root_, high_;
    T zero_;
    std::vector<T> sum_;

    static U isqrt(U n) {
        U l = 0, r = U(1) << 32;
        while (r - l > 1) {
            const U mid = l + (r - l) / 2;
            if (mid <= n / mid) l = mid;
            else r = mid;
        }
        return l;
    }

public:
    // weight is completely multiplicative; prefix2(x) is sum_{2<=j<=x} weight(j).
    template<class Weight, class Prefix>
    PrimeFloorTable(U n, T zero, Weight weight, Prefix prefix2,
                    Size max_entries = 4'000'000)
        : n_(n), root_(isqrt(n)), high_(n / (root_ + 1)), zero_(std::move(zero)) {
        const U total = root_ + high_;
        if (total > max_entries || total > sum_.max_size())
            throw std::length_error("prime floor table budget exceeded");
        sum_.reserve(static_cast<Size>(total));
        for (U i = 1; i <= high_; ++i) sum_.push_back(prefix2(n_ / i));
        for (U x = root_; x; --x) sum_.push_back(x == 1 ? zero_ : prefix2(x));

        std::vector<bool> composite(static_cast<Size>(root_) + 1);
        for (U p = 2; p <= root_; ++p) {
            if (composite[p]) continue;
            const U square = p * p;
            if (square <= root_)
                for (U x = square; x <= root_; x += p) composite[x] = true;

            const T coeff = weight(p), before = sum_[total - (p - 1)];
            const U last = std::min(high_, n_ / square);
            const U high_source = std::min(last, high_ / p);
            U i = 1;
            for (; i <= high_source; ++i)
                sum_[i - 1] = sum_[i - 1] - coeff * (sum_[i * p - 1] - before);
            for (; i <= last; ++i) {
                const U v = n_ / (i * p);
                sum_[i - 1] = sum_[i - 1] - coeff * (sum_[total - v] - before);
            }
            for (U v = root_; v >= square; --v)
                sum_[total - v] = sum_[total - v] - coeff * (sum_[total - v / p] - before);
        }
    }

    Size size() const { return sum_.size(); }

    U quotient_at(Size i) const {
        if (i >= size()) throw std::out_of_range("prime floor table index outside range");
        return i < high_ ? n_ / (i + 1) : high_ + root_ - i;
    }

    T at(U v) const {
        if (!v) return zero_;
        if (v <= root_) return sum_[high_ + root_ - v];
        const U i = n_ / v;
        if (!i || i > high_ || n_ / i != v)
            throw std::out_of_range("value is not a prime floor table quotient");
        return sum_[i - 1];
    }
};

inline std::uint64_t prime_count(std::uint64_t n, std::size_t max_entries = 4'000'000) {
    using U = std::uint64_t;
    const PrimeFloorTable<U> table(
        n, 0, [](U) { return U(1); }, [](U v) { return v - 1; }, max_entries);
    return table.at(n);
}

} // namespace eez::daily
