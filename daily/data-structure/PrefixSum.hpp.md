---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_prefix_and_imos.cpp
    title: tests/daily_prefix_and_imos.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/data-structure/PrefixSum.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/PrefixSum.hpp
  bundledCode: "#line 2 \"daily/data-structure/PrefixSum.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/PrefixSum.hpp.html\n\
    #include <cstddef>\n#include <limits>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\n\ntemplate<class T>\nclass PrefixSum {\n    std::vector<T>\
    \ prefix_{T{}};\n\npublic:\n    template<class U>\n    explicit PrefixSum(const\
    \ std::vector<U>& a) {\n        if (a.size() >= prefix_.max_size()) throw std::length_error(\"\
    PrefixSum too large\");\n        prefix_.reserve(a.size() + 1);\n        for (const\
    \ auto& x : a) {\n            T next = prefix_.back();\n            next += T(x);\n\
    \            prefix_.push_back(next);\n        }\n    }\n\n    std::size_t size()\
    \ const noexcept { return prefix_.size() - 1; }\n    T prefix_sum(std::size_t\
    \ r) const { return prefix_.at(r); }\n\n    T sum(std::size_t l, std::size_t r)\
    \ const {\n        if (l > r || r > size()) throw std::out_of_range(\"PrefixSum\
    \ range\");\n        T result = prefix_[r];\n        result -= prefix_[l];\n \
    \       return result;\n    }\n};\n\ntemplate<class T>\nclass PrefixSum2D {\n\
    \    std::size_t h_ = 0, w_ = 0;\n    std::vector<T> prefix_;\n\n    T at(std::size_t\
    \ y, std::size_t x) const { return prefix_[y * (w_ + 1) + x]; }\n\npublic:\n \
    \   template<class U>\n    explicit PrefixSum2D(const std::vector<std::vector<U>>&\
    \ a)\n        : h_(a.size()), w_(a.empty() ? 0 : a.front().size()) {\n       \
    \ for (const auto& row : a)\n            if (row.size() != w_) throw std::invalid_argument(\"\
    PrefixSum2D ragged matrix\");\n        const auto lim = std::numeric_limits<std::size_t>::max();\n\
    \        if (h_ == lim || w_ == lim || h_ + 1 > lim / (w_ + 1))\n            throw\
    \ std::length_error(\"PrefixSum2D too large\");\n        prefix_.assign((h_ +\
    \ 1) * (w_ + 1), T{});\n        for (std::size_t y = 0; y < h_; ++y) {\n     \
    \       T row{};\n            for (std::size_t x = 0; x < w_; ++x) {\n       \
    \         row += T(a[y][x]);\n                T value = at(y, x + 1);\n      \
    \          value += row;\n                prefix_[(y + 1) * (w_ + 1) + x + 1]\
    \ = value;\n            }\n        }\n    }\n\n    std::size_t height() const\
    \ noexcept { return h_; }\n    std::size_t width() const noexcept { return w_;\
    \ }\n\n    T prefix_sum(std::size_t y, std::size_t x) const {\n        if (y >\
    \ h_ || x > w_) throw std::out_of_range(\"PrefixSum2D prefix\");\n        return\
    \ at(y, x);\n    }\n\n    T sum(std::size_t y0, std::size_t x0, std::size_t y1,\
    \ std::size_t x1) const {\n        if (y0 > y1 || x0 > x1 || y1 > h_ || x1 > w_)\n\
    \            throw std::out_of_range(\"PrefixSum2D rectangle\");\n        if (y0\
    \ == y1 || x0 == x1) return T{};\n        T right = at(y1, x1);\n        right\
    \ -= at(y0, x1);\n        T left = at(y1, x0);\n        left -= at(y0, x0);\n\
    \        right -= left;\n        return right;\n    }\n};\n\ntemplate<class T>\
    \ PrefixSum(const std::vector<T>&) -> PrefixSum<T>;\ntemplate<class T> PrefixSum2D(const\
    \ std::vector<std::vector<T>>&) -> PrefixSum2D<T>;\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/PrefixSum.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/PrefixSum.hpp.html\n\
    #include <cstddef>\n#include <limits>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\n\ntemplate<class T>\nclass PrefixSum {\n    std::vector<T>\
    \ prefix_{T{}};\n\npublic:\n    template<class U>\n    explicit PrefixSum(const\
    \ std::vector<U>& a) {\n        if (a.size() >= prefix_.max_size()) throw std::length_error(\"\
    PrefixSum too large\");\n        prefix_.reserve(a.size() + 1);\n        for (const\
    \ auto& x : a) {\n            T next = prefix_.back();\n            next += T(x);\n\
    \            prefix_.push_back(next);\n        }\n    }\n\n    std::size_t size()\
    \ const noexcept { return prefix_.size() - 1; }\n    T prefix_sum(std::size_t\
    \ r) const { return prefix_.at(r); }\n\n    T sum(std::size_t l, std::size_t r)\
    \ const {\n        if (l > r || r > size()) throw std::out_of_range(\"PrefixSum\
    \ range\");\n        T result = prefix_[r];\n        result -= prefix_[l];\n \
    \       return result;\n    }\n};\n\ntemplate<class T>\nclass PrefixSum2D {\n\
    \    std::size_t h_ = 0, w_ = 0;\n    std::vector<T> prefix_;\n\n    T at(std::size_t\
    \ y, std::size_t x) const { return prefix_[y * (w_ + 1) + x]; }\n\npublic:\n \
    \   template<class U>\n    explicit PrefixSum2D(const std::vector<std::vector<U>>&\
    \ a)\n        : h_(a.size()), w_(a.empty() ? 0 : a.front().size()) {\n       \
    \ for (const auto& row : a)\n            if (row.size() != w_) throw std::invalid_argument(\"\
    PrefixSum2D ragged matrix\");\n        const auto lim = std::numeric_limits<std::size_t>::max();\n\
    \        if (h_ == lim || w_ == lim || h_ + 1 > lim / (w_ + 1))\n            throw\
    \ std::length_error(\"PrefixSum2D too large\");\n        prefix_.assign((h_ +\
    \ 1) * (w_ + 1), T{});\n        for (std::size_t y = 0; y < h_; ++y) {\n     \
    \       T row{};\n            for (std::size_t x = 0; x < w_; ++x) {\n       \
    \         row += T(a[y][x]);\n                T value = at(y, x + 1);\n      \
    \          value += row;\n                prefix_[(y + 1) * (w_ + 1) + x + 1]\
    \ = value;\n            }\n        }\n    }\n\n    std::size_t height() const\
    \ noexcept { return h_; }\n    std::size_t width() const noexcept { return w_;\
    \ }\n\n    T prefix_sum(std::size_t y, std::size_t x) const {\n        if (y >\
    \ h_ || x > w_) throw std::out_of_range(\"PrefixSum2D prefix\");\n        return\
    \ at(y, x);\n    }\n\n    T sum(std::size_t y0, std::size_t x0, std::size_t y1,\
    \ std::size_t x1) const {\n        if (y0 > y1 || x0 > x1 || y1 > h_ || x1 > w_)\n\
    \            throw std::out_of_range(\"PrefixSum2D rectangle\");\n        if (y0\
    \ == y1 || x0 == x1) return T{};\n        T right = at(y1, x1);\n        right\
    \ -= at(y0, x1);\n        T left = at(y1, x0);\n        left -= at(y0, x0);\n\
    \        right -= left;\n        return right;\n    }\n};\n\ntemplate<class T>\
    \ PrefixSum(const std::vector<T>&) -> PrefixSum<T>;\ntemplate<class T> PrefixSum2D(const\
    \ std::vector<std::vector<T>>&) -> PrefixSum2D<T>;\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/data-structure/PrefixSum.hpp
  requiredBy:
  - tests/daily_prefix_and_imos.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/data-structure/PrefixSum.hpp
layout: document
title: "\u7D2F\u7A4D\u548C\uFF081 \u6B21\u5143\u30FB2 \u6B21\u5143\uFF09"
---

## 与えられるもの

更新のない数列 $a$、または $H\times W$ の格子 $a$ が与えられます。
各照会では区間 $[l,r)$、または長方形 $[y_0,y_1)\times[x_0,x_1)$ が指定されます。

## 求めるもの

各照会について、指定範囲に含まれる要素の総和を求めます。
たとえば格子が $\bigl((1,2,3),(4,5,6)\bigr)$ なら、
行 $[0,2)$ と列 $[1,3)$ の長方形の和は $2+3+5+6=16$ です。

## API

- `PrefixSum(a)`：数列から構築。`prefix_sum(r)` で $[0,r)$、`sum(l,r)` で $[l,r)$ の和。`size()` は要素数。
- `PrefixSum2D(a)`：長方形の `vector<vector<U>>` から構築。`prefix_sum(y,x)` で左上から、`sum(y0,x0,y1,x1)` で任意の長方形の和。`height()`、`width()` は行数、列数。
- `PrefixSum<long long>(a)` / `PrefixSum2D<long long>(a)`：入力と別の累積型を指定。明示しなければ入力の要素型です。

## 制約

添字は $0$ 始まりで、終点を含みません。空の範囲の和はゼロです。
行ごとに列数が異なる入力は `std::invalid_argument`。行がなければ $0\times0$、空の行が $H$ 個あれば $H\times0$ と扱います。
半開範囲の逆順または範囲外の端点は、空区間でも `std::out_of_range`。
型 `T` の `T{}` は加法単位元で、加算・減算と中間結果を表現できる必要があります。

## 計算量

- 1 次元：構築と領域 $O(N)$、照会 $O(1)$。
- 2 次元：構築・領域 $O((H+1)(W+1))$、照会 $O(1)$。
  正の高さ・幅なら $O(HW)$。幅 $0$ でも、先頭行と各入力行の番兵を保持します。
