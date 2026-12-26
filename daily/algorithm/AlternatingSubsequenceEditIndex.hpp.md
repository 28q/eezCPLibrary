---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_10.cpp
    title: tests/sequence_transforms/range2_10.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingSubsequenceEditIndex.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AlternatingSubsequenceEditIndex.hpp
  bundledCode: "#line 2 \"daily/algorithm/AlternatingSubsequenceEditIndex.hpp\"\n\
    \             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AlternatingSubsequenceEditIndex.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingSubsequenceEditIndex.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nclass AlternatingSubsequenceEditIndex {\n  using L = std::int64_t;\n  using\
    \ B = std::array<std::array<L, 2>, 2>;\n  static constexpr L neg = std::numeric_limits<L>::min();\n\
    \  int n_;\n  std::size_t cap_ = 1;\n  std::vector<int> a_;\n  std::vector<B>\
    \ tree_;\n  static B identity() { return {std::array<L, 2>{0, neg}, std::array<L,\
    \ 2>{neg, 0}}; }\n  static B leaf(int x) { return {std::array<L, 2>{0, x}, std::array<L,\
    \ 2>{-L(x), 0}}; }\n  static B combine(const B &a, const B &b) {\n    B c;\n \
    \   for (int i = 0; i < 2; ++i) {\n      for (int j = 0; j < 2; ++j) {\n     \
    \   c[i][j] = neg;\n        for (int k = 0; k < 2; ++k) {\n          if (a[i][k]\
    \ != neg && b[k][j] != neg) {\n            c[i][j] = std::max(c[i][j], a[i][k]\
    \ + b[k][j]);\n          }\n        }\n      }\n    }\n    return c;\n  }\n  void\
    \ point(int i) const {\n    if (i < 0 || i >= n_) {\n      throw std::out_of_range(\"\
    invalid point\");\n    }\n  }\n\npublic:\n  explicit AlternatingSubsequenceEditIndex(const\
    \ std::vector<int> &a) : a_(a) {\n    if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n      throw std::length_error(\"sequence too long\");\n    }\n    n_\
    \ = static_cast<int>(a.size());\n    while (cap_ < a.size()) {\n      cap_ *=\
    \ 2;\n    }\n    tree_.assign(2 * cap_, identity());\n    for (int i = 0; i <\
    \ n_; ++i) {\n      tree_[cap_ + i] = leaf(a[i]);\n    }\n    for (std::size_t\
    \ i = cap_; i-- > 1;) {\n      tree_[i] = combine(tree_[2 * i], tree_[2 * i +\
    \ 1]);\n    }\n  }\n  void set(int i, int x) {\n    point(i);\n    a_[i] = x;\n\
    \    std::size_t p = cap_ + i;\n    tree_[p] = leaf(x);\n    while (p > 1) {\n\
    \      p /= 2;\n      tree_[p] = combine(tree_[2 * p], tree_[2 * p + 1]);\n  \
    \  }\n  }\n  void swap_points(int i, int j) {\n    point(i);\n    point(j);\n\
    \    int x = a_[i], y = a_[j];\n    set(i, y);\n    set(j, x);\n  }\n  L best(int\
    \ l, int r) const {\n    if (l < 0 || l > r || r > n_) {\n      throw std::out_of_range(\"\
    invalid range\");\n    }\n    B left = identity(), right = identity();\n    for\
    \ (std::size_t a = cap_ + l, b = cap_ + r; a < b; a /= 2, b /= 2) {\n      if\
    \ (a & 1) {\n        left = combine(left, tree_[a++]);\n      }\n      if (b &\
    \ 1) {\n        right = combine(tree_[--b], right);\n      }\n    }\n    auto\
    \ v = combine(left, right);\n    return std::max(v[0][0], v[0][1]);\n  }\n};\n\
    } // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AlternatingSubsequenceEditIndex.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingSubsequenceEditIndex.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nclass AlternatingSubsequenceEditIndex {\n  using L = std::int64_t;\n  using\
    \ B = std::array<std::array<L, 2>, 2>;\n  static constexpr L neg = std::numeric_limits<L>::min();\n\
    \  int n_;\n  std::size_t cap_ = 1;\n  std::vector<int> a_;\n  std::vector<B>\
    \ tree_;\n  static B identity() { return {std::array<L, 2>{0, neg}, std::array<L,\
    \ 2>{neg, 0}}; }\n  static B leaf(int x) { return {std::array<L, 2>{0, x}, std::array<L,\
    \ 2>{-L(x), 0}}; }\n  static B combine(const B &a, const B &b) {\n    B c;\n \
    \   for (int i = 0; i < 2; ++i) {\n      for (int j = 0; j < 2; ++j) {\n     \
    \   c[i][j] = neg;\n        for (int k = 0; k < 2; ++k) {\n          if (a[i][k]\
    \ != neg && b[k][j] != neg) {\n            c[i][j] = std::max(c[i][j], a[i][k]\
    \ + b[k][j]);\n          }\n        }\n      }\n    }\n    return c;\n  }\n  void\
    \ point(int i) const {\n    if (i < 0 || i >= n_) {\n      throw std::out_of_range(\"\
    invalid point\");\n    }\n  }\n\npublic:\n  explicit AlternatingSubsequenceEditIndex(const\
    \ std::vector<int> &a) : a_(a) {\n    if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n      throw std::length_error(\"sequence too long\");\n    }\n    n_\
    \ = static_cast<int>(a.size());\n    while (cap_ < a.size()) {\n      cap_ *=\
    \ 2;\n    }\n    tree_.assign(2 * cap_, identity());\n    for (int i = 0; i <\
    \ n_; ++i) {\n      tree_[cap_ + i] = leaf(a[i]);\n    }\n    for (std::size_t\
    \ i = cap_; i-- > 1;) {\n      tree_[i] = combine(tree_[2 * i], tree_[2 * i +\
    \ 1]);\n    }\n  }\n  void set(int i, int x) {\n    point(i);\n    a_[i] = x;\n\
    \    std::size_t p = cap_ + i;\n    tree_[p] = leaf(x);\n    while (p > 1) {\n\
    \      p /= 2;\n      tree_[p] = combine(tree_[2 * p], tree_[2 * p + 1]);\n  \
    \  }\n  }\n  void swap_points(int i, int j) {\n    point(i);\n    point(j);\n\
    \    int x = a_[i], y = a_[j];\n    set(i, y);\n    set(j, x);\n  }\n  L best(int\
    \ l, int r) const {\n    if (l < 0 || l > r || r > n_) {\n      throw std::out_of_range(\"\
    invalid range\");\n    }\n    B left = identity(), right = identity();\n    for\
    \ (std::size_t a = cap_ + l, b = cap_ + r; a < b; a /= 2, b /= 2) {\n      if\
    \ (a & 1) {\n        left = combine(left, tree_[a++]);\n      }\n      if (b &\
    \ 1) {\n        right = combine(tree_[--b], right);\n      }\n    }\n    auto\
    \ v = combine(left, right);\n    return std::max(v[0][0], v[0][1]);\n  }\n};\n\
    } // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/AlternatingSubsequenceEditIndex.hpp
  requiredBy:
  - tests/sequence_transforms/range2_10.cpp
  timestamp: '2026-12-27 02:47:34+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/AlternatingSubsequenceEditIndex.hpp
layout: document
title: "\u70B9\u66F4\u65B0\u3084\u4EA4\u63DB\u5F8C\u306E\u4EA4\u4EE3\u7B26\u53F7\u90E8\
  \u5206\u5217\u306E\u6700\u5927\u5024\u3092\u5373\u7B54\u3059\u308B"
---

整数列の一点を変更または二点を交換する。任意の半開区間から一部の点を順に選び、最初を正、以降正負を交互につけて作る和の最大値を求める。

## API

`eez::daily::AlternatingSubsequenceEditIndex(a); set(i,x); swap_points(i,j); best(l,r)`

更新後の区間の最大交代和。何も選ばない得点 0 を許す。 値は符号付き int。全入力範囲で得点は 64-bit に収まる。範囲外は `out_of_range`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 構築時間・領域 $O(N)$、更新・区間照会 $O(\log N)$。

## 使用例

~~~cpp
#include "daily/algorithm/AlternatingSubsequenceEditIndex.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    AlternatingSubsequenceEditIndex p({4,2,5,3}); assert(p.best(0,4)==7); p.set(2,-5); assert(p.best(0,4)==12);
}
~~~

## 成立する理由

必要な次の符号（正か負か）を二状態とし、区間通過前後の符号ごとの最良得点を $2\times2$ 表に記録する。葉では飛ばすか一度採るかの二通り。隣接区間の表は間の符号を二通り比較して順序通りに結合できる。

**関連問題：** [CF1420C2](https://codeforces.com/problemset/problem/1420/C2)
