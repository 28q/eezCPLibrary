#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/AffineFloorMoments.hpp
// https://28q.github.io/eezCPLibrary/daily/math/AffineFloorMoments.hpp.html
// First and quadratic moments of an affine floor sequence modulo any positive modulus.

#include <cstdint>
#include <stdexcept>
#include <utility>

namespace eez::daily {

struct AffineFloorMoments {
    std::uint64_t sum, index_weighted, binomial, squares;
};

namespace affine_floor_moments_detail {
using U = std::uint64_t;
using W = __int128_t;
using UW = __uint128_t;

class Solver {
    struct Three { U sum, weighted, binomial; };
    U mod;

    U reduce(W x) const {
        x %= W(mod);
        return U(x < 0 ? x + mod : x);
    }
    U add(U x, U y) const { return U((UW(x) + y) % mod); }
    U sub(U x, U y) const { return x >= y ? x-y : mod-(y-x); }
    U mul(U x, U y) const { return U(UW(x)*y % mod); }

    U choose2(W x) const {
        W y = x - 1;
        if (x % 2 == 0) x /= 2;
        else y /= 2;
        return mul(reduce(x), reduce(y));
    }
    U choose3(U n) const {
        if (n < 3) return 0;
        U x = n, y = n-1, z = n-2;
        if (x % 2 == 0) x /= 2;
        else if (y % 2 == 0) y /= 2;
        else z /= 2;
        if (x % 3 == 0) x /= 3;
        else if (y % 3 == 0) y /= 3;
        else z /= 3;
        return mul(mul(x % mod, y % mod), z % mod);
    }

    static std::pair<W,U> normalize(W x, U m) {
        W q = x / W(m), r = x % W(m);
        if (r < 0) { --q; r += m; }
        return {q, U(r)};
    }

    Three recurse(U n, U m, W a, W b) const {
        const auto [A, ar] = normalize(a, m);
        const auto [B, br] = normalize(b, m);
        const U h = U((UW(ar)*(n-1)+br) / m);
        const U nn = n % mod, n2 = choose2(n);
        Three z{};
        if (h != 0) {
            // The j-th positive layer first appears at t_j.
            const Three t = recurse(h, ar, m, W(m)-br+ar-1);
            z.sum = sub(mul(nn, h % mod), t.sum);
            z.weighted = sub(mul(n2, h % mod), t.binomial);
            z.binomial = sub(mul(nn, choose2(h)), t.weighted);
        }

        if (A == 0 && B == 0) return z;
        const U qa = reduce(A), qb = reduce(B), n3 = choose3(n);
        const U s = add(z.sum, add(mul(qa,n2),mul(qb,nn)));
        const U g = add(z.weighted, add(mul(qa,add(add(n3,n3),n2)),mul(qb,n2)));
        U c = add(z.binomial, add(mul(qa,z.weighted),mul(qb,z.sum)));
        c = add(c, mul(mul(qa,qa),n3));
        c = add(c, mul(add(choose2(A),mul(qa,qb)),n2));
        c = add(c, mul(nn,choose2(B)));
        return {s,g,c};
    }

public:
    explicit Solver(U mod_) : mod(mod_) {}
    AffineFloorMoments run(U n, U m, W a, W b) const {
        const Three z = recurse(n, m, a, b);
        return {z.sum,z.weighted,z.binomial,add(add(z.binomial,z.binomial),z.sum)};
    }
};
} // namespace affine_floor_moments_detail

inline AffineFloorMoments affine_floor_moments(std::uint64_t n, std::uint64_t m,
                                               std::int64_t a, std::int64_t b,
                                               std::uint64_t modulus) {
    if (m == 0 || modulus == 0) throw std::invalid_argument("zero floor moment modulus");
    if (n == 0 || modulus == 1) return {};
    return affine_floor_moments_detail::Solver(modulus).run(n,m,a,b);
}

} // namespace eez::daily
