#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/PrimeSieve.hpp
// https://28q.github.io/eezCPLibrary/daily/math/PrimeSieve.hpp.html

#include <cassert>
#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

class PrimeSieve {
    std::vector<std::uint32_t> least_, primes_;

public:
    explicit PrimeSieve(std::uint32_t n) {
        if (n >= least_.max_size()) throw std::length_error("prime sieve too large");
        least_.resize(std::size_t(n) + 1);
        if (n >= 1) least_[1] = 1;
        for (std::uint64_t i = 2; i <= n; ++i) {
            const auto x = static_cast<std::uint32_t>(i);
            if (!least_[x]) {
                least_[x] = x;
                primes_.push_back(x);
            }
            for (auto p : primes_) {
                const std::uint64_t y = i * p;
                if (y > n) break;
                least_[y] = p;
                if (p == least_[x]) break;
            }
        }
    }

    std::uint32_t limit() const { return static_cast<std::uint32_t>(least_.size() - 1); }
    const std::vector<std::uint32_t>& primes() const { return primes_; }
    std::uint32_t least_factor(std::uint32_t x) const {
        assert(x <= limit());
        return least_[x];
    }
    bool is_prime(std::uint32_t x) const { return x >= 2 && least_factor(x) == x; }

    std::vector<std::pair<std::uint32_t, int>> factorize(std::uint32_t x) const {
        assert(1 <= x && x <= limit());
        std::vector<std::pair<std::uint32_t, int>> result;
        while (x > 1) {
            const auto p = least_[x];
            if (result.empty() || result.back().first != p) result.emplace_back(p, 0);
            ++result.back().second;
            x /= p;
        }
        return result;
    }

    std::vector<std::uint32_t> totients() const {
        std::vector<std::uint32_t> phi(least_.size());
        if (limit() >= 1) phi[1] = 1;
        for (std::size_t x = 2; x < phi.size(); ++x) {
            const auto p = least_[x];
            const auto q = x / p;
            phi[x] = phi[q] * (least_[q] == p ? p : p - 1);
        }
        return phi;
    }

    std::vector<int> mobius() const {
        std::vector<int> mu(least_.size());
        if (limit() >= 1) mu[1] = 1;
        for (std::size_t x = 2; x < mu.size(); ++x) {
            const auto p = least_[x];
            const auto q = x / p;
            mu[x] = least_[q] == p ? 0 : -mu[q];
        }
        return mu;
    }
};

}  // namespace eez::daily
