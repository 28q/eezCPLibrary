#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/ModularOrder.hpp
// https://28q.github.io/eezCPLibrary/daily/math/ModularOrder.hpp.html

#include <algorithm>
#include <cstdint>
#include <limits>
#include <numeric>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

class ModularOrder {
    using U = std::uint64_t;
    U m_ = 1, phi_ = 1;
    std::vector<U> phi_factors_;
    bool cyclic_ = true;

    static U mul(U a, U b, U m) {
        if (!a || b <= std::numeric_limits<U>::max() / a) return a * b % m;
        const auto add = [m](U x, U y) { return x < m - y ? x + y : x - (m - y); };
        U r = 0;
        for (; b; b >>= 1, a = add(a, a)) if (b & 1) r = add(r, a);
        return r;
    }

    U power(U a, U k) const {
        U r = 1 % m_;
        for (; k; k >>= 1, a = mul(a, a, m_)) if (k & 1) r = mul(r, a, m_);
        return r;
    }

    static std::vector<U> trial(U n) {
        std::vector<U> f;
        for (U p = 2; p <= n / p; ++p) if (n % p == 0) {
            f.push_back(p);
            do { n /= p; } while (n % p == 0);
        }
        if (n > 1) f.push_back(n);
        return f;
    }

    static void normalize(std::vector<U>& f, U n) {
        std::sort(f.begin(), f.end());
        f.erase(std::unique(f.begin(), f.end()), f.end());
        for (const auto p : f) {
            if (p < 2 || n % p) throw std::invalid_argument("invalid factor list");
            do { n /= p; } while (n % p == 0);
        }
        if (n != 1) throw std::invalid_argument("incomplete factor list");
    }

    void setup(std::vector<U> f) {
        if (!m_) throw std::invalid_argument("zero modulus");
        normalize(f, m_);
        phi_ = m_;
        for (U p : f) phi_ -= phi_ / p;
        cyclic_ = m_ <= 2 || m_ == 4
               || (f.size() == 1 && f[0] != 2)
               || (f.size() == 2 && f[0] == 2 && m_ % 4 == 2);
    }

public:
    // Trial division; this overload covers the standard 32-bit use case.
    explicit ModularOrder(U modulus) : m_(modulus) {
        if (m_ > std::numeric_limits<std::uint32_t>::max())
            throw std::invalid_argument("supply factors for a modulus larger than uint32_t");
        setup(trial(m_));
        phi_factors_ = trial(phi_);
    }

    // Lists must consist of primes and may contain repetitions.
    ModularOrder(U modulus, std::vector<U> factors, std::vector<U> phi_factors) : m_(modulus) {
        setup(std::move(factors));
        normalize(phi_factors, phi_);
        phi_factors_ = std::move(phi_factors);
    }

    U modulus() const { return m_; }
    U totient() const { return phi_; }

    std::optional<U> order(U a) const {
        a %= m_;
        if (std::gcd(a, m_) != 1) return std::nullopt;
        U k = phi_;
        for (U p : phi_factors_)
            while (k % p == 0 && power(a, k / p) == 1) k /= p;
        return k;
    }

    std::optional<U> primitive_root() const {
        if (!cyclic_) return std::nullopt;
        if (m_ <= 2) return m_ - 1;
        for (U a = 2; a < m_; ++a) if (order(a) == phi_) return a;
        return std::nullopt;
    }
};

}  // namespace eez::daily
