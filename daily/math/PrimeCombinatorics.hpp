#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/PrimeCombinatorics.hpp
// https://28q.github.io/eezCPLibrary/daily/math/PrimeCombinatorics.hpp.html

#include <cassert>
#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <vector>

namespace eez::daily {

class PrimeCombinatorics {
    using U = std::uint32_t;
    using W = std::uint64_t;

    U p_;
    static bool is_prime(U p) {
        if (p < 2) return false;
        for (U d = 2; d <= p / d; ++d) if (p % d == 0) return false;
        return true;
    }

    U mul(U a, U b) const { return W(a) * b % p_; }
    U power(U a, U e) const {
        U r = 1;
        for (; e; e >>= 1, a = mul(a, a)) if (e & 1) r = mul(r, a);
        return r;
    }

    std::vector<U> fact_, inv_fact_;

public:
    PrimeCombinatorics(U p, U n) : p_(p) {
        if (!is_prime(p) || n >= p) throw std::invalid_argument("need prime p and limit below p");
        if (n >= fact_.max_size()) throw std::length_error("factorial table too large");
        fact_.resize(std::size_t(n) + 1);
        inv_fact_.resize(fact_.size());
        fact_[0] = 1;
        for (U i = 1; i <= n; ++i) fact_[i] = mul(fact_[i - 1], i);
        inv_fact_[n] = power(fact_[n], p_ - 2);
        for (U i = n; i; --i) inv_fact_[i - 1] = mul(inv_fact_[i], i);
    }

    U modulus() const { return p_; }
    U limit() const { return static_cast<U>(fact_.size() - 1); }
    U factorial(U n) const {
        assert(n <= limit());
        return fact_[n];
    }
    U inv_factorial(U n) const {
        assert(n <= limit());
        return inv_fact_[n];
    }
    U inverse(U n) const {
        assert(n > 0 && n <= limit());
        return mul(inv_fact_[n], fact_[n - 1]);
    }
    U choose(U n, U k) const {
        assert(n <= limit());
        return k <= n ? mul(fact_[n], mul(inv_fact_[k], inv_fact_[n - k])) : 0;
    }
    U permute(U n, U k) const {
        assert(n <= limit());
        return k <= n ? mul(fact_[n], inv_fact_[n - k]) : 0;
    }
    U multi_choose(U n, U k) const {
        if (k == 0) return 1;
        if (n == 0) return 0;
        assert(W(n) + k - 1 <= limit());
        return choose(static_cast<U>(W(n) + k - 1), k);
    }
};

}  // namespace eez::daily
