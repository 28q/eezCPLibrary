#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/ModularPowerOrbit.hpp
// https://28q.github.io/eezCPLibrary/daily/math/ModularPowerOrbit.hpp.html
#include "Factor64.hpp"
#include <algorithm>
#include <cstdint>
#include <numeric>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

class ModularPowerOrbit {
    using U = std::uint64_t;
    using W = __uint128_t;
    U modulus_, unit_modulus_, unit_order_ = 1;
    U width_ = 1, start_inverse_ = 0, giant_ = 0;
    std::vector<U> prefix_;
    std::vector<std::pair<U, U>> babies_;

    static U mul(U a, U b, U m) { return static_cast<U>(W(a) * b % m); }
    static U power(U a, U n, U m) {
        U r = 1;
        for (; n; n >>= 1, a = mul(a, a, m))
            if (n & 1) r = mul(r, a, m);
        return r;
    }
    static U ceil_sqrt(U n) {
        U l = 0, r = U(1) << 32;
        while (r - l > 1) {
            const U mid = l + (r - l) / 2;
            if (W(mid) * mid >= n) r = mid;
            else l = mid;
        }
        return r;
    }

public:
    struct Occurrences { U first, period; };

    // The baby table uses at most max_babies entries.
    explicit ModularPowerOrbit(U base, U modulus, U max_babies = 1'000'000)
        : modulus_(modulus), unit_modulus_(modulus) {
        if (!modulus_ || !max_babies) throw std::invalid_argument("zero modulus or baby table budget");
        base %= modulus_;
        U actual = 1 % modulus_;
        for (U g = std::gcd(base, unit_modulus_); g > 1; g = std::gcd(base, unit_modulus_)) {
            prefix_.push_back(actual);
            actual = mul(actual, base, modulus_);
            unit_modulus_ /= g;
        }
        if (unit_modulus_ == 1) return;
        base %= unit_modulus_;

        // Unit order divides phi. Keep only the necessary prime powers.
        unit_order_ = unit_modulus_;
        U last = 0;
        for (U p : factorize_64(unit_modulus_))
            if (p != last) { unit_order_ -= unit_order_ / p; last = p; }
        for (U p : factorize_64(unit_order_))
            if (unit_order_ % p == 0 && power(base, unit_order_ / p, unit_modulus_) == 1)
                unit_order_ /= p;

        const U t = preperiod() % unit_order_;
        start_inverse_ = power(base, t ? unit_order_ - t : 0, unit_modulus_);
        width_ = std::min(ceil_sqrt(unit_order_), max_babies);
        if (width_ > babies_.max_size()) throw std::length_error("baby table too large");
        U r = 1;
        babies_.reserve(width_);
        for (U j = 0; j < width_; ++j) {
            babies_.emplace_back(r, j);
            r = mul(r, base, unit_modulus_);
        }
        std::sort(babies_.begin(), babies_.end());
        giant_ = power(base, unit_order_ - width_, unit_modulus_);
    }

    U preperiod() const { return prefix_.size(); }
    U period() const { return unit_order_; }

    std::optional<Occurrences> occurrences(U residue) const {
        residue %= modulus_;
        for (U i = 0; i < preperiod(); ++i)
            if (prefix_[i] == residue) return Occurrences{i, 0};
        if (residue % (modulus_ / unit_modulus_) != 0) return std::nullopt;
        if (unit_modulus_ == 1) return Occurrences{preperiod(), 1};
        if (std::gcd(residue, unit_modulus_) != 1) return std::nullopt;
        U x = mul(residue % unit_modulus_, start_inverse_, unit_modulus_);
        for (U i = 0;; i += width_) {
            const auto it = std::lower_bound(babies_.begin(), babies_.end(), std::pair<U, U>{x, 0});
            if (it != babies_.end() && it->first == x && it->second < unit_order_ - i)
                return Occurrences{preperiod() + i + it->second, unit_order_};
            if (unit_order_ - i <= width_) break;
            x = mul(x, giant_, unit_modulus_);
        }
        return std::nullopt;
    }
};

} // namespace eez::daily
