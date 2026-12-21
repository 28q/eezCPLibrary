#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/SegmentedPrimeSieve.hpp
// https://28q.github.io/eezCPLibrary/daily/math/SegmentedPrimeSieve.hpp.html

#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <vector>

namespace eez::daily {

class SegmentedPrimeSieve {
    std::uint32_t limit_;
    std::vector<std::uint32_t> primes_;

public:
    explicit SegmentedPrimeSieve(std::uint32_t root_limit) : limit_(root_limit) {
        using U = std::uint64_t;
        std::vector<bool> composite;
        if (U(limit_) >= composite.max_size()) throw std::length_error("base sieve too large");
        composite.resize(static_cast<std::size_t>(U(limit_) + 1));
        for (U p = 2; p <= limit_; ++p) {
            if (composite[p]) continue;
            primes_.push_back(static_cast<std::uint32_t>(p));
            if (p > limit_ / p) continue;
            for (U j = p * p; j <= limit_; j += p) composite[j] = true;
        }
    }

    std::uint32_t root_limit() const { return limit_; }

    std::vector<bool> flags(std::uint64_t lo, std::uint64_t hi) const {
        using U = std::uint64_t;
        if (lo > hi) return {};
        const U next = U(limit_) + 1;
        if (hi / next >= next) throw std::out_of_range("base sieve limit is too small");
        std::vector<bool> prime;
        const U delta = hi - lo;
        if (delta >= prime.max_size()) throw std::length_error("sieve interval too large");
        prime.resize(static_cast<std::size_t>(delta + 1), true);
        if (!lo) prime[0] = false;
        if (lo <= 1 && 1 <= hi) prime[1 - lo] = false;
        for (U p : primes_) {
            const U square = p * p;
            if (square > hi) break;
            const U rem = lo % p, offset = rem ? p - rem : 0;
            if (offset > delta) continue;
            U j = lo + offset;
            if (j < square) j = square;
            for (;;) {
                prime[static_cast<std::size_t>(j - lo)] = false;
                if (hi - j < p) break;
                j += p;
            }
        }
        return prime;
    }

    std::vector<std::uint64_t> primes(std::uint64_t lo, std::uint64_t hi) const {
        const auto f = flags(lo, hi);
        std::vector<std::uint64_t> out;
        for (std::size_t i = 0; i < f.size(); ++i) if (f[i]) out.push_back(lo + i);
        return out;
    }
};

}  // namespace eez::daily
