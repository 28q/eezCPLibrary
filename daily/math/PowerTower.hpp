#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/PowerTower.hpp
// https://28q.github.io/eezCPLibrary/daily/math/PowerTower.hpp.html
#include "Factor64.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {

class PowerTowerModulus {
    using U = std::uint64_t;
    std::vector<U> chain_;

public:
    explicit PowerTowerModulus(U modulus) {
        if (!modulus) throw std::invalid_argument("power tower modulus must be positive");
        chain_.push_back(modulus);
        while (modulus > 1) {
            U phi = modulus, last = 0;
            for (U p : factorize_64(modulus))
                if (p != last) { phi -= phi / p; last = p; }
            chain_.push_back(phi);
            modulus = phi;
        }
    }

    U modulus() const { return chain_.front(); }
    std::span<const U> totient_chain() const { return chain_; }
};

namespace power_tower_detail {
using U = std::uint64_t;
using W = __uint128_t;

// Only recurse to the exponent threshold necessary to saturate at cap.
template<class Base, class IsZero>
U capped(U l, U r, U cap, const Base& base, const IsZero& is_zero) {
    if (!cap) return 0;
    if (l == r) return 1;
    if (cap == 1 || base(l) <= 1) return is_zero(l, r) ? 0 : 1;
    const U b = base(l);
    U threshold = 0, product = 1;
    while (product < cap) {
        ++threshold;
        if (product > (cap - 1) / b) break;
        product *= b;
    }
    U exponent = capped(l + 1, r, threshold, base, is_zero);
    if (exponent == threshold) return cap;
    product = 1;
    for (; exponent; --exponent) product *= b;
    return product;
}

inline U power(U b, W e, U m) {
    U result = 1;
    for (b %= m; e; e >>= 1, b = static_cast<U>(W(b) * b % m))
        if (e & 1) result = static_cast<U>(W(result) * b % m);
    return result;
}

template<class Base, class IsZero>
U mod(U l, U r, std::span<const U> chain, const Base& base, const IsZero& is_zero) {
    const U m = chain.front();
    if (m == 1) return 0;
    if (l == r) return 1;
    const U b = base(l);
    if (b <= 1) return is_zero(l, r) ? 0 : 1;
    if (l + 1 == r) return b % m;
    const auto rest = chain.subspan(1);
    const U phi = rest.front();
    W e = mod(l + 1, r, rest, base, is_zero);
    // Preserve the exact small exponent, or lift the residue into [phi, 2*phi).
    if (capped(l + 1, r, phi, base, is_zero) == phi) e += phi;
    return power(b, e, m);
}

struct Repeated {
    U value;
    U operator()(U) const { return value; }
    bool zero(U l, U r) const { return value == 0 && (r - l) % 2; }
};
} // namespace power_tower_detail

class PowerTowerIndex {
    using U = std::uint64_t;
    using Size = std::size_t;
    std::vector<U> bases_;
    std::vector<Size> nonzero_;

    void check(Size l, Size r) const {
        if (l > r || r > bases_.size()) throw std::out_of_range("power tower range outside index");
    }
    auto base() const { return [this](U i) { return bases_[i]; }; }
    auto is_zero() const {
        return [this](U l, U r) { return (std::min<U>(r, nonzero_[l]) - l) % 2 != 0; };
    }

public:
    explicit PowerTowerIndex(std::span<const U> bases) : bases_(bases.begin(), bases.end()) {
        nonzero_.resize(bases_.size() + 1);
        nonzero_.back() = bases_.size();
        for (Size i = bases_.size(); i-- > 0;)
            nonzero_[i] = bases_[i] ? i : nonzero_[i + 1];
    }

    U mod(Size l, Size r, const PowerTowerModulus& plan) const {
        check(l, r);
        return power_tower_detail::mod(l, r, plan.totient_chain(), base(), is_zero());
    }

    U capped(Size l, Size r, U cap) const {
        check(l, r);
        return power_tower_detail::capped(l, r, cap, base(), is_zero());
    }
};

inline std::uint64_t tetration_mod(std::uint64_t base, std::uint64_t height,
                                  const PowerTowerModulus& plan) {
    const power_tower_detail::Repeated repeated{base};
    return power_tower_detail::mod(0, height, plan.totient_chain(), repeated,
                                   [&](auto l, auto r) { return repeated.zero(l, r); });
}

inline std::uint64_t tetration_capped(std::uint64_t base, std::uint64_t height, std::uint64_t cap) {
    const power_tower_detail::Repeated repeated{base};
    return power_tower_detail::capped(0, height, cap, repeated,
                                      [&](auto l, auto r) { return repeated.zero(l, r); });
}
} // namespace eez::daily
