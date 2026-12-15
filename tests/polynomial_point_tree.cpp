#include "../daily/fps/PolynomialPointTree.hpp"
#include "../daily/convolution/ntt998.hpp"
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <random>
#include <span>
#include <stdexcept>
#include <vector>

using eez::daily::PolynomialPointTree;
using M = eez::daily::ntt998::mint;
using eez::daily::ntt998::convolution;

template<class T>
T horner(std::span<const T> f, T x, T z) {
    for (std::size_t i = f.size(); i-- > 0;) z = z * x + f[i];
    return z;
}

// Not a field and deliberately not default-constructible or comparable.
struct Z8 {
    unsigned x;
    explicit Z8(unsigned v) : x(v & 7) {}
    friend Z8 operator+(Z8 a, Z8 b) { return Z8(a.x + b.x); }
    friend Z8 operator-(Z8 a, Z8 b) { return Z8(a.x - b.x); }
    friend Z8 operator*(Z8 a, Z8 b) { return Z8(a.x * b.x); }
};

int main() {
    std::mt19937 rng(828668);
    int calls = 0;
    const auto conv = [&](std::span<const M> a, std::span<const M> b) {
        ++calls;
        return convolution(a, b);
    };
    for (int it = 0; it < 1200; ++it) {
        const std::size_t n = it < 260 ? it : rng() % 190;
        std::vector<M> p(n), f(n);
        const auto offset = rng();
        for (std::size_t j = 0; j < n; ++j) { p[j] = offset + j; f[j] = rng(); }
        std::shuffle(p.begin(), p.end(), rng);
        if (!f.empty() && it % 3 == 0) f.back() = 0;
        const PolynomialPointTree tree(std::span<const M>(p), M(0), M(1), conv);
        const auto y = tree.evaluate(f);
        for (std::size_t j = 0; j < n; ++j)
            assert(y[j] == horner<M>(f, p[j], 0));
        int inverses = 0;
        const auto inverse = [&](M x) { ++inverses; return x.inv(); };
        assert(tree.interpolate(y, inverse) == f);
        assert(inverses == (n != 0));

        std::vector<M> high(it % 7 == 0 ? 2001 : rng() % 350);
        for (auto& c : high) c = rng();
        const auto high_y = tree.evaluate(high);
        for (std::size_t j = 0; j < n; ++j)
            assert(high_y[j] == horner<M>(high, p[j], 0));
        assert(tree.evaluate({}) == std::vector<M>(n, 0));
    }
    assert(calls > 0);
    {
        const std::vector<M> points(100, M(1));
        auto bad = [](std::span<const M>, std::span<const M>) { return std::vector<M>{}; };
        bool threw = false;
        try { const PolynomialPointTree tree(std::span<const M>(points), M(0), M(1), bad); }
        catch (const std::length_error&) { threw = true; }
        assert(threw);
    }

    std::vector<M> duplicate(100, 0);
    const PolynomialPointTree repeated(std::span<const M>(duplicate), M(0), M(1), conv);
    assert(repeated.evaluate(std::vector<M>{27, 48}) == std::vector<M>(100, 27));
    for (int n : {0, 99, 100}) {
        bool threw = false;
        try { (void)repeated.interpolate(std::vector<M>(n, 1), [](M x) { return x.inv(); }); }
        catch (const std::invalid_argument&) { threw = true; }
        assert(threw);
    }

    const auto composite_conv = [](std::span<const Z8> a, std::span<const Z8> b) {
        std::vector<Z8> z(a.size() + b.size() - 1, Z8(0));
        for (std::size_t i = 0; i < a.size(); ++i)
            for (std::size_t j = 0; j < b.size(); ++j)
                z[i + j] = z[i + j] + a[i] * b[j];
        return z;
    };
    for (int it = 0; it < 90; ++it) {
        std::vector<Z8> x(65 + rng() % 120, Z8(0)), f(400 + rng() % 140, Z8(0));
        for (auto& p : x) p = Z8(rng());
        for (auto& c : f) c = Z8(rng());
        const PolynomialPointTree tree(std::span<const Z8>(x), Z8(0), Z8(1), composite_conv);
        const auto y = tree.evaluate(f);
        for (std::size_t j = 0; j < x.size(); ++j)
            assert(y[j].x == horner<Z8>(f, x[j], Z8(0)).x);
    }
}
