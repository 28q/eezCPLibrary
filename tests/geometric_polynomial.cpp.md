---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/convolution/ntt998.hpp
    title: "998244353 \u306E\u7573\u307F\u8FBC\u307F\uFF08daily\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/fps/GeometricPolynomial.hpp
    title: "\u7B49\u6BD4\u6570\u5217\u4E0A\u306E\u591A\u70B9\u8A55\u4FA1\u3068\u591A\
      \u9805\u5F0F\u88DC\u9593"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/fps/GeometricPolynomial.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/fps/GeometricPolynomial.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <span>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nnamespace geometric_polynomial_detail\
    \ {\nusing Size = std::size_t;\n\ntemplate<class T, class Inverse>\nT unit(const\
    \ T& x, Inverse& inverse) {\n    const auto r = inverse(x);\n    if (!r) throw\
    \ std::invalid_argument(\"geometric polynomial needs an invertible coefficient\"\
    );\n    return *r;\n}\n\ninline Size sum_minus_one(Size a, Size b) {\n    if (a\
    \ > std::numeric_limits<Size>::max() - (b - 1))\n        throw std::length_error(\"\
    geometric polynomial convolution is too large\");\n    return a + (b - 1);\n}\n\
    \ntemplate<class T, class Convolve>\nstd::vector<T> checked_convolution(std::span<const\
    \ T> a, std::span<const T> b,\n                                   Convolve& convolve)\
    \ {\n    const Size size = sum_minus_one(a.size(), b.size());\n    std::vector<T>\
    \ result = convolve(a, b);\n    if (result.size() != size) throw std::invalid_argument(\"\
    wrong geometric convolution length\");\n    return result;\n}\n\ntemplate<class\
    \ T>\nT horner(std::span<const T> f, const T& x, T zero) {\n    for (Size i =\
    \ f.size(); i-- > 0;) zero = zero * x + f[i];\n    return zero;\n}\n\n// T(i+j)\
    \ - T(i) - T(j) = ij, with T(i)=i(i-1)/2.\ntemplate<class T, class Convolve>\n\
    std::vector<T> chirp(std::span<const T> f, const T& a, const T& r, const T& inv_r,\n\
    \                     Size count, const T& zero, const T& one, Convolve& convolve)\
    \ {\n    const Size n = f.size();\n    const Size len = sum_minus_one(n, count);\n\
    \    (void)sum_minus_one(n, len);\n    std::vector<T> x(n, zero), y(len, zero);\n\
    \    T p = one, step = a;\n    for (Size i = 0; i < n; ++i) {\n        x[n - 1\
    \ - i] = f[i] * p;\n        p = p * step;\n        step = step * inv_r;\n    }\n\
    \    p = step = one;\n    for (Size i = 0; i < len; ++i) {\n        y[i] = p;\n\
    \        p = p * step;\n        step = step * r;\n    }\n    const auto c = checked_convolution<T>(x,\
    \ y, convolve);\n    std::vector<T> out(count, zero);\n    p = step = one;\n \
    \   for (Size j = 0; j < count; ++j) {\n        out[j] = c[n - 1 + j] * p;\n \
    \       p = p * step;\n        step = step * inv_r;\n    }\n    return out;\n\
    }\n} // namespace geometric_polynomial_detail\n\ntemplate<class T, class Convolve,\
    \ class Inverse>\nstd::vector<T> geometric_evaluate(std::span<const T> f, const\
    \ T& a, const T& r,\n                                  std::size_t count, const\
    \ T& zero, const T& one,\n                                  Convolve convolve,\
    \ Inverse inverse) {\n    using namespace geometric_polynomial_detail;\n    if\
    \ (!count) return {};\n    if (f.empty()) return std::vector<T>(count, zero);\n\
    \    if (f.size() == 1 || a == zero) return std::vector<T>(count, f[0]);\n   \
    \ if (r == one || count == 1) return std::vector<T>(count, horner(f, a, zero));\n\
    \    if (r == zero) {\n        std::vector<T> result(count, f[0]);\n        result[0]\
    \ = horner(f, a, zero);\n        return result;\n    }\n    const T inv_r = unit(r,\
    \ inverse);\n    return chirp(f, a, r, inv_r, count, zero, one, convolve);\n}\n\
    \ntemplate<class T, class Convolve, class Inverse>\nstd::vector<T> geometric_interpolate(std::span<const\
    \ T> values, const T& a, const T& r,\n                                     const\
    \ T& zero, const T& one,\n                                     Convolve convolve,\
    \ Inverse inverse) {\n    using namespace geometric_polynomial_detail;\n    const\
    \ Size n = values.size();\n    if (!n) return {};\n    if (n == 1) return {values[0]};\n\
    \    const T inv_a = unit(a, inverse);\n    if (r == zero) {\n        if (n !=\
    \ 2) throw std::invalid_argument(\"geometric interpolation repeats the zero point\"\
    );\n        return {values[1], (values[0] - values[1]) * inv_a};\n    }\n    const\
    \ T inv_r = unit(r, inverse);\n    const Size nt = sum_minus_one(n, 2);\n    const\
    \ Size twice = sum_minus_one(n, n);\n    (void)sum_minus_one(n, twice);\n    std::vector<T>\
    \ d(nt, one), inv_d(n, one), triangular(nt, one), factors(nt, one);\n    T p =\
    \ r, step = one;\n    for (Size j = 1; j <= n; ++j) {\n        factors[j] = one\
    \ - p;\n        d[j] = d[j - 1] * factors[j];\n        triangular[j] = triangular[j\
    \ - 1] * step;\n        p = p * r;\n        step = step * r;\n    }\n    // D[n]\
    \ may vanish even when all interpolation points are distinct.\n    inv_d[n - 1]\
    \ = unit(d[n - 1], inverse);\n    for (Size j = n - 1; j > 0; --j) inv_d[j - 1]\
    \ = inv_d[j] * factors[j];\n\n    // P = product_j (X - r^j); only nonconstant\
    \ coefficients are needed.\n    std::vector<T> poly(n, one);\n    for (Size k\
    \ = 1; k < n; ++k) {\n        const T c = triangular[n - k] * d[n] * inv_d[k]\
    \ * inv_d[n - k];\n        poly[k - 1] = (n - k) % 2 ? zero - c : c;\n    }\n\
    \    std::vector<T> w(n, zero);\n    p = step = one;\n    for (Size j = 0; j <\
    \ n - 2; ++j) step = step * inv_r;\n    for (Size i = 0; i < n; ++i) {\n     \
    \   const T c = values[i] * p * inv_d[i] * inv_d[n - 1 - i];\n        w[i] = i\
    \ % 2 ? zero - c : c;\n        p = p * step;\n        step = step * r;\n    }\n\
    \    auto s = chirp<T>(w, one, r, inv_r, n, zero, one, convolve);\n    std::reverse(s.begin(),\
    \ s.end());\n    const auto c = checked_convolution<T>(poly, s, convolve);\n \
    \   p = one;\n    for (Size k = 0; k < n; ++k) {\n        w[k] = c[n - 1 + k]\
    \ * p;\n        p = p * inv_a;\n    }\n    return w;\n}\n} // namespace eez::daily\n\
    #line 2 \"daily/convolution/ntt998.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/convolution/ntt998.hpp.html\n\
    #line 4 \"daily/convolution/ntt998.hpp\"\n#include <bit>\n#include <concepts>\n\
    #line 7 \"daily/convolution/ntt998.hpp\"\n#include <cstdint>\n#line 11 \"daily/convolution/ntt998.hpp\"\
    \n\nnamespace eez::daily::ntt998 {\nusing u32 = std::uint32_t;\nusing u64 = std::uint64_t;\n\
    using usize = std::size_t;\ninline constexpr u32 mod = 998244353;\ninline constexpr\
    \ usize max_size = usize{1} << 23;\n\nclass mint {\n    u32 x = 0;\npublic:\n\
    \    constexpr mint() = default;\n    template<std::integral T> requires (sizeof(T)\
    \ <= sizeof(u64))\n    constexpr mint(T v) {\n        if constexpr (std::signed_integral<T>)\
    \ {\n            auto r = static_cast<std::int64_t>(v) % mod;\n            x =\
    \ static_cast<u32>(r < 0 ? r + mod : r);\n        } else x = static_cast<u32>(static_cast<u64>(v)\
    \ % mod);\n    }\n    constexpr u32 val() const { return x; }\n    constexpr mint&\
    \ operator+=(mint b) { x += b.x; if (x >= mod) x -= mod; return *this; }\n   \
    \ constexpr mint& operator-=(mint b) { x += mod - b.x; if (x >= mod) x -= mod;\
    \ return *this; }\n    constexpr mint& operator*=(mint b) { x = static_cast<u32>(u64{x}\
    \ * b.x % mod); return *this; }\n    friend constexpr mint operator+(mint a, mint\
    \ b) { return a += b; }\n    friend constexpr mint operator-(mint a, mint b) {\
    \ return a -= b; }\n    friend constexpr mint operator*(mint a, mint b) { return\
    \ a *= b; }\n    friend constexpr bool operator==(mint, mint) = default;\n   \
    \ constexpr mint operator-() const { return mint{} - *this; }\n    constexpr mint\
    \ pow(u64 n) const {\n        mint a = *this, r = 1;\n        for (; n; n >>=\
    \ 1, a *= a) if (n & 1) r *= a;\n        return r;\n    }\n    constexpr mint\
    \ inv() const {\n        if (!x) throw std::domain_error(\"inverse of zero\");\n\
    \        return pow(mod - 2);\n    }\n};\n\nnamespace detail {\n// DIF forward\
    \ and DIT inverse: internal bit-reversed order, no permutation pass.\ntemplate<bool\
    \ inverse> void transform(std::span<mint> a) {\n    const usize n = a.size();\n\
    \    for (usize len = inverse ? 2 : n; len >= 2 && len <= n; len = inverse ? len\
    \ * 2 : len / 2) {\n        const usize h = len / 2;\n        const mint step\
    \ = mint{3}.pow(inverse ? mod - 1 - (mod - 1) / len : (mod - 1) / len);\n    \
    \    for (usize i = 0; i < n; i += len) {\n            mint w = 1;\n         \
    \   for (usize j = 0; j < h; ++j, w *= step) {\n                const mint x =\
    \ a[i+j], y = a[i+j+h];\n                if constexpr (inverse) {\n          \
    \          a[i+j] = x + y*w; a[i+j+h] = x - y*w;\n                } else {\n \
    \                   a[i+j] = x + y; a[i+j+h] = (x - y)*w;\n                }\n\
    \            }\n        }\n    }\n    if constexpr (inverse) {\n        const\
    \ mint scale = mint{n}.inv();\n        for (auto& x : a) x *= scale;\n    }\n\
    }\n}\n\ninline std::vector<mint> convolution(std::span<const mint> a, std::span<const\
    \ mint> b) {\n    if (a.empty() || b.empty()) return {};\n    if (b.size() > max_size\
    \ || a.size() > max_size - b.size() + 1)\n        throw std::length_error(\"daily\
    \ NTT result exceeds 2^23\");\n    const usize need = a.size() + b.size() - 1;\n\
    \    if (std::min(a.size(), b.size()) <= 32) {\n        std::vector<mint> c(need);\n\
    \        if (a.size() > b.size()) std::swap(a, b);\n        for (usize i = 0;\
    \ i < a.size(); ++i)\n            for (usize j = 0; j < b.size(); ++j) c[i+j]\
    \ += a[i] * b[j];\n        return c;\n    }\n    const usize n = std::bit_ceil(need);\n\
    \    std::vector<mint> x(a.begin(), a.end());\n    x.resize(n);\n    detail::transform<false>(x);\n\
    \    if (a.data() == b.data() && a.size() == b.size()) {\n        for (auto& v\
    \ : x) v *= v;\n    } else {\n        std::vector<mint> y(b.begin(), b.end());\n\
    \        y.resize(n);\n        detail::transform<false>(y);\n        for (usize\
    \ i = 0; i < n; ++i) x[i] *= y[i];\n    }\n    detail::transform<true>(x);\n \
    \   x.resize(need);\n    return x;\n}\n\ninline std::vector<mint> square(std::span<const\
    \ mint> a) { return convolution(a, a); }\n\ntemplate<std::integral T, std::integral\
    \ U>\nrequires (sizeof(T) <= sizeof(u64) && sizeof(U) <= sizeof(u64))\nstd::vector<int>\
    \ convolution_mod(const std::vector<T>& a, const std::vector<U>& b) {\n    const\
    \ auto c = convolution(std::vector<mint>(a.begin(), a.end()),\n              \
    \                 std::vector<mint>(b.begin(), b.end()));\n    std::vector<int>\
    \ out;\n    out.reserve(c.size());\n    for (auto x : c) out.push_back(static_cast<int>(x.val()));\n\
    \    return out;\n}\n}\n#line 3 \"tests/geometric_polynomial.cpp\"\n#include <cassert>\n\
    #line 5 \"tests/geometric_polynomial.cpp\"\n#include <optional>\n#include <random>\n\
    #line 10 \"tests/geometric_polynomial.cpp\"\n\nusing namespace eez::daily;\nusing\
    \ M = eez::daily::ntt998::mint;\nusing eez::daily::ntt998::convolution;\n\ntemplate<class\
    \ T>\nstatic std::vector<T> direct(std::span<const T> a, T x, T r, std::size_t\
    \ n, const T& zero) {\n    std::vector<T> result(n, zero);\n    for (T& y : result)\
    \ {\n        for (std::size_t i = a.size(); i-- > 0;) y = y * x + a[i];\n    \
    \    x = x * r;\n    }\n    return result;\n}\n\nstruct Z25 {\n    unsigned x;\n\
    \    explicit Z25(unsigned v) : x(v % 25) {}\n    friend Z25 operator+(Z25 a,\
    \ Z25 b) { return Z25(a.x + b.x); }\n    friend Z25 operator-(Z25 a, Z25 b) {\
    \ return Z25(a.x + 25 - b.x); }\n    friend Z25 operator*(Z25 a, Z25 b) { return\
    \ Z25(a.x * b.x); }\n    friend bool operator==(Z25, Z25) = default;\n};\n\nint\
    \ main() {\n    std::mt19937 rng(61149);\n    const auto inv = [](M x) -> std::optional<M>\
    \ { if (x == 0) return {}; return x.inv(); };\n    const auto evaluate = [&](std::span<const\
    \ M> p, M a, M r, std::size_t count) {\n        return geometric_evaluate<M>(p,\
    \ a, r, count, 0, 1, convolution, inv);\n    };\n    const auto interpolate =\
    \ [&](std::span<const M> v, M a, M r) {\n        return geometric_interpolate<M>(v,\
    \ a, r, 0, 1, convolution, inv);\n    };\n    for (int t = 0; t < 1700; ++t) {\n\
    \        const std::size_t n = rng() % 190, m = rng() % 260;\n        const M\
    \ a = t % 5 ? M(rng()) : M(0);\n        const M r = t % 8 < 2 ? M(t % 8) : M(rng());\n\
    \        std::vector<M> f(n);\n        for (M& x : f) x = rng();\n        assert(evaluate(f,\
    \ a, r, m) == direct<M>(f, a, r, m, 0));\n        const M first = 1 + rng() %\
    \ (ntt998::mod - 1);\n        const auto y = direct<M>(f, first, 3, n, 0);\n \
    \       assert(interpolate(y, first, 3) == f);\n    }\n    for (std::size_t n\
    \ : {1, 2, 4, 7, 8, 14, 16, 17, 28, 34, 119, 224, 476, 512}) {\n        const\
    \ M r = M(3).pow((ntt998::mod - 1) / n);\n        assert(r.pow(n) == 1);\n   \
    \     std::vector<M> f(n);\n        for (M& x : f) x = rng();\n        assert(interpolate(direct<M>(f,\
    \ 13, r, n, 0), 13, r) == f);\n    }\n    assert(interpolate(std::vector<M>{7,\
    \ 2}, 5, 0) == (std::vector<M>{2, 1}));\n    assert(interpolate(std::vector<M>{8},\
    \ 0, 0) == std::vector<M>{8});\n    int calls = 0;\n    const auto z_inv = [&](Z25\
    \ x) -> std::optional<Z25> {\n        ++calls;\n        for (unsigned j = 1; j\
    \ < 25; ++j) if (x.x * j % 25 == 1) return Z25(j);\n        return {};\n    };\n\
    \    const auto z_conv = [](std::span<const Z25> a, std::span<const Z25> b) {\n\
    \        std::vector<Z25> c(a.size() + b.size() - 1, Z25(0));\n        for (std::size_t\
    \ i = 0; i < a.size(); ++i)\n            for (std::size_t j = 0; j < b.size();\
    \ ++j) c[i+j] = c[i+j] + a[i] * b[j];\n        return c;\n    };\n    const auto\
    \ z_eval = [&](std::span<const Z25> f, Z25 a, Z25 r, std::size_t count) {\n  \
    \      return geometric_evaluate<Z25>(f, a, r, count, Z25(0), Z25(1), z_conv,\
    \ z_inv);\n    };\n    const auto z_interp = [&](std::span<const Z25> y, Z25 a,\
    \ Z25 r) {\n        return geometric_interpolate<Z25>(y, a, r, Z25(0), Z25(1),\
    \ z_conv, z_inv);\n    };\n    for (int t = 0; t < 550; ++t) {\n        const\
    \ std::size_t n = 1 + rng() % 4;\n        std::vector<Z25> f(n, Z25(0));\n   \
    \     for (auto& x : f) x = Z25(rng());\n        const Z25 a(3), r(2);\n     \
    \   const auto y = direct<Z25>(f, a, r, n, Z25(0));\n        assert(z_eval(f,\
    \ a, r, n) == y);\n        assert(z_interp(y, a, r) == f);\n    }\n    const std::vector<Z25>\
    \ f{Z25(2), Z25(3), Z25(5)};\n    const int before = calls;\n    assert(z_eval(f,\
    \ Z25(0), Z25(5), 100) == std::vector<Z25>(100, Z25(2)));\n    assert(z_eval(f,\
    \ Z25(3), Z25(0), 7) == direct<Z25>(f, Z25(3), Z25(0), 7, Z25(0)));\n    assert(z_eval(f,\
    \ Z25(3), Z25(1), 8) == direct<Z25>(f, Z25(3), Z25(1), 8, Z25(0)));\n    assert(z_eval(f,\
    \ Z25(3), Z25(5), 1) == direct<Z25>(f, Z25(3), Z25(5), 1, Z25(0)));\n    assert(calls\
    \ == before);\n    for (unsigned r : {0, 1, 5, 6}) {\n        bool threw = false;\n\
    \        try { (void)z_interp(f, Z25(1), Z25(r)); } catch (const std::invalid_argument&)\
    \ { threw = true; }\n        assert(threw);\n    }\n    bool threw = false;\n\
    \    try { (void)z_eval(f, Z25(1), Z25(5), 7); } catch (const std::invalid_argument&)\
    \ { threw = true; }\n    assert(threw);\n    threw = false;\n    try {\n     \
    \   (void)geometric_evaluate<M>(std::vector<M>{1, 2}, 1, 2, 2, 0, 1,\n       \
    \     [](std::span<const M>, std::span<const M>) { return std::vector<M>{}; },\
    \ inv);\n    } catch (const std::invalid_argument&) { threw = true; }\n    assert(threw);\n\
    }\n"
  code: "#include \"../daily/fps/GeometricPolynomial.hpp\"\n#include \"../daily/convolution/ntt998.hpp\"\
    \n#include <cassert>\n#include <cstddef>\n#include <optional>\n#include <random>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nusing namespace eez::daily;\n\
    using M = eez::daily::ntt998::mint;\nusing eez::daily::ntt998::convolution;\n\n\
    template<class T>\nstatic std::vector<T> direct(std::span<const T> a, T x, T r,\
    \ std::size_t n, const T& zero) {\n    std::vector<T> result(n, zero);\n    for\
    \ (T& y : result) {\n        for (std::size_t i = a.size(); i-- > 0;) y = y *\
    \ x + a[i];\n        x = x * r;\n    }\n    return result;\n}\n\nstruct Z25 {\n\
    \    unsigned x;\n    explicit Z25(unsigned v) : x(v % 25) {}\n    friend Z25\
    \ operator+(Z25 a, Z25 b) { return Z25(a.x + b.x); }\n    friend Z25 operator-(Z25\
    \ a, Z25 b) { return Z25(a.x + 25 - b.x); }\n    friend Z25 operator*(Z25 a, Z25\
    \ b) { return Z25(a.x * b.x); }\n    friend bool operator==(Z25, Z25) = default;\n\
    };\n\nint main() {\n    std::mt19937 rng(61149);\n    const auto inv = [](M x)\
    \ -> std::optional<M> { if (x == 0) return {}; return x.inv(); };\n    const auto\
    \ evaluate = [&](std::span<const M> p, M a, M r, std::size_t count) {\n      \
    \  return geometric_evaluate<M>(p, a, r, count, 0, 1, convolution, inv);\n   \
    \ };\n    const auto interpolate = [&](std::span<const M> v, M a, M r) {\n   \
    \     return geometric_interpolate<M>(v, a, r, 0, 1, convolution, inv);\n    };\n\
    \    for (int t = 0; t < 1700; ++t) {\n        const std::size_t n = rng() % 190,\
    \ m = rng() % 260;\n        const M a = t % 5 ? M(rng()) : M(0);\n        const\
    \ M r = t % 8 < 2 ? M(t % 8) : M(rng());\n        std::vector<M> f(n);\n     \
    \   for (M& x : f) x = rng();\n        assert(evaluate(f, a, r, m) == direct<M>(f,\
    \ a, r, m, 0));\n        const M first = 1 + rng() % (ntt998::mod - 1);\n    \
    \    const auto y = direct<M>(f, first, 3, n, 0);\n        assert(interpolate(y,\
    \ first, 3) == f);\n    }\n    for (std::size_t n : {1, 2, 4, 7, 8, 14, 16, 17,\
    \ 28, 34, 119, 224, 476, 512}) {\n        const M r = M(3).pow((ntt998::mod -\
    \ 1) / n);\n        assert(r.pow(n) == 1);\n        std::vector<M> f(n);\n   \
    \     for (M& x : f) x = rng();\n        assert(interpolate(direct<M>(f, 13, r,\
    \ n, 0), 13, r) == f);\n    }\n    assert(interpolate(std::vector<M>{7, 2}, 5,\
    \ 0) == (std::vector<M>{2, 1}));\n    assert(interpolate(std::vector<M>{8}, 0,\
    \ 0) == std::vector<M>{8});\n    int calls = 0;\n    const auto z_inv = [&](Z25\
    \ x) -> std::optional<Z25> {\n        ++calls;\n        for (unsigned j = 1; j\
    \ < 25; ++j) if (x.x * j % 25 == 1) return Z25(j);\n        return {};\n    };\n\
    \    const auto z_conv = [](std::span<const Z25> a, std::span<const Z25> b) {\n\
    \        std::vector<Z25> c(a.size() + b.size() - 1, Z25(0));\n        for (std::size_t\
    \ i = 0; i < a.size(); ++i)\n            for (std::size_t j = 0; j < b.size();\
    \ ++j) c[i+j] = c[i+j] + a[i] * b[j];\n        return c;\n    };\n    const auto\
    \ z_eval = [&](std::span<const Z25> f, Z25 a, Z25 r, std::size_t count) {\n  \
    \      return geometric_evaluate<Z25>(f, a, r, count, Z25(0), Z25(1), z_conv,\
    \ z_inv);\n    };\n    const auto z_interp = [&](std::span<const Z25> y, Z25 a,\
    \ Z25 r) {\n        return geometric_interpolate<Z25>(y, a, r, Z25(0), Z25(1),\
    \ z_conv, z_inv);\n    };\n    for (int t = 0; t < 550; ++t) {\n        const\
    \ std::size_t n = 1 + rng() % 4;\n        std::vector<Z25> f(n, Z25(0));\n   \
    \     for (auto& x : f) x = Z25(rng());\n        const Z25 a(3), r(2);\n     \
    \   const auto y = direct<Z25>(f, a, r, n, Z25(0));\n        assert(z_eval(f,\
    \ a, r, n) == y);\n        assert(z_interp(y, a, r) == f);\n    }\n    const std::vector<Z25>\
    \ f{Z25(2), Z25(3), Z25(5)};\n    const int before = calls;\n    assert(z_eval(f,\
    \ Z25(0), Z25(5), 100) == std::vector<Z25>(100, Z25(2)));\n    assert(z_eval(f,\
    \ Z25(3), Z25(0), 7) == direct<Z25>(f, Z25(3), Z25(0), 7, Z25(0)));\n    assert(z_eval(f,\
    \ Z25(3), Z25(1), 8) == direct<Z25>(f, Z25(3), Z25(1), 8, Z25(0)));\n    assert(z_eval(f,\
    \ Z25(3), Z25(5), 1) == direct<Z25>(f, Z25(3), Z25(5), 1, Z25(0)));\n    assert(calls\
    \ == before);\n    for (unsigned r : {0, 1, 5, 6}) {\n        bool threw = false;\n\
    \        try { (void)z_interp(f, Z25(1), Z25(r)); } catch (const std::invalid_argument&)\
    \ { threw = true; }\n        assert(threw);\n    }\n    bool threw = false;\n\
    \    try { (void)z_eval(f, Z25(1), Z25(5), 7); } catch (const std::invalid_argument&)\
    \ { threw = true; }\n    assert(threw);\n    threw = false;\n    try {\n     \
    \   (void)geometric_evaluate<M>(std::vector<M>{1, 2}, 1, 2, 2, 0, 1,\n       \
    \     [](std::span<const M>, std::span<const M>) { return std::vector<M>{}; },\
    \ inv);\n    } catch (const std::invalid_argument&) { threw = true; }\n    assert(threw);\n\
    }\n"
  dependsOn:
  - daily/fps/GeometricPolynomial.hpp
  - daily/convolution/ntt998.hpp
  isVerificationFile: false
  path: tests/geometric_polynomial.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/geometric_polynomial.cpp
layout: document
redirect_from:
- /library/tests/geometric_polynomial.cpp
- /library/tests/geometric_polynomial.cpp.html
title: tests/geometric_polynomial.cpp
---
