#include "../daily/fps/GeometricPolynomial.hpp"
#include "../daily/convolution/ntt998.hpp"
#include <cassert>
#include <cstddef>
#include <optional>
#include <random>
#include <span>
#include <stdexcept>
#include <vector>

using namespace eez::daily;
using M = eez::daily::ntt998::mint;
using eez::daily::ntt998::convolution;

template<class T>
static std::vector<T> direct(std::span<const T> a, T x, T r, std::size_t n, const T& zero) {
    std::vector<T> result(n, zero);
    for (T& y : result) {
        for (std::size_t i = a.size(); i-- > 0;) y = y * x + a[i];
        x = x * r;
    }
    return result;
}

struct Z25 {
    unsigned x;
    explicit Z25(unsigned v) : x(v % 25) {}
    friend Z25 operator+(Z25 a, Z25 b) { return Z25(a.x + b.x); }
    friend Z25 operator-(Z25 a, Z25 b) { return Z25(a.x + 25 - b.x); }
    friend Z25 operator*(Z25 a, Z25 b) { return Z25(a.x * b.x); }
    friend bool operator==(Z25, Z25) = default;
};

int main() {
    std::mt19937 rng(61149);
    const auto inv = [](M x) -> std::optional<M> { if (x == 0) return {}; return x.inv(); };
    const auto evaluate = [&](std::span<const M> p, M a, M r, std::size_t count) {
        return geometric_evaluate<M>(p, a, r, count, 0, 1, convolution, inv);
    };
    const auto interpolate = [&](std::span<const M> v, M a, M r) {
        return geometric_interpolate<M>(v, a, r, 0, 1, convolution, inv);
    };
    for (int t = 0; t < 1700; ++t) {
        const std::size_t n = rng() % 190, m = rng() % 260;
        const M a = t % 5 ? M(rng()) : M(0);
        const M r = t % 8 < 2 ? M(t % 8) : M(rng());
        std::vector<M> f(n);
        for (M& x : f) x = rng();
        assert(evaluate(f, a, r, m) == direct<M>(f, a, r, m, 0));
        const M first = 1 + rng() % (ntt998::mod - 1);
        const auto y = direct<M>(f, first, 3, n, 0);
        assert(interpolate(y, first, 3) == f);
    }
    for (std::size_t n : {1, 2, 4, 7, 8, 14, 16, 17, 28, 34, 119, 224, 476, 512}) {
        const M r = M(3).pow((ntt998::mod - 1) / n);
        assert(r.pow(n) == 1);
        std::vector<M> f(n);
        for (M& x : f) x = rng();
        assert(interpolate(direct<M>(f, 13, r, n, 0), 13, r) == f);
    }
    assert(interpolate(std::vector<M>{7, 2}, 5, 0) == (std::vector<M>{2, 1}));
    assert(interpolate(std::vector<M>{8}, 0, 0) == std::vector<M>{8});
    int calls = 0;
    const auto z_inv = [&](Z25 x) -> std::optional<Z25> {
        ++calls;
        for (unsigned j = 1; j < 25; ++j) if (x.x * j % 25 == 1) return Z25(j);
        return {};
    };
    const auto z_conv = [](std::span<const Z25> a, std::span<const Z25> b) {
        std::vector<Z25> c(a.size() + b.size() - 1, Z25(0));
        for (std::size_t i = 0; i < a.size(); ++i)
            for (std::size_t j = 0; j < b.size(); ++j) c[i+j] = c[i+j] + a[i] * b[j];
        return c;
    };
    const auto z_eval = [&](std::span<const Z25> f, Z25 a, Z25 r, std::size_t count) {
        return geometric_evaluate<Z25>(f, a, r, count, Z25(0), Z25(1), z_conv, z_inv);
    };
    const auto z_interp = [&](std::span<const Z25> y, Z25 a, Z25 r) {
        return geometric_interpolate<Z25>(y, a, r, Z25(0), Z25(1), z_conv, z_inv);
    };
    for (int t = 0; t < 550; ++t) {
        const std::size_t n = 1 + rng() % 4;
        std::vector<Z25> f(n, Z25(0));
        for (auto& x : f) x = Z25(rng());
        const Z25 a(3), r(2);
        const auto y = direct<Z25>(f, a, r, n, Z25(0));
        assert(z_eval(f, a, r, n) == y);
        assert(z_interp(y, a, r) == f);
    }
    const std::vector<Z25> f{Z25(2), Z25(3), Z25(5)};
    const int before = calls;
    assert(z_eval(f, Z25(0), Z25(5), 100) == std::vector<Z25>(100, Z25(2)));
    assert(z_eval(f, Z25(3), Z25(0), 7) == direct<Z25>(f, Z25(3), Z25(0), 7, Z25(0)));
    assert(z_eval(f, Z25(3), Z25(1), 8) == direct<Z25>(f, Z25(3), Z25(1), 8, Z25(0)));
    assert(z_eval(f, Z25(3), Z25(5), 1) == direct<Z25>(f, Z25(3), Z25(5), 1, Z25(0)));
    assert(calls == before);
    for (unsigned r : {0, 1, 5, 6}) {
        bool threw = false;
        try { (void)z_interp(f, Z25(1), Z25(r)); } catch (const std::invalid_argument&) { threw = true; }
        assert(threw);
    }
    bool threw = false;
    try { (void)z_eval(f, Z25(1), Z25(5), 7); } catch (const std::invalid_argument&) { threw = true; }
    assert(threw);
    threw = false;
    try {
        (void)geometric_evaluate<M>(std::vector<M>{1, 2}, 1, 2, 2, 0, 1,
            [](std::span<const M>, std::span<const M>) { return std::vector<M>{}; }, inv);
    } catch (const std::invalid_argument&) { threw = true; }
    assert(threw);
}
