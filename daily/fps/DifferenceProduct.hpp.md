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
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/difference_product.cpp
    title: tests/difference_product.cpp
  - icon: ':warning:'
    path: tests/difference_product_ring.cpp
    title: tests/difference_product_ring.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/fps/DifferenceProduct.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/fps/DifferenceProduct.hpp
  bundledCode: "#line 2 \"daily/fps/DifferenceProduct.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/fps/DifferenceProduct.hpp.html\n\
    #line 2 \"daily/convolution/ntt998.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/convolution/ntt998.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <concepts>\n#include <cstddef>\n\
    #include <cstdint>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily::ntt998 {\nusing u32 = std::uint32_t;\nusing u64 = std::uint64_t;\n\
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
    \    return out;\n}\n}\n#line 2 \"daily/fps/PolynomialPointTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/fps/PolynomialPointTree.hpp.html\n\
    // Product tree for multipoint evaluation and interpolation.\n#line 8 \"daily/fps/PolynomialPointTree.hpp\"\
    \n#include <utility>\n#line 10 \"daily/fps/PolynomialPointTree.hpp\"\n\nnamespace\
    \ eez::daily {\nnamespace polynomial_point_tree_detail {\n\ninline constexpr std::size_t\
    \ direct_pair_cutoff = 32;\n\ntemplate<class T>\nT difference_product_naive(std::span<const\
    \ T> a, T result) {\n    for (std::size_t i = 0; i < a.size(); ++i)\n        for\
    \ (std::size_t j = i + 1; j < a.size(); ++j)\n            result = result * (a[i]\
    \ - a[j]);\n    return result;\n}\n\n} // namespace polynomial_point_tree_detail\n\
    \ntemplate<class T, class Convolve>\nclass PolynomialPointTree {\n    using Poly\
    \ = std::vector<T>;\n    using Span = std::span<const T>;\n    using Size = std::size_t;\n\
    \    static constexpr Size cutoff = 32;\n\n    Poly points_;\n    T zero_, one_;\n\
    \    Convolve convolve_;\n    std::vector<Poly> tree_;\n\n    Poly multiply(Span\
    \ a, Span b) const {\n        if (a.empty() || b.empty()) return {};\n       \
    \ if (std::min(a.size(), b.size()) > cutoff) {\n            Poly c = convolve_(a,\
    \ b);\n            if (c.size() != a.size() + b.size() - 1)\n                throw\
    \ std::length_error(\"invalid point-tree convolution length\");\n            return\
    \ c;\n        }\n        Poly c(a.size() + b.size() - 1, zero_);\n        for\
    \ (Size i = 0; i < a.size(); ++i)\n            for (Size j = 0; j < b.size();\
    \ ++j)\n                c[i + j] = c[i + j] + a[i] * b[j];\n        return c;\n\
    \    }\n\n    void build(Size v, Size l, Size r) {\n        if (r - l == 1) {\n\
    \            tree_[v] = {zero_ - points_[l], one_};\n            return;\n   \
    \     }\n        const Size m = l + (r - l) / 2;\n        build(2 * v, l, m);\n\
    \        build(2 * v + 1, m, r);\n        tree_[v] = multiply(tree_[2 * v], tree_[2\
    \ * v + 1]);\n    }\n\n    Poly remainder(Span f, Span g) const {\n        if\
    \ (f.size() < g.size()) return Poly(f.begin(), f.end());\n        const Size d\
    \ = g.size() - 1, qn = f.size() - d;\n        if (std::min(d, qn) <= cutoff) {\n\
    \            Poly a(f.begin(), f.end());\n            for (Size k = qn; k-- >\
    \ 0;)\n                for (Size j = 0; j < d; ++j)\n                    a[k +\
    \ j] = a[k + j] - a[k + d] * g[j];\n            a.resize(d, zero_);\n        \
    \    return a;\n        }\n\n        // Reverse the monic divisor, then compute\
    \ its reciprocal modulo X^qn.\n        const Size gn = std::min(g.size(), qn);\n\
    \        Poly rev(g.rbegin(), g.rbegin() + gn), h{one_};\n        while (h.size()\
    \ < qn) {\n            const Size k = h.size() + std::min(h.size(), qn - h.size());\n\
    \            Poly e = multiply(Span(rev).first(std::min(k, gn)), h);\n       \
    \     e.resize(k, zero_);\n            for (T& x : e) x = zero_ - x;\n       \
    \     e[0] = e[0] + one_ + one_;\n            h = multiply(h, e);\n          \
    \  h.resize(k, zero_);\n        }\n        Poly top(f.rbegin(), f.rbegin() + qn);\n\
    \        Poly q = multiply(top, h);\n        q.resize(qn, zero_);\n        std::reverse(q.begin(),\
    \ q.end());\n        Poly a = multiply(q, g.first(d));\n        a.resize(d, zero_);\n\
    \        for (Size i = 0; i < d; ++i) a[i] = f[i] - a[i];\n        return a;\n\
    \    }\n\n    void evaluate_at(Size v, Size l, Size r, Span f, Poly& out) const\
    \ {\n        if (r - l <= cutoff) {\n            for (Size i = l; i < r; ++i)\
    \ {\n                T acc = zero_;\n                for (Size j = f.size(); j--\
    \ > 0;) acc = acc * points_[i] + f[j];\n                out[i] = acc;\n      \
    \      }\n            return;\n        }\n        const Size m = l + (r - l) /\
    \ 2;\n        evaluate_at(2 * v, l, m, remainder(f, tree_[2 * v]), out);\n   \
    \     evaluate_at(2 * v + 1, m, r, remainder(f, tree_[2 * v + 1]), out);\n   \
    \ }\n\n    T difference_product_at(Size v, Size l, Size r, Poly& values) const\
    \ {\n        if (r - l <= polynomial_point_tree_detail::direct_pair_cutoff)\n\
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
    \ namespace eez::daily\n#line 6 \"daily/fps/DifferenceProduct.hpp\"\n#include\
    \ <type_traits>\n#line 8 \"daily/fps/DifferenceProduct.hpp\"\n\nnamespace eez::daily\
    \ {\n\n// Product of (points[i] - points[j]) for i < j, in the original order.\n\
    template<class T, class Convolve>\nT difference_product(std::type_identity_t<std::span<const\
    \ T>> points,\n                     T zero, T one, Convolve convolve) {\n    if\
    \ (points.size() <= polynomial_point_tree_detail::direct_pair_cutoff)\n      \
    \  return polynomial_point_tree_detail::difference_product_naive(points, std::move(one));\n\
    \    return PolynomialPointTree<T, Convolve>(points, std::move(zero), std::move(one),\n\
    \                                           std::move(convolve)).difference_product();\n\
    }\n\ninline ntt998::mint difference_product(std::span<const ntt998::mint> points)\
    \ {\n    return difference_product(points, ntt998::mint(0), ntt998::mint(1), ntt998::convolution);\n\
    }\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/fps/DifferenceProduct.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/fps/DifferenceProduct.hpp.html\n#include\
    \ \"../convolution/ntt998.hpp\"\n#include \"PolynomialPointTree.hpp\"\n#include\
    \ <span>\n#include <type_traits>\n#include <utility>\n\nnamespace eez::daily {\n\
    \n// Product of (points[i] - points[j]) for i < j, in the original order.\ntemplate<class\
    \ T, class Convolve>\nT difference_product(std::type_identity_t<std::span<const\
    \ T>> points,\n                     T zero, T one, Convolve convolve) {\n    if\
    \ (points.size() <= polynomial_point_tree_detail::direct_pair_cutoff)\n      \
    \  return polynomial_point_tree_detail::difference_product_naive(points, std::move(one));\n\
    \    return PolynomialPointTree<T, Convolve>(points, std::move(zero), std::move(one),\n\
    \                                           std::move(convolve)).difference_product();\n\
    }\n\ninline ntt998::mint difference_product(std::span<const ntt998::mint> points)\
    \ {\n    return difference_product(points, ntt998::mint(0), ntt998::mint(1), ntt998::convolution);\n\
    }\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/convolution/ntt998.hpp
  - daily/fps/PolynomialPointTree.hpp
  isVerificationFile: false
  path: daily/fps/DifferenceProduct.hpp
  requiredBy:
  - tests/difference_product.cpp
  - tests/difference_product_ring.cpp
  timestamp: '2026-12-22 03:04:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/fps/DifferenceProduct.hpp
layout: document
title: "\u6DFB\u5B57\u9806\u3092\u4FDD\u3063\u305F\u5168\u30DA\u30A2\u306E\u5DEE\u306E\
  \u7A4D (Difference Product)"
---

列 $a_0,\ldots,a_{N-1}$ に対し、元の添字順で $\displaystyle\prod_{0\le i<j<N}(a_i-a_j)$ を求める。
例えば $[1,3,2]$ の答えは $(-2)(-1)(1)=2$。異なる添字を一度交換すると、積の符号が反転する。

## API

| 呼び出し | 意味 |
| --- | --- |
| `difference_product(a)` | `ntt998::mint` の列を受け取り、$998244353$ を法とした値を返す |
| `difference_product(a, zero, one, convolve)` | 指定した可換環での値を返す。素数法である必要はない |
| `tree.difference_product()` | 構築済みの [PolynomialPointTree](https://28q.github.io/eezCPLibrary/daily/fps/PolynomialPointTree.hpp.html) の登録順のまま求める |

- `a` は読み取り専用。入力の並べ替えは行わない。$N<2$ なら空積 $1$、同じ値が2個以上あれば $0$。
  合成数法では、値がすべて異なっていても積が $0$ になることがある。
- 汎用版の係数型は加算・減算・乗算・等値比較に対応するもの。
  `convolve(a,b)` は2つの `std::span<const T>` に対して完全な畳み込みを返す。
  末尾がゼロでも長さは `a.size()+b.size()-1`。呼び出し側で係数演算と畳み込みの精度・範囲を保証する。

```cpp
#include "daily/fps/DifferenceProduct.hpp"
#include <cassert>
#include <utility>
#include <vector>

int main() {
    using eez::daily::difference_product;
    using eez::daily::ntt998::mint;
    std::vector<mint> a{1, 3, 2};
    assert(difference_product(a).val() == 2);
    std::swap(a[0], a[1]);
    assert(difference_product(a) == mint(-2));
}
```

## 計算量

サイズ $k$ の畳み込み時間を $M(k)$ とし、$M(k)/k$ が非減少なら、
$N\ge 2$ で時間 $O(M(N)\log^2 N)$。法 $998244353$ の既定版では $O(N\log^3 N)$。
畳み込み作業領域を除くと、積木の領域は $O(N\log N)$、計算の一時領域は $O(N)$。
$N<2$ の呼び出しは定数時間・定数領域。単発の `difference_product` は $N\le 32$ で積木を構築せず、差を直接掛ける。

列を前半と後半に分け、片側だけに含まれるペアを再帰で計算する。
後半の一次因子の積を $P_R(X)=\prod_{j\in R}(X-a_j)$ とすると、
左右をまたぐペアの積は $\prod_{i\in L}P_R(a_i)$。
前半の積木上で $P_R$ の剰余を伝播させ、その評価値を掛ける。
多点評価を分割の各階層で行うので、単独の多点評価に比べて対数因子が1個増える。
除数は常にモニックなので、係数環の逆元は使わない。

[Library Checker の提案 #1417](https://github.com/yosupo06/library-checker-problems/issues/1417) と同じ積。
提案の範囲は $N\le 2^{17}$。公式問題としての verify ではなく、独立テストで検証する。
