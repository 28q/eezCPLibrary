---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/convolution/ntt998.hpp
    title: "998244353 \u306E\u7573\u307F\u8FBC\u307F\uFF08daily\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/fps/PolynomialPointTree.hpp
    title: "\u591A\u9805\u5F0F\u306E\u7A4D\u6728\uFF08Product Tree\uFF09\u306B\u3088\
      \u308B\u591A\u70B9\u8A55\u4FA1\u30FB\u88DC\u9593"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/fps/PolynomialPointTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/fps/PolynomialPointTree.hpp.html\n\
    // Product tree for multipoint evaluation and interpolation.\n#include <algorithm>\n\
    #include <cstddef>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\nnamespace polynomial_point_tree_detail\
    \ {\n\ninline constexpr std::size_t direct_pair_cutoff = 32;\n\ntemplate<class\
    \ T>\nT difference_product_naive(std::span<const T> a, T result) {\n    for (std::size_t\
    \ i = 0; i < a.size(); ++i)\n        for (std::size_t j = i + 1; j < a.size();\
    \ ++j)\n            result = result * (a[i] - a[j]);\n    return result;\n}\n\n\
    } // namespace polynomial_point_tree_detail\n\ntemplate<class T, class Convolve>\n\
    class PolynomialPointTree {\n    using Poly = std::vector<T>;\n    using Span\
    \ = std::span<const T>;\n    using Size = std::size_t;\n    static constexpr Size\
    \ cutoff = 32;\n\n    Poly points_;\n    T zero_, one_;\n    Convolve convolve_;\n\
    \    std::vector<Poly> tree_;\n\n    Poly multiply(Span a, Span b) const {\n \
    \       if (a.empty() || b.empty()) return {};\n        if (std::min(a.size(),\
    \ b.size()) > cutoff) {\n            Poly c = convolve_(a, b);\n            if\
    \ (c.size() != a.size() + b.size() - 1)\n                throw std::length_error(\"\
    invalid point-tree convolution length\");\n            return c;\n        }\n\
    \        Poly c(a.size() + b.size() - 1, zero_);\n        for (Size i = 0; i <\
    \ a.size(); ++i)\n            for (Size j = 0; j < b.size(); ++j)\n          \
    \      c[i + j] = c[i + j] + a[i] * b[j];\n        return c;\n    }\n\n    void\
    \ build(Size v, Size l, Size r) {\n        if (r - l == 1) {\n            tree_[v]\
    \ = {zero_ - points_[l], one_};\n            return;\n        }\n        const\
    \ Size m = l + (r - l) / 2;\n        build(2 * v, l, m);\n        build(2 * v\
    \ + 1, m, r);\n        tree_[v] = multiply(tree_[2 * v], tree_[2 * v + 1]);\n\
    \    }\n\n    Poly remainder(Span f, Span g) const {\n        if (f.size() < g.size())\
    \ return Poly(f.begin(), f.end());\n        const Size d = g.size() - 1, qn =\
    \ f.size() - d;\n        if (std::min(d, qn) <= cutoff) {\n            Poly a(f.begin(),\
    \ f.end());\n            for (Size k = qn; k-- > 0;)\n                for (Size\
    \ j = 0; j < d; ++j)\n                    a[k + j] = a[k + j] - a[k + d] * g[j];\n\
    \            a.resize(d, zero_);\n            return a;\n        }\n\n       \
    \ // Reverse the monic divisor, then compute its reciprocal modulo X^qn.\n   \
    \     const Size gn = std::min(g.size(), qn);\n        Poly rev(g.rbegin(), g.rbegin()\
    \ + gn), h{one_};\n        while (h.size() < qn) {\n            const Size k =\
    \ h.size() + std::min(h.size(), qn - h.size());\n            Poly e = multiply(Span(rev).first(std::min(k,\
    \ gn)), h);\n            e.resize(k, zero_);\n            for (T& x : e) x = zero_\
    \ - x;\n            e[0] = e[0] + one_ + one_;\n            h = multiply(h, e);\n\
    \            h.resize(k, zero_);\n        }\n        Poly top(f.rbegin(), f.rbegin()\
    \ + qn);\n        Poly q = multiply(top, h);\n        q.resize(qn, zero_);\n \
    \       std::reverse(q.begin(), q.end());\n        Poly a = multiply(q, g.first(d));\n\
    \        a.resize(d, zero_);\n        for (Size i = 0; i < d; ++i) a[i] = f[i]\
    \ - a[i];\n        return a;\n    }\n\n    void evaluate_at(Size v, Size l, Size\
    \ r, Span f, Poly& out) const {\n        if (r - l <= cutoff) {\n            for\
    \ (Size i = l; i < r; ++i) {\n                T acc = zero_;\n               \
    \ for (Size j = f.size(); j-- > 0;) acc = acc * points_[i] + f[j];\n         \
    \       out[i] = acc;\n            }\n            return;\n        }\n       \
    \ const Size m = l + (r - l) / 2;\n        evaluate_at(2 * v, l, m, remainder(f,\
    \ tree_[2 * v]), out);\n        evaluate_at(2 * v + 1, m, r, remainder(f, tree_[2\
    \ * v + 1]), out);\n    }\n\n    T difference_product_at(Size v, Size l, Size\
    \ r, Poly& values) const {\n        if (r - l <= polynomial_point_tree_detail::direct_pair_cutoff)\n\
    \            return polynomial_point_tree_detail::difference_product_naive(Span(points_).subspan(l,\
    \ r - l), one_);\n        const Size m = l + (r - l) / 2;\n        T left = difference_product_at(2\
    \ * v, l, m, values);\n        if (left == zero_) return zero_;\n        T right\
    \ = difference_product_at(2 * v + 1, m, r, values);\n        T result = left *\
    \ right;\n        if (result == zero_) return zero_;\n        // At each left\
    \ point, the right product contributes all cross pairs.\n        evaluate_at(2\
    \ * v, l, m, remainder(tree_[2 * v + 1], tree_[2 * v]), values);\n        for\
    \ (Size i = l; i < m; ++i) result = result * values[i];\n        return result;\n\
    \    }\n\n    Poly recover(Size v, Size l, Size r, Span weights) const {\n   \
    \     if (r - l == 1) return Poly{weights[l]};\n        const Size m = l + (r\
    \ - l) / 2;\n        Poly a = multiply(recover(2 * v, l, m, weights), tree_[2\
    \ * v + 1]);\n        Poly b = multiply(recover(2 * v + 1, m, r, weights), tree_[2\
    \ * v]);\n        for (Size i = 0; i < a.size(); ++i) a[i] = a[i] + b[i];\n  \
    \      return a;\n    }\n\npublic:\n    PolynomialPointTree(Span points, T zero,\
    \ T one, Convolve convolve)\n        : points_(points.begin(), points.end()),\
    \ zero_(std::move(zero)),\n          one_(std::move(one)), convolve_(std::move(convolve))\
    \ {\n        if (points_.size() > tree_.max_size() / 4)\n            throw std::length_error(\"\
    too many polynomial points\");\n        if (!points_.empty()) {\n            tree_.resize(4\
    \ * points_.size());\n            build(1, 0, points_.size());\n        }\n  \
    \  }\n\n    Size size() const { return points_.size(); }\n\n    Poly product()\
    \ const { return size() ? tree_[1] : Poly{one_}; }\n\n    // Ordered product of\
    \ (points[i] - points[j]) over i < j.\n    T difference_product() const {\n  \
    \      if (size() < 2) return one_;\n        Poly values(size(), zero_);\n   \
    \     return difference_product_at(1, 0, size(), values);\n    }\n\n    // sum_i\
    \ w[i] product_{j!=i} (X - points[j]), including repeated points.\n    Poly weighted_sum(Span\
    \ w) const {\n        if (w.size() != size()) throw std::invalid_argument(\"wrong\
    \ number of weights\");\n        return size() ? recover(1, 0, size(), w) : Poly{};\n\
    \    }\n\n    Poly evaluate(Span coefficients) const {\n        Poly out(size(),\
    \ zero_);\n        if (size() <= cutoff) {\n            if (size()) evaluate_at(1,\
    \ 0, size(), coefficients, out);\n        } else {\n            evaluate_at(1,\
    \ 0, size(), remainder(coefficients, tree_[1]), out);\n        }\n        return\
    \ out;\n    }\n\n    template<class Inverse>\n    Poly interpolate(Span values,\
    \ Inverse inverse) const {\n        if (values.size() != size()) throw std::invalid_argument(\"\
    wrong number of values\");\n        if (!size()) return {};\n        Poly derivative(size(),\
    \ zero_), prefix(size() + 1, one_);\n        T i = one_;\n        for (Size j\
    \ = 1; j <= size(); ++j, i = i + one_)\n            derivative[j - 1] = tree_[1][j]\
    \ * i;\n        Poly weights = evaluate(derivative);\n        for (Size j = 0;\
    \ j < size(); ++j) {\n            if (weights[j] == zero_) throw std::invalid_argument(\"\
    interpolation needs distinct points\");\n            prefix[j + 1] = prefix[j]\
    \ * weights[j];\n        }\n        T inv = inverse(prefix.back());\n        for\
    \ (Size j = size(); j-- > 0;) {\n            T next = inv * weights[j];\n    \
    \        weights[j] = values[j] * prefix[j] * inv;\n            inv = next;\n\
    \        }\n        return recover(1, 0, size(), weights);\n    }\n};\n\n} //\
    \ namespace eez::daily\n#line 2 \"daily/convolution/ntt998.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/convolution/ntt998.hpp.html\n\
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
    \    return out;\n}\n}\n#line 4 \"tests/polynomial_point_tree.cpp\"\n#include\
    \ <cassert>\n#line 6 \"tests/polynomial_point_tree.cpp\"\n#include <random>\n\
    #line 10 \"tests/polynomial_point_tree.cpp\"\n\nusing eez::daily::PolynomialPointTree;\n\
    using M = eez::daily::ntt998::mint;\nusing eez::daily::ntt998::convolution;\n\n\
    template<class T>\nT horner(std::span<const T> f, T x, T z) {\n    for (std::size_t\
    \ i = f.size(); i-- > 0;) z = z * x + f[i];\n    return z;\n}\n\n// Not a field\
    \ and deliberately not default-constructible or comparable.\nstruct Z8 {\n   \
    \ unsigned x;\n    explicit Z8(unsigned v) : x(v & 7) {}\n    friend Z8 operator+(Z8\
    \ a, Z8 b) { return Z8(a.x + b.x); }\n    friend Z8 operator-(Z8 a, Z8 b) { return\
    \ Z8(a.x - b.x); }\n    friend Z8 operator*(Z8 a, Z8 b) { return Z8(a.x * b.x);\
    \ }\n};\n\nint main() {\n    std::mt19937 rng(828668);\n    int calls = 0;\n \
    \   const auto conv = [&](std::span<const M> a, std::span<const M> b) {\n    \
    \    ++calls;\n        return convolution(a, b);\n    };\n    for (int it = 0;\
    \ it < 1200; ++it) {\n        const std::size_t n = it < 260 ? it : rng() % 190;\n\
    \        std::vector<M> p(n), f(n);\n        const auto offset = rng();\n    \
    \    for (std::size_t j = 0; j < n; ++j) { p[j] = offset + j; f[j] = rng(); }\n\
    \        std::shuffle(p.begin(), p.end(), rng);\n        if (!f.empty() && it\
    \ % 3 == 0) f.back() = 0;\n        const PolynomialPointTree tree(std::span<const\
    \ M>(p), M(0), M(1), conv);\n        const auto y = tree.evaluate(f);\n      \
    \  for (std::size_t j = 0; j < n; ++j)\n            assert(y[j] == horner<M>(f,\
    \ p[j], 0));\n        int inverses = 0;\n        const auto inverse = [&](M x)\
    \ { ++inverses; return x.inv(); };\n        assert(tree.interpolate(y, inverse)\
    \ == f);\n        assert(inverses == (n != 0));\n\n        std::vector<M> high(it\
    \ % 7 == 0 ? 2001 : rng() % 350);\n        for (auto& c : high) c = rng();\n \
    \       const auto high_y = tree.evaluate(high);\n        for (std::size_t j =\
    \ 0; j < n; ++j)\n            assert(high_y[j] == horner<M>(high, p[j], 0));\n\
    \        assert(tree.evaluate({}) == std::vector<M>(n, 0));\n    }\n    assert(calls\
    \ > 0);\n    {\n        const std::vector<M> points(100, M(1));\n        auto\
    \ bad = [](std::span<const M>, std::span<const M>) { return std::vector<M>{};\
    \ };\n        bool threw = false;\n        try { const PolynomialPointTree tree(std::span<const\
    \ M>(points), M(0), M(1), bad); }\n        catch (const std::length_error&) {\
    \ threw = true; }\n        assert(threw);\n    }\n\n    std::vector<M> duplicate(100,\
    \ 0);\n    const PolynomialPointTree repeated(std::span<const M>(duplicate), M(0),\
    \ M(1), conv);\n    assert(repeated.evaluate(std::vector<M>{27, 48}) == std::vector<M>(100,\
    \ 27));\n    for (int n : {0, 99, 100}) {\n        bool threw = false;\n     \
    \   try { (void)repeated.interpolate(std::vector<M>(n, 1), [](M x) { return x.inv();\
    \ }); }\n        catch (const std::invalid_argument&) { threw = true; }\n    \
    \    assert(threw);\n    }\n\n    const auto composite_conv = [](std::span<const\
    \ Z8> a, std::span<const Z8> b) {\n        std::vector<Z8> z(a.size() + b.size()\
    \ - 1, Z8(0));\n        for (std::size_t i = 0; i < a.size(); ++i)\n         \
    \   for (std::size_t j = 0; j < b.size(); ++j)\n                z[i + j] = z[i\
    \ + j] + a[i] * b[j];\n        return z;\n    };\n    for (int it = 0; it < 90;\
    \ ++it) {\n        std::vector<Z8> x(65 + rng() % 120, Z8(0)), f(400 + rng() %\
    \ 140, Z8(0));\n        for (auto& p : x) p = Z8(rng());\n        for (auto& c\
    \ : f) c = Z8(rng());\n        const PolynomialPointTree tree(std::span<const\
    \ Z8>(x), Z8(0), Z8(1), composite_conv);\n        const auto y = tree.evaluate(f);\n\
    \        for (std::size_t j = 0; j < x.size(); ++j)\n            assert(y[j].x\
    \ == horner<Z8>(f, x[j], Z8(0)).x);\n    }\n}\n"
  code: "#include \"../daily/fps/PolynomialPointTree.hpp\"\n#include \"../daily/convolution/ntt998.hpp\"\
    \n#include <algorithm>\n#include <cassert>\n#include <cstdint>\n#include <random>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nusing eez::daily::PolynomialPointTree;\n\
    using M = eez::daily::ntt998::mint;\nusing eez::daily::ntt998::convolution;\n\n\
    template<class T>\nT horner(std::span<const T> f, T x, T z) {\n    for (std::size_t\
    \ i = f.size(); i-- > 0;) z = z * x + f[i];\n    return z;\n}\n\n// Not a field\
    \ and deliberately not default-constructible or comparable.\nstruct Z8 {\n   \
    \ unsigned x;\n    explicit Z8(unsigned v) : x(v & 7) {}\n    friend Z8 operator+(Z8\
    \ a, Z8 b) { return Z8(a.x + b.x); }\n    friend Z8 operator-(Z8 a, Z8 b) { return\
    \ Z8(a.x - b.x); }\n    friend Z8 operator*(Z8 a, Z8 b) { return Z8(a.x * b.x);\
    \ }\n};\n\nint main() {\n    std::mt19937 rng(828668);\n    int calls = 0;\n \
    \   const auto conv = [&](std::span<const M> a, std::span<const M> b) {\n    \
    \    ++calls;\n        return convolution(a, b);\n    };\n    for (int it = 0;\
    \ it < 1200; ++it) {\n        const std::size_t n = it < 260 ? it : rng() % 190;\n\
    \        std::vector<M> p(n), f(n);\n        const auto offset = rng();\n    \
    \    for (std::size_t j = 0; j < n; ++j) { p[j] = offset + j; f[j] = rng(); }\n\
    \        std::shuffle(p.begin(), p.end(), rng);\n        if (!f.empty() && it\
    \ % 3 == 0) f.back() = 0;\n        const PolynomialPointTree tree(std::span<const\
    \ M>(p), M(0), M(1), conv);\n        const auto y = tree.evaluate(f);\n      \
    \  for (std::size_t j = 0; j < n; ++j)\n            assert(y[j] == horner<M>(f,\
    \ p[j], 0));\n        int inverses = 0;\n        const auto inverse = [&](M x)\
    \ { ++inverses; return x.inv(); };\n        assert(tree.interpolate(y, inverse)\
    \ == f);\n        assert(inverses == (n != 0));\n\n        std::vector<M> high(it\
    \ % 7 == 0 ? 2001 : rng() % 350);\n        for (auto& c : high) c = rng();\n \
    \       const auto high_y = tree.evaluate(high);\n        for (std::size_t j =\
    \ 0; j < n; ++j)\n            assert(high_y[j] == horner<M>(high, p[j], 0));\n\
    \        assert(tree.evaluate({}) == std::vector<M>(n, 0));\n    }\n    assert(calls\
    \ > 0);\n    {\n        const std::vector<M> points(100, M(1));\n        auto\
    \ bad = [](std::span<const M>, std::span<const M>) { return std::vector<M>{};\
    \ };\n        bool threw = false;\n        try { const PolynomialPointTree tree(std::span<const\
    \ M>(points), M(0), M(1), bad); }\n        catch (const std::length_error&) {\
    \ threw = true; }\n        assert(threw);\n    }\n\n    std::vector<M> duplicate(100,\
    \ 0);\n    const PolynomialPointTree repeated(std::span<const M>(duplicate), M(0),\
    \ M(1), conv);\n    assert(repeated.evaluate(std::vector<M>{27, 48}) == std::vector<M>(100,\
    \ 27));\n    for (int n : {0, 99, 100}) {\n        bool threw = false;\n     \
    \   try { (void)repeated.interpolate(std::vector<M>(n, 1), [](M x) { return x.inv();\
    \ }); }\n        catch (const std::invalid_argument&) { threw = true; }\n    \
    \    assert(threw);\n    }\n\n    const auto composite_conv = [](std::span<const\
    \ Z8> a, std::span<const Z8> b) {\n        std::vector<Z8> z(a.size() + b.size()\
    \ - 1, Z8(0));\n        for (std::size_t i = 0; i < a.size(); ++i)\n         \
    \   for (std::size_t j = 0; j < b.size(); ++j)\n                z[i + j] = z[i\
    \ + j] + a[i] * b[j];\n        return z;\n    };\n    for (int it = 0; it < 90;\
    \ ++it) {\n        std::vector<Z8> x(65 + rng() % 120, Z8(0)), f(400 + rng() %\
    \ 140, Z8(0));\n        for (auto& p : x) p = Z8(rng());\n        for (auto& c\
    \ : f) c = Z8(rng());\n        const PolynomialPointTree tree(std::span<const\
    \ Z8>(x), Z8(0), Z8(1), composite_conv);\n        const auto y = tree.evaluate(f);\n\
    \        for (std::size_t j = 0; j < x.size(); ++j)\n            assert(y[j].x\
    \ == horner<Z8>(f, x[j], Z8(0)).x);\n    }\n}\n"
  dependsOn:
  - daily/fps/PolynomialPointTree.hpp
  - daily/convolution/ntt998.hpp
  isVerificationFile: false
  path: tests/polynomial_point_tree.cpp
  requiredBy: []
  timestamp: '2026-12-22 03:04:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/polynomial_point_tree.cpp
layout: document
redirect_from:
- /library/tests/polynomial_point_tree.cpp
- /library/tests/polynomial_point_tree.cpp.html
title: tests/polynomial_point_tree.cpp
---
