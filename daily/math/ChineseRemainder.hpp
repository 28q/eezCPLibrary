#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/ChineseRemainder.hpp
// https://28q.github.io/eezCPLibrary/daily/math/ChineseRemainder.hpp.html

#include "ExtendedGcd.hpp"
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>

namespace eez::daily {

struct Congruence64 {
    std::int64_t residue, modulus;
};
struct CRT64Result {
    enum class Status { ok, inconsistent, overflow };
    Status status;
    Congruence64 value{};
};

namespace crt64_detail {
inline std::int64_t norm(std::int64_t x, std::int64_t m) {
    x %= m;
    return x < 0 ? x + m : x;
}
inline std::int64_t mul(std::int64_t a, std::int64_t b, std::int64_t m) {
    auto add = [m](std::int64_t x, std::int64_t y) {
        return x < m - y ? x + y : x - (m - y);
    };
    std::int64_t r = 0;
    for (; b; b >>= 1, a = add(a, a)) if (b & 1) r = add(r, a);
    return r;
}
}  // namespace crt64_detail

inline CRT64Result chinese_remainder(Congruence64 a, Congruence64 b) {
    using S = CRT64Result::Status;
    using crt64_detail::norm;
    if (a.modulus <= 0 || b.modulus <= 0) throw std::invalid_argument("nonpositive modulus");
    a.residue = norm(a.residue, a.modulus);
    b.residue = norm(b.residue, b.modulus);
    const auto [g, u, v] = extended_gcd(a.modulus, b.modulus);
    const auto d = b.residue - a.residue;
    if (d % g) return {S::inconsistent};
    const auto q = b.modulus / g;
    if (a.modulus > std::numeric_limits<std::int64_t>::max() / q) return {S::overflow};
    const auto k = crt64_detail::mul(norm(u, q), norm(d / g, q), q);
    return {S::ok, {a.residue + a.modulus * k, a.modulus * q}};
}

inline CRT64Result chinese_remainder(std::span<const Congruence64> constraints) {
    CRT64Result r{CRT64Result::Status::ok, {0, 1}};
    for (auto c : constraints) {
        r = chinese_remainder(r.value, c);
        if (r.status != CRT64Result::Status::ok) break;
    }
    return r;
}

inline CRT64Result linear_congruence(std::int64_t a, std::int64_t b, std::int64_t m) {
    using S = CRT64Result::Status;
    using crt64_detail::norm;
    if (m <= 0) throw std::invalid_argument("nonpositive modulus");
    a = norm(a, m);
    b = norm(b, m);
    const auto [g, u, v] = extended_gcd(a, m);
    if (b % g) return {S::inconsistent};
    m /= g;
    return {S::ok, {crt64_detail::mul(norm(u, m), b / g, m), m}};
}

}  // namespace eez::daily
