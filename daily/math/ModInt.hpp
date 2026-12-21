#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/ModInt.hpp
// https://28q.github.io/eezCPLibrary/daily/math/ModInt.hpp.html

#include "ExtendedGcd.hpp"
#include <concepts>
#include <cstdint>
#include <istream>
#include <ostream>
#include <stdexcept>

namespace eez::daily {

template<std::uint32_t P>
class ModInt {
    static_assert(P >= 2);
    std::uint32_t v_ = 0;

public:
    constexpr ModInt() = default;
    template<std::integral I>
    constexpr ModInt(I x) {
        if constexpr (std::signed_integral<I>) {
            auto r = static_cast<std::int64_t>(x) % static_cast<std::int64_t>(P);
            v_ = static_cast<std::uint32_t>(r < 0 ? r + P : r);
        } else {
            v_ = static_cast<std::uint64_t>(x) % P;
        }
    }
    static constexpr std::uint32_t modulus() { return P; }
    constexpr std::uint32_t value() const { return v_; }
    constexpr ModInt& operator+=(ModInt b) {
        const auto s = std::uint64_t(v_) + b.v_;
        v_ = static_cast<std::uint32_t>(s < P ? s : s - P);
        return *this;
    }
    constexpr ModInt& operator-=(ModInt b) {
        v_ = v_ >= b.v_ ? v_ - b.v_ : P - (b.v_ - v_);
        return *this;
    }
    constexpr ModInt& operator*=(ModInt b) {
        v_ = static_cast<std::uint32_t>(std::uint64_t(v_) * b.v_ % P);
        return *this;
    }
    constexpr ModInt pow(std::uint64_t k) const {
        ModInt a = *this, r = 1;
        for (; k; k >>= 1, a *= a) if (k & 1) r *= a;
        return r;
    }
    ModInt inv() const {
        auto r = modular_inverse(v_, P);
        if (!r) throw std::domain_error("noninvertible residue");
        return *r;
    }
    ModInt& operator/=(ModInt b) { return *this *= b.inv(); }
    constexpr ModInt operator-() const { return ModInt{} - *this; }

    friend constexpr bool operator==(ModInt, ModInt) = default;
    friend constexpr ModInt operator+(ModInt a, ModInt b) { return a += b; }
    friend constexpr ModInt operator-(ModInt a, ModInt b) { return a -= b; }
    friend constexpr ModInt operator*(ModInt a, ModInt b) { return a *= b; }
    friend ModInt operator/(ModInt a, ModInt b) { return a /= b; }
    friend std::ostream& operator<<(std::ostream& out, ModInt a) { return out << a.v_; }
    friend std::istream& operator>>(std::istream& in, ModInt& a) {
        std::int64_t x;
        if (in >> x) a = x;
        return in;
    }
};

}  // namespace eez::daily
