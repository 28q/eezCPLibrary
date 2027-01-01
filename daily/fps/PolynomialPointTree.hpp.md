---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: daily/fps/DifferenceProduct.hpp
    title: "\u6DFB\u5B57\u9806\u3092\u4FDD\u3063\u305F\u5168\u30DA\u30A2\u306E\u5DEE\
      \u306E\u7A4D (Difference Product)"
  - icon: ':warning:'
    path: daily/fps/PointPlan.hpp
    title: "\u591A\u70B9\u8A55\u4FA1\u30FB\u88DC\u9593\u30FB\u8EE2\u7F6E Vandermonde\u30FB\
      Cauchy \u884C\u5217"
  - icon: ':warning:'
    path: daily/fps/PolynomialMatrixProduct.hpp
    title: "\u591A\u9805\u5F0F\u4FC2\u6570\u306E\u7DDA\u5F62\u6F38\u5316\u5F0F\u30FB\
      \u591A\u9805\u5F0F\u884C\u5217\u306E\u9023\u7D9A\u7A4D"
  - icon: ':warning:'
    path: tests/daily_fps_points.cpp
    title: tests/daily_fps_points.cpp
  - icon: ':warning:'
    path: tests/daily_fps_steps.cpp
    title: tests/daily_fps_steps.cpp
  - icon: ':warning:'
    path: tests/difference_product.cpp
    title: tests/difference_product.cpp
  - icon: ':warning:'
    path: tests/difference_product_ring.cpp
    title: tests/difference_product_ring.cpp
  - icon: ':warning:'
    path: tests/polynomial_point_tree.cpp
    title: tests/polynomial_point_tree.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-fps/yosupo-multipoint-evaluation.test.cpp
    title: verify/verify-yosupo-fps/yosupo-multipoint-evaluation.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-fps/yosupo-polynomial-interpolation.test.cpp
    title: verify/verify-yosupo-fps/yosupo-polynomial-interpolation.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/fps/PolynomialPointTree.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/fps/PolynomialPointTree.hpp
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
    \ namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/fps/PolynomialPointTree.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/fps/PolynomialPointTree.hpp.html\n\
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
    \ namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/fps/PolynomialPointTree.hpp
  requiredBy:
  - tests/difference_product.cpp
  - tests/polynomial_point_tree.cpp
  - tests/difference_product_ring.cpp
  - tests/daily_fps_points.cpp
  - tests/daily_fps_steps.cpp
  - daily/fps/PolynomialMatrixProduct.hpp
  - daily/fps/DifferenceProduct.hpp
  - daily/fps/PointPlan.hpp
  timestamp: '2026-12-22 03:04:51+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-fps/yosupo-multipoint-evaluation.test.cpp
  - verify/verify-yosupo-fps/yosupo-polynomial-interpolation.test.cpp
documentation_of: daily/fps/PolynomialPointTree.hpp
layout: document
title: "\u591A\u9805\u5F0F\u306E\u7A4D\u6728\uFF08Product Tree\uFF09\u306B\u3088\u308B\
  \u591A\u70B9\u8A55\u4FA1\u30FB\u88DC\u9593"
---

固定した点列と多項式の係数列に対して、各点での値を求める。逆に、各点での値から所定の次数未満の多項式を求める。点の積木（product tree）を照会間で使い回せる。
係数は定数項から始まる昇順です。空の係数列はゼロ多項式を表します。

## API

- `PolynomialPointTree(points, zero, one, convolve)`：点列をコピーし、積木を構築します。
  `convolve(a, b)` は2つの `std::span<const T>` の畳み込みを返す const 呼び出し可能な関数です。
  返す `std::vector<T>` の長さは、末尾がゼロでも `a.size()+b.size()-1` としてください。
  実際に呼ばれたとき、長さが異なると `std::length_error` を送出します。短い積は組み込みの素朴な積を使います。
  空列の畳み込みは内部で処理します。係数型は可換環（`+`、`-`、`*`）を仮定します。
- `size()`：登録した点数。
- `product()` は全点の一次因子の積を返します。空積は 1 です。
- `difference_product()` は登録順のペア差の積 $\prod_{i<j}(x_i-x_j)$ を返します。
  時間 $O(M(n)\log^2 n)$、一時領域 $O(n)$（畳み込み領域を除く）。係数環の逆元は不要。詳細は [Difference Product](https://28q.github.io/eezCPLibrary/daily/fps/DifferenceProduct.hpp.html)。
- `weighted_sum(w)` は各点の一次因子を一つずつ除いた積の重み付き和を返します。重複点でも使えます。時間は補間と同じ上界です。
- `evaluate(coefficients)`：係数列を各登録点で評価し、元の点順に返します。重複点も利用でき、逆元は不要です。
- `interpolate(values, inverse)`：登録点で指定された値を取る、次数が点数未満の多項式を復元します。
  返す係数列の長さは点数と同じです。点を $x_i$、積を $P(X)=\prod_i(X-x_i)$ とすると、すべての $$P'(x_i)$$ が係数環で可逆である必要があります。体なら相異なる点で十分です。
  点が空でなければ `inverse(T)` を $$\prod_i P'(x_i)$$ に対して1回呼びます。補間値の個数が違うか、いずれかの $$P'(x_i)$$ が0なら `std::invalid_argument` を送出します。
  合成数法などで非零の非可逆元が含まれないことは、呼び出し側で保証してください。
  空の点列に空の入力を渡した場合は空を返します。

```cpp
#include "daily/convolution/ntt998.hpp"
#include "daily/fps/PolynomialPointTree.hpp"
#include <cassert>
#include <span>
#include <vector>

int main() {
    using namespace eez::daily;
    using ntt998::mint;
    const std::vector<mint> x{0, 2, 3}, f{4, 1, 5};
    const PolynomialPointTree tree(std::span<const mint>(x), mint(0), mint(1), ntt998::convolution);
    const auto y = tree.evaluate(f);
    assert(y[1] == 26);
    assert(tree.interpolate(y, [](mint e) { return e.inv(); }) == f);
}
```

## 計算量

点数を $n$、入力係数数を $L$、サイズ $k$ の畳み込み時間を $M(k)$ とします。
$M(k)/k$ が非減少かつ $n\ge2$ なら、構築・補間は $O(M(n)\log n)$、評価は $O(M(n)\log n+M(\max(n,L)))$。積木の保存は $O(n\log n)$。点が1個なら構築・補間は定数時間、評価は空でない係数列の長さに比例し、空の係数列では定数時間。
評価時にはこれに加えて、畳み込み作業領域を除き $O(n+L)$ の一時メモリを使います。点列が空なら構築・評価・空の値列の補間は定数時間です。

各節の多項式は、その節の点に対する `(X-x_i)` の積です。
評価はモニックな多項式による剰余を下に伝えます。反転すると除数の定数項が 1 なので、
商を Newton 法で計算する段でも係数の逆元は不要です。
補間では積を P として `y_i/P'(x_i)` をまとめて計算し、各節で左右の部分解に反対側の積を掛けて足します。

検証：[Multipoint Evaluation](https://judge.yosupo.jp/problem/multipoint_evaluation)、
[Polynomial Interpolation](https://judge.yosupo.jp/problem/polynomial_interpolation)。
