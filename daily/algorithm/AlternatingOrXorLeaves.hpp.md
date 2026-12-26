---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_06.cpp
    title: tests/sequence_transforms/range2_06.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingOrXorLeaves.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AlternatingOrXorLeaves.hpp
  bundledCode: "#line 2 \"daily/algorithm/AlternatingOrXorLeaves.hpp\"\n         \
    \    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AlternatingOrXorLeaves.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingOrXorLeaves.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nclass AlternatingOrXorLeaves {\n  int n_;\n  std::vector<std::uint32_t> t_;\n\
    \npublic:\n  explicit AlternatingOrXorLeaves(const std::vector<std::uint32_t>\
    \ &a) {\n    if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n      throw std::length_error(\"sequence too long\");\n    }\n    if\
    \ (!std::has_single_bit(a.size())) {\n      throw std::invalid_argument(\"length\
    \ must be a positive power of two\");\n    }\n    n_ = static_cast<int>(a.size());\n\
    \    t_.resize(2 * a.size());\n    std::copy(a.begin(), a.end(), t_.begin() +\
    \ n_);\n    bool is_or = true;\n    for (int width = n_ / 2; width; width /= 2)\
    \ {\n      for (int i = width; i < 2 * width; ++i) {\n        t_[i] = is_or ?\
    \ (t_[2 * i] | t_[2 * i + 1]) : (t_[2 * i] ^ t_[2 * i + 1]);\n      }\n      is_or\
    \ = !is_or;\n    }\n  }\n  std::uint32_t assign(int i, std::uint32_t x) {\n  \
    \  if (i < 0 || i >= n_) {\n      throw std::out_of_range(\"invalid leaf\");\n\
    \    }\n    int j = n_ + i;\n    t_[j] = x;\n    bool is_or = true;\n    while\
    \ (j > 1) {\n      j /= 2;\n      t_[j] = is_or ? (t_[2 * j] | t_[2 * j + 1])\
    \ : (t_[2 * j] ^ t_[2 * j + 1]);\n      is_or = !is_or;\n    }\n    return value();\n\
    \  }\n  std::uint32_t value() const { return t_[1]; }\n};\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AlternatingOrXorLeaves.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingOrXorLeaves.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nclass AlternatingOrXorLeaves {\n  int n_;\n  std::vector<std::uint32_t> t_;\n\
    \npublic:\n  explicit AlternatingOrXorLeaves(const std::vector<std::uint32_t>\
    \ &a) {\n    if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n      throw std::length_error(\"sequence too long\");\n    }\n    if\
    \ (!std::has_single_bit(a.size())) {\n      throw std::invalid_argument(\"length\
    \ must be a positive power of two\");\n    }\n    n_ = static_cast<int>(a.size());\n\
    \    t_.resize(2 * a.size());\n    std::copy(a.begin(), a.end(), t_.begin() +\
    \ n_);\n    bool is_or = true;\n    for (int width = n_ / 2; width; width /= 2)\
    \ {\n      for (int i = width; i < 2 * width; ++i) {\n        t_[i] = is_or ?\
    \ (t_[2 * i] | t_[2 * i + 1]) : (t_[2 * i] ^ t_[2 * i + 1]);\n      }\n      is_or\
    \ = !is_or;\n    }\n  }\n  std::uint32_t assign(int i, std::uint32_t x) {\n  \
    \  if (i < 0 || i >= n_) {\n      throw std::out_of_range(\"invalid leaf\");\n\
    \    }\n    int j = n_ + i;\n    t_[j] = x;\n    bool is_or = true;\n    while\
    \ (j > 1) {\n      j /= 2;\n      t_[j] = is_or ? (t_[2 * j] | t_[2 * j + 1])\
    \ : (t_[2 * j] ^ t_[2 * j + 1]);\n      is_or = !is_or;\n    }\n    return value();\n\
    \  }\n  std::uint32_t value() const { return t_[1]; }\n};\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/AlternatingOrXorLeaves.hpp
  requiredBy:
  - tests/sequence_transforms/range2_06.cpp
  timestamp: '2026-12-27 02:11:50+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/AlternatingOrXorLeaves.hpp
layout: document
title: "\u5404\u6BB5\u3067 OR \u3068 XOR \u304C\u4EA4\u66FF\u3059\u308B\u5217\u6298\
  \u308A\u7573\u307F\u3092\u4E00\u70B9\u66F4\u65B0\u3059\u308B"
---

長さが 2 のべき乗の列について、隣接二項の OR、次の段では XOR、以後交互に折り畳んで一値にする。元の一点を書き換えた直後の結果を求める。

## API

`eez::daily::AlternatingOrXorLeaves(a); assign(i,x); value()`

各更新後の根の値。`value()` は書き換えなしの値。 値は `uint32_t`。空列・二冪以外は `invalid_argument`、不正添字は `out_of_range`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 構築時間・領域 $O(N)$、一点更新 $O(\log N)$、値の参照 $O(1)$。

## 使用例

~~~cpp
#include "daily/algorithm/AlternatingOrXorLeaves.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    AlternatingOrXorLeaves p({1,2,3,4}); assert(p.value()==4 && p.assign(0,4)==1);
}
~~~

## 成立する理由

各段のノードに、その下の連続した葉を問題指定の順に折り畳んだ値を保持する。書き換えた葉から根までの祖先以外は変わらない。葉の直上の OR から演算を切り替えて再計算すれば不変条件が戻る。

**関連問題：** [CF339D](https://codeforces.com/problemset/problem/339/D)
