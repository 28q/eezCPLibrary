#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/QuadraticExtension.hpp
// https://28q.github.io/eezCPLibrary/daily/math/QuadraticExtension.hpp.html

#include <cstdint>
#include <optional>
#include <stdexcept>

namespace eez::daily {

// a + b*u, with u^2 = D. F is an exact field; integers are embedded via F(D).
// For odd characteristic this is a field iff D is a nonsquare in F.
template<class F, std::int64_t D>
struct QuadraticExtension {
    F a, b;
    constexpr QuadraticExtension(F a = F(0), F b = F(0)) : a(a), b(b) {}
    static constexpr QuadraticExtension generator() { return {F(0), F(1)}; }

    friend constexpr bool operator==(const QuadraticExtension&, const QuadraticExtension&) = default;
    constexpr QuadraticExtension operator-() const { return {F(0)-a, F(0)-b}; }
    constexpr QuadraticExtension conjugate() const { return {a, F(0)-b}; }
    constexpr F trace() const { return a+a; }
    constexpr F norm() const { return a*a - F(D)*(b*b); }
    constexpr QuadraticExtension square() const { return {a*a + F(D)*(b*b), (a+a)*b}; }

    friend constexpr QuadraticExtension operator+(QuadraticExtension x, QuadraticExtension y) {
        return {x.a+y.a, x.b+y.b};
    }
    friend constexpr QuadraticExtension operator-(QuadraticExtension x, QuadraticExtension y) {
        return {x.a-y.a, x.b-y.b};
    }
    friend constexpr QuadraticExtension operator*(QuadraticExtension x, QuadraticExtension y) {
        return {x.a*y.a + F(D)*(x.b*y.b), x.a*y.b + x.b*y.a};
    }
    constexpr QuadraticExtension& operator+=(QuadraticExtension y) { return *this = *this+y; }
    constexpr QuadraticExtension& operator-=(QuadraticExtension y) { return *this = *this-y; }
    constexpr QuadraticExtension& operator*=(QuadraticExtension y) { return *this = *this*y; }
    constexpr QuadraticExtension pow(std::uint64_t e) const {
        QuadraticExtension x=*this, r(F(1));
        while (e) {
            if (e & 1) r *= x;
            e >>= 1;
            if (e) x = x.square();
        }
        return r;
    }
    std::optional<QuadraticExtension> try_inverse() const {
        const F n = norm();
        if (n == F(0)) return std::nullopt;
        const F t = F(1)/n;
        return QuadraticExtension{a*t, (F(0)-b)*t};
    }
    friend QuadraticExtension operator/(QuadraticExtension x, QuadraticExtension y) {
        auto z = y.try_inverse();
        if (!z) throw std::domain_error("noninvertible quadratic element");
        return x * *z;
    }
    QuadraticExtension& operator/=(QuadraticExtension y) { return *this = *this/y; }
};
}  // namespace eez::daily
