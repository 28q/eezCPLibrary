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
    - https://28q.github.io/eezCPLibrary/daily/data-structure/DifferenceArray.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/DifferenceArray.hpp
  bundledCode: "#line 2 \"daily/data-structure/DifferenceArray.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/DifferenceArray.hpp.html\n\
    #include <cstddef>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\ntemplate<class T>\nclass DifferenceArray {\n    std::vector<T> diff_;\n\
    \npublic:\n    explicit DifferenceArray(std::size_t n) : diff_(n, T{}) {}\n  \
    \  std::size_t size() const noexcept { return diff_.size(); }\n\n    void add(std::size_t\
    \ l, std::size_t r, const T& value) {\n        if (l > r || r > size()) throw\
    \ std::out_of_range(\"DifferenceArray range\");\n        if (l == r) return;\n\
    \        diff_[l] += value;\n        if (r < size()) diff_[r] -= value;\n    }\n\
    \n    std::vector<T> materialize() const {\n        auto result = diff_;\n   \
    \     for (std::size_t i = 1; i < size(); ++i) result[i] += result[i - 1];\n \
    \       return result;\n    }\n};\n\ntemplate<class T>\nclass DifferenceArray2D\
    \ {\n    std::size_t w_;\n    std::vector<std::vector<T>> diff_;\n\npublic:\n\
    \    DifferenceArray2D(std::size_t h, std::size_t w) : w_(w), diff_(h) {\n   \
    \     for (auto& row : diff_) row.resize(w_, T{});\n    }\n\n    std::size_t height()\
    \ const noexcept { return diff_.size(); }\n    std::size_t width() const noexcept\
    \ { return w_; }\n\n    void add(std::size_t y0, std::size_t x0, std::size_t y1,\
    \ std::size_t x1, const T& value) {\n        if (y0 > y1 || x0 > x1 || y1 > height()\
    \ || x1 > width())\n            throw std::out_of_range(\"DifferenceArray2D rectangle\"\
    );\n        if (y0 == y1 || x0 == x1) return;\n        diff_[y0][x0] += value;\n\
    \        if (x1 < width()) diff_[y0][x1] -= value;\n        if (y1 < height())\
    \ {\n            diff_[y1][x0] -= value;\n            if (x1 < width()) diff_[y1][x1]\
    \ += value;\n        }\n    }\n\n    std::vector<std::vector<T>> materialize()\
    \ const {\n        auto result = diff_;\n        for (std::size_t y = 0; y < height();\
    \ ++y)\n            for (std::size_t x = 1; x < width(); ++x) result[y][x] +=\
    \ result[y][x - 1];\n        for (std::size_t y = 1; y < height(); ++y)\n    \
    \        for (std::size_t x = 0; x < width(); ++x) result[y][x] += result[y -\
    \ 1][x];\n        return result;\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/DifferenceArray.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/DifferenceArray.hpp.html\n\
    #include <cstddef>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\ntemplate<class T>\nclass DifferenceArray {\n    std::vector<T> diff_;\n\
    \npublic:\n    explicit DifferenceArray(std::size_t n) : diff_(n, T{}) {}\n  \
    \  std::size_t size() const noexcept { return diff_.size(); }\n\n    void add(std::size_t\
    \ l, std::size_t r, const T& value) {\n        if (l > r || r > size()) throw\
    \ std::out_of_range(\"DifferenceArray range\");\n        if (l == r) return;\n\
    \        diff_[l] += value;\n        if (r < size()) diff_[r] -= value;\n    }\n\
    \n    std::vector<T> materialize() const {\n        auto result = diff_;\n   \
    \     for (std::size_t i = 1; i < size(); ++i) result[i] += result[i - 1];\n \
    \       return result;\n    }\n};\n\ntemplate<class T>\nclass DifferenceArray2D\
    \ {\n    std::size_t w_;\n    std::vector<std::vector<T>> diff_;\n\npublic:\n\
    \    DifferenceArray2D(std::size_t h, std::size_t w) : w_(w), diff_(h) {\n   \
    \     for (auto& row : diff_) row.resize(w_, T{});\n    }\n\n    std::size_t height()\
    \ const noexcept { return diff_.size(); }\n    std::size_t width() const noexcept\
    \ { return w_; }\n\n    void add(std::size_t y0, std::size_t x0, std::size_t y1,\
    \ std::size_t x1, const T& value) {\n        if (y0 > y1 || x0 > x1 || y1 > height()\
    \ || x1 > width())\n            throw std::out_of_range(\"DifferenceArray2D rectangle\"\
    );\n        if (y0 == y1 || x0 == x1) return;\n        diff_[y0][x0] += value;\n\
    \        if (x1 < width()) diff_[y0][x1] -= value;\n        if (y1 < height())\
    \ {\n            diff_[y1][x0] -= value;\n            if (x1 < width()) diff_[y1][x1]\
    \ += value;\n        }\n    }\n\n    std::vector<std::vector<T>> materialize()\
    \ const {\n        auto result = diff_;\n        for (std::size_t y = 0; y < height();\
    \ ++y)\n            for (std::size_t x = 1; x < width(); ++x) result[y][x] +=\
    \ result[y][x - 1];\n        for (std::size_t y = 1; y < height(); ++y)\n    \
    \        for (std::size_t x = 0; x < width(); ++x) result[y][x] += result[y -\
    \ 1][x];\n        return result;\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/data-structure/DifferenceArray.hpp
  requiredBy:
  - tests/daily_prefix_and_imos.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/data-structure/DifferenceArray.hpp
layout: document
title: "\u3044\u3082\u3059\u6CD5\uFF081 \u6B21\u5143\u30FB2 \u6B21\u5143\uFF09"
---

## 与えられるもの

初期値がゼロの数列、または $H\times W$ の格子と、加算の列が与えられます。
各加算では区間 $[l,r)$、または長方形 $[y_0,y_1)\times[x_0,x_1)$ と値 $v$ が指定されます。

## 求めるもの

指定された各要素に $v$ を加えたとき、すべての加算後の数列または格子を求めます。
途中の区間和が不要で、最後に各位置の合計や重なり数を集計する場合に使えます。

## API

- `DifferenceArray<T>(n)`：長さ $n$ のゼロ列。`add(l,r,v)` で区間加算。`size()` は要素数。
- `DifferenceArray2D<T>(h,w)`：$h\times w$ のゼロ格子。`add(y0,x0,y1,x1,v)` で長方形加算。`height()`、`width()` は行数、列数。
- `materialize()`：現時点の全要素を返します。内部の差分は保持され、呼び出し後も加算できます。

## 制約

添字は $0$ 始まりで、空の範囲への操作は何もしません。逆順や範囲外の端点は、空の範囲でも `std::out_of_range`。
高さ $0$ でも `width()` は指定幅を返し、`materialize()` は行のない配列を返します。
型 `T` の `T{}` は加法単位元で、加算・減算と中間結果を表現できる必要があります。
符号なし整数では、値を型の法で折り返した結果を求めます。

## 計算量

- 加算は 1 次元・2 次元ともに $O(1)$。
- 構築・領域・復元は 1 次元で $O(N)$、2 次元で $O(HW+H)$（$H=0$ は定数）。
  幅が $0$ でも $H$ 個の空行を保持し、復元結果にも含めます。
