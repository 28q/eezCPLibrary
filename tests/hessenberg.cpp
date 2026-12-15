#include "../daily/linear-algebra/Hessenberg.hpp"
#include <bit>
#include <cassert>
#include <cstddef>
#include <iostream>
#include <limits>
#include <random>
#include <stdexcept>
#include <vector>

using namespace eez::daily;

template<int MOD>
struct Z {
    int x;
    explicit Z(int v) : x((v % MOD + MOD) % MOD) {}
    friend bool operator==(Z, Z) = default;
    friend Z operator+(Z a, Z b) { return Z(a.x + b.x); }
    friend Z operator-(Z a, Z b) { return Z(a.x - b.x); }
    friend Z operator*(Z a, Z b) { return Z(a.x * b.x); }
    Z inv() const {
        for (int j = 1; j < MOD; ++j) if (x * j % MOD == 1) return Z(j);
        throw std::domain_error("not a unit");
    }
};

template<class T>
static std::vector<T> determinant_coeffs(std::size_t n, const std::vector<T>& a) {
    const unsigned m = 1U << n;
    std::vector<std::vector<T>> dp(m, std::vector<T>(n + 1, T(0)));
    dp[0][0] = T(1);
    for (unsigned s = 0; s + 1 < m; ++s) {
        const std::size_t row = std::popcount(s);
        for (std::size_t j = 0; j < n; ++j) {
            if ((s >> j) & 1) continue;
            const T sign(std::popcount(s >> (j + 1)) % 2 ? -1 : 1);
            const T constant = T(0) - sign * a[row * n + j];
            auto& d = dp[s | (1U << j)];
            for (std::size_t k = 0; k <= row; ++k) {
                d[k] = d[k] + constant * dp[s][k];
                if (j == row) d[k+1] = d[k+1] + sign * dp[s][k];
            }
        }
    }
    return dp.back();
}

static std::size_t coefficients, similarity_cells;
template<int Mod>
static void field(std::mt19937& rng) {
    using M = Z<Mod>;
    for (int t = 0; t < 900; ++t) {
        const std::size_t n = rng() % 9;
        std::vector<M> a(n*n, M(0));
        for (std::size_t i = 0; i < n; ++i)
            for (std::size_t j = 0; j < n; ++j) {
                // Also cover reducible matrices and basis-changing pivot swaps.
                if (t % 6 == 0 && i == j + 1) continue;
                if (t % 7 == 0 && i >= n/2 && j < n/2) continue;
                a[i*n+j] = M(rng() % Mod);
            }
        const auto inv = [](M x) { return x.inv(); };
        const auto h = upper_hessenberg<M>(n, a, M(0), M(1), inv, true);
        assert(h.basis);
        const auto p = hessenberg_characteristic_polynomial<M>(n, h.matrix, M(0), M(1));
        const auto expected = determinant_coeffs(n, a);
        assert(p == expected);
        if (t % 6 == 0) assert(characteristic_polynomial<M>(n, a, M(0), M(1), inv) == expected);
        coefficients += p.size();
        const auto& q = *h.basis;
        assert(!(determinant_coeffs(n, q)[0] == M(0)));
        for (std::size_t i = 0; i < n; ++i)
            for (std::size_t j = 0; j < n; ++j) {
                M l(0), r(0);
                for (std::size_t k = 0; k < n; ++k) {
                    l = l + a[i*n+k] * q[k*n+j];
                    r = r + q[i*n+k] * h.matrix[k*n+j];
                }
                assert(l == r);
                ++similarity_cells;
            }
    }
}

template<int Mod>
static void ring(std::mt19937& rng) {
    using M = Z<Mod>;
    for (int t = 0; t < 360; ++t) {
        const std::size_t n = rng() % 9;
        std::vector<M> a(n*n, M(0));
        for (std::size_t i = 0; i < n; ++i)
            for (std::size_t j = i ? i-1 : 0; j < n; ++j)
                a[i*n+j] = M(rng() % Mod);
        const auto p = hessenberg_characteristic_polynomial<M>(n, a, M(0), M(1));
        assert(p == determinant_coeffs(n, a));
        coefficients += p.size();
    }
}

int main() {
    std::mt19937 rng(81276);
    field<2>(rng); field<3>(rng); field<5>(rng); field<101>(rng);
    ring<4>(rng); ring<6>(rng); ring<8>(rng); ring<9>(rng); ring<15>(rng);
    using M = Z<4>;
    const std::vector<M> a{M(1),M(2),M(1), M(2),M(1),M(0), M(0),M(2),M(1)};
    assert(hessenberg_characteristic_polynomial<M>(3, a, M(0), M(1)) == determinant_coeffs(3, a));
    std::vector<M> invalid(9, M(0));
    invalid[6] = M(1);
    bool bad = false;
    try { (void)hessenberg_characteristic_polynomial<M>(3, invalid, M(0), M(1)); }
    catch (const std::invalid_argument&) { bad = true; }
    assert(bad);
    bad = false;
    try { (void)hessenberg_characteristic_polynomial<M>(std::numeric_limits<std::size_t>::max(), {}, M(0), M(1)); }
    catch (const std::invalid_argument&) { bad = true; }
    assert(bad);
    std::cout << coefficients << " determinant coefficients and " << similarity_cells << " AP=PH cells\n";
}
