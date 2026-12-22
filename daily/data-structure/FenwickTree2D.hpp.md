---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_range_collections.cpp
    title: tests/daily_range_collections.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/data-structure/FenwickTree2D.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/FenwickTree2D.hpp
  bundledCode: "#line 2 \"daily/data-structure/FenwickTree2D.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/FenwickTree2D.hpp.html\n\
    #include <cstddef>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\ntemplate<class T>\nclass FenwickTree2D {\n    using S = std::size_t;\n\
    \    S h_, w_;\n    std::vector<T> a_;\n\n    static S lowbit(S i) { return i\
    \ & (S(0) - i); }\n    T& cell(S y, S x) { return a_[(y - 1) * w_ + x - 1]; }\n\
    \    const T& cell(S y, S x) const { return a_[(y - 1) * w_ + x - 1]; }\n\npublic:\n\
    \    FenwickTree2D(S height, S width) : h_(height), w_(width) {\n        if (w_\
    \ && h_ > a_.max_size() / w_) throw std::length_error(\"FenwickTree2D dimensions\"\
    );\n        a_.resize(h_ * w_);\n    }\n    explicit FenwickTree2D(const std::vector<std::vector<T>>&\
    \ grid)\n        : FenwickTree2D(grid.size(), grid.empty() ? 0 : grid.front().size())\
    \ {\n        for (S y = 0; y < h_; ++y) {\n            if (grid[y].size() != w_)\
    \ throw std::invalid_argument(\"FenwickTree2D ragged input\");\n            for\
    \ (S x = 0; x < w_; ++x) cell(y + 1, x + 1) = grid[y][x];\n        }\n       \
    \ if (a_.empty()) return;\n        for (S x = 1; x <= w_; ++x)\n            if\
    \ (lowbit(x) <= w_ - x)\n                for (S y = 1; y <= h_; ++y) cell(y, x\
    \ + lowbit(x)) += cell(y, x);\n        for (S y = 1; y <= h_; ++y)\n         \
    \   if (lowbit(y) <= h_ - y)\n                for (S x = 1; x <= w_; ++x) cell(y\
    \ + lowbit(y), x) += cell(y, x);\n    }\n    S height() const { return h_; }\n\
    \    S width() const { return w_; }\n    void add(S y, S x, const T& delta) {\n\
    \        if (y >= h_ || x >= w_) throw std::out_of_range(\"FenwickTree2D cell\"\
    );\n        for (S i = y + 1;; i += lowbit(i)) {\n            for (S j = x + 1;;\
    \ j += lowbit(j)) {\n                cell(i, j) += delta;\n                if\
    \ (lowbit(j) > w_ - j) break;\n            }\n            if (lowbit(i) > h_ -\
    \ i) break;\n        }\n    }\n    T prefix_sum(S y, S x) const {\n        if\
    \ (y > h_ || x > w_) throw std::out_of_range(\"FenwickTree2D prefix\");\n    \
    \    T out{};\n        if (!x) return out;\n        for (S i = y; i; i -= lowbit(i))\n\
    \            for (S j = x; j; j -= lowbit(j)) out += cell(i, j);\n        return\
    \ out;\n    }\n    T sum(S y0, S x0, S y1, S x1) const {\n        if (y0 > y1\
    \ || x0 > x1) throw std::out_of_range(\"FenwickTree2D rectangle\");\n        return\
    \ (prefix_sum(y1, x1) - prefix_sum(y0, x1))\n             - (prefix_sum(y1, x0)\
    \ - prefix_sum(y0, x0));\n    }\n    T get(S y, S x) const {\n        if (y >=\
    \ h_ || x >= w_) throw std::out_of_range(\"FenwickTree2D cell\");\n        return\
    \ sum(y, x, y + 1, x + 1);\n    }\n    void set(S y, S x, const T& value) { add(y,\
    \ x, value - get(y, x)); }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/FenwickTree2D.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/FenwickTree2D.hpp.html\n\
    #include <cstddef>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\ntemplate<class T>\nclass FenwickTree2D {\n    using S = std::size_t;\n\
    \    S h_, w_;\n    std::vector<T> a_;\n\n    static S lowbit(S i) { return i\
    \ & (S(0) - i); }\n    T& cell(S y, S x) { return a_[(y - 1) * w_ + x - 1]; }\n\
    \    const T& cell(S y, S x) const { return a_[(y - 1) * w_ + x - 1]; }\n\npublic:\n\
    \    FenwickTree2D(S height, S width) : h_(height), w_(width) {\n        if (w_\
    \ && h_ > a_.max_size() / w_) throw std::length_error(\"FenwickTree2D dimensions\"\
    );\n        a_.resize(h_ * w_);\n    }\n    explicit FenwickTree2D(const std::vector<std::vector<T>>&\
    \ grid)\n        : FenwickTree2D(grid.size(), grid.empty() ? 0 : grid.front().size())\
    \ {\n        for (S y = 0; y < h_; ++y) {\n            if (grid[y].size() != w_)\
    \ throw std::invalid_argument(\"FenwickTree2D ragged input\");\n            for\
    \ (S x = 0; x < w_; ++x) cell(y + 1, x + 1) = grid[y][x];\n        }\n       \
    \ if (a_.empty()) return;\n        for (S x = 1; x <= w_; ++x)\n            if\
    \ (lowbit(x) <= w_ - x)\n                for (S y = 1; y <= h_; ++y) cell(y, x\
    \ + lowbit(x)) += cell(y, x);\n        for (S y = 1; y <= h_; ++y)\n         \
    \   if (lowbit(y) <= h_ - y)\n                for (S x = 1; x <= w_; ++x) cell(y\
    \ + lowbit(y), x) += cell(y, x);\n    }\n    S height() const { return h_; }\n\
    \    S width() const { return w_; }\n    void add(S y, S x, const T& delta) {\n\
    \        if (y >= h_ || x >= w_) throw std::out_of_range(\"FenwickTree2D cell\"\
    );\n        for (S i = y + 1;; i += lowbit(i)) {\n            for (S j = x + 1;;\
    \ j += lowbit(j)) {\n                cell(i, j) += delta;\n                if\
    \ (lowbit(j) > w_ - j) break;\n            }\n            if (lowbit(i) > h_ -\
    \ i) break;\n        }\n    }\n    T prefix_sum(S y, S x) const {\n        if\
    \ (y > h_ || x > w_) throw std::out_of_range(\"FenwickTree2D prefix\");\n    \
    \    T out{};\n        if (!x) return out;\n        for (S i = y; i; i -= lowbit(i))\n\
    \            for (S j = x; j; j -= lowbit(j)) out += cell(i, j);\n        return\
    \ out;\n    }\n    T sum(S y0, S x0, S y1, S x1) const {\n        if (y0 > y1\
    \ || x0 > x1) throw std::out_of_range(\"FenwickTree2D rectangle\");\n        return\
    \ (prefix_sum(y1, x1) - prefix_sum(y0, x1))\n             - (prefix_sum(y1, x0)\
    \ - prefix_sum(y0, x0));\n    }\n    T get(S y, S x) const {\n        if (y >=\
    \ h_ || x >= w_) throw std::out_of_range(\"FenwickTree2D cell\");\n        return\
    \ sum(y, x, y + 1, x + 1);\n    }\n    void set(S y, S x, const T& value) { add(y,\
    \ x, value - get(y, x)); }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/data-structure/FenwickTree2D.hpp
  requiredBy:
  - tests/daily_range_collections.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/data-structure/FenwickTree2D.hpp
layout: document
title: "2\u6B21\u5143 Fenwick \u6728\uFF08\u5BC6\u306A\u683C\u5B50\uFF09"
---

縦 $H$、横 $W$ の格子に対して、点の値を更新し、指定された半開長方形の総和を求める。

## API

- `FenwickTree2D<T>(H,W)`：全要素が $0$ の格子を構築。
  `FenwickTree2D(grid)`：既存の行列から構築。行がなければ $0\times0$ と扱います。
  `height()`、`width()` は行数・列数。
- `add(y,x,delta)` / `set(y,x,v)`：点加算・代入。`get(y,x)`：点取得。
- `prefix_sum(y,x)`：$[0,y)\times[0,x)$、`sum(y0,x0,y1,x1)`：$[y_0,y_1)\times[x_0,x_1)$ の和。

行・列とも $0$ 始まり。$T{}$ は加法単位元で、加算は可換・結合的であること。差を取れる可換群の演算を使い、加減算の中間値も表現可能とする。順序に依存する積には使えない。
長方形が空なら和は単位元。添字は引数順に「行、列」。範囲外の添字や逆順区間は std::out_of_range、幅の異なる入力行は std::invalid_argument。
疎な点だけを扱う場合は登録式の `RegisteredFenwick2D` を参照。

## 計算量

構築・領域は $O(HW)$。ただし幅 $0$ の行列を渡した場合は、各行の検査に $O(H)$ 時間を使います。
更新・取得・照会は $O(\log H\log W)$。長さ1の軸ではその因子を1とする。空の格子では、有効な和の照会は定数時間。
