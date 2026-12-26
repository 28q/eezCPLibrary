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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/LineDeliveryPriceUpdates.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LineDeliveryPriceUpdates.hpp
  bundledCode: "#line 2 \"daily/algorithm/LineDeliveryPriceUpdates.hpp\"\n       \
    \      // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LineDeliveryPriceUpdates.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LineDeliveryPriceUpdates.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nclass LineDeliveryPriceUpdates {\n  using E = std::pair<std::int64_t,\
    \ int>;\n  using B = std::array<E, 2>;\n  static constexpr E inf() {\n    return\
    \ {std::numeric_limits<std::int64_t>::max(), std::numeric_limits<int>::max()};\n\
    \  }\n  int n_;\n  std::size_t cap_ = 1;\n  std::vector<B> t_;\n  void pull(std::size_t\
    \ p) {\n    for (int s = 0; s < 2; ++s) {\n      t_[p][s] = std::min(t_[2 * p][s],\
    \ t_[2 * p + 1][s]);\n    }\n  }\n  E query(std::size_t l, std::size_t r, int\
    \ side) const {\n    E v = inf();\n    for (l += cap_, r += cap_; l < r; l /=\
    \ 2, r /= 2) {\n      if (l & 1) {\n        v = std::min(v, t_[l++][side]);\n\
    \      }\n      if (r & 1) {\n        v = std::min(v, t_[--r][side]);\n      }\n\
    \    }\n    return v;\n  }\n  void check(int i) const {\n    if (i < 0 || i >=\
    \ n_) {\n      throw std::out_of_range(\"unknown location\");\n    }\n  }\n\n\
    public:\n  explicit LineDeliveryPriceUpdates(const std::vector<int> &a) {\n  \
    \  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2))\
    \ {\n      throw std::length_error(\"sequence too long\");\n    }\n    n_ = static_cast<int>(a.size());\n\
    \    while (cap_ < a.size()) {\n      cap_ *= 2;\n    }\n    t_.assign(2 * cap_,\
    \ B{inf(), inf()});\n    for (int i = 0; i < n_; ++i) {\n      t_[cap_ + i] =\
    \ B{E{std::int64_t(a[i]) - i, i}, E{std::int64_t(a[i]) + i, i}};\n    }\n    for\
    \ (std::size_t p = cap_; p-- > 1;) {\n      pull(p);\n    }\n  }\n  void set(int\
    \ i, int price) {\n    check(i);\n    std::size_t p = cap_ + i;\n    t_[p] = B{E{std::int64_t(price)\
    \ - i, i}, E{std::int64_t(price) + i, i}};\n    while (p > 1) {\n      p /= 2;\n\
    \      pull(p);\n    }\n  }\n  E cheapest(int j) const {\n    check(j);\n    auto\
    \ l = query(0, j + 1, 0), r = query(j, n_, 1);\n    l.first += j;\n    r.first\
    \ -= j;\n    return std::min(l, r);\n  }\n};\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LineDeliveryPriceUpdates.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LineDeliveryPriceUpdates.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nclass LineDeliveryPriceUpdates {\n  using E = std::pair<std::int64_t,\
    \ int>;\n  using B = std::array<E, 2>;\n  static constexpr E inf() {\n    return\
    \ {std::numeric_limits<std::int64_t>::max(), std::numeric_limits<int>::max()};\n\
    \  }\n  int n_;\n  std::size_t cap_ = 1;\n  std::vector<B> t_;\n  void pull(std::size_t\
    \ p) {\n    for (int s = 0; s < 2; ++s) {\n      t_[p][s] = std::min(t_[2 * p][s],\
    \ t_[2 * p + 1][s]);\n    }\n  }\n  E query(std::size_t l, std::size_t r, int\
    \ side) const {\n    E v = inf();\n    for (l += cap_, r += cap_; l < r; l /=\
    \ 2, r /= 2) {\n      if (l & 1) {\n        v = std::min(v, t_[l++][side]);\n\
    \      }\n      if (r & 1) {\n        v = std::min(v, t_[--r][side]);\n      }\n\
    \    }\n    return v;\n  }\n  void check(int i) const {\n    if (i < 0 || i >=\
    \ n_) {\n      throw std::out_of_range(\"unknown location\");\n    }\n  }\n\n\
    public:\n  explicit LineDeliveryPriceUpdates(const std::vector<int> &a) {\n  \
    \  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2))\
    \ {\n      throw std::length_error(\"sequence too long\");\n    }\n    n_ = static_cast<int>(a.size());\n\
    \    while (cap_ < a.size()) {\n      cap_ *= 2;\n    }\n    t_.assign(2 * cap_,\
    \ B{inf(), inf()});\n    for (int i = 0; i < n_; ++i) {\n      t_[cap_ + i] =\
    \ B{E{std::int64_t(a[i]) - i, i}, E{std::int64_t(a[i]) + i, i}};\n    }\n    for\
    \ (std::size_t p = cap_; p-- > 1;) {\n      pull(p);\n    }\n  }\n  void set(int\
    \ i, int price) {\n    check(i);\n    std::size_t p = cap_ + i;\n    t_[p] = B{E{std::int64_t(price)\
    \ - i, i}, E{std::int64_t(price) + i, i}};\n    while (p > 1) {\n      p /= 2;\n\
    \      pull(p);\n    }\n  }\n  E cheapest(int j) const {\n    check(j);\n    auto\
    \ l = query(0, j + 1, 0), r = query(j, n_, 1);\n    l.first += j;\n    r.first\
    \ -= j;\n    return std::min(l, r);\n  }\n};\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/LineDeliveryPriceUpdates.hpp
  requiredBy:
  - tests/sequence_transforms/range2_10.cpp
  timestamp: '2026-12-27 02:47:34+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/LineDeliveryPriceUpdates.hpp
layout: document
title: "\u5E97\u982D\u4FA1\u683C\u306E\u66F4\u65B0\u5F8C\u306B\u8DDD\u96E2\u8FBC\u307F\
  \u306E\u6700\u5B89\u6599\u91D1\u3068\u5E97\u8217\u3092\u7B54\u3048\u308B"
---

列の各位置に店舗がある。価格を一点ずつ変更しつつ、指定位置 $j$ への価格 $p_i+|i-j|$ が最小となる店舗を求める。

## API

`eez::daily::LineDeliveryPriceUpdates(a); set(i, price); cheapest(j)`

最安額と店舗の 0 始まりの添字。同点なら左の店。 価格は符号付き int。空の店舗列は構築できるが、有効な照会位置はない。無効添字は `out_of_range`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 構築時間・領域 $O(N)$、一点更新・照会 $O(\log N)$。

## 使用例

~~~cpp
#include "daily/algorithm/LineDeliveryPriceUpdates.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    LineDeliveryPriceUpdates p({7,2,8}); assert(p.cheapest(0).first==3); p.set(0,1); assert(p.cheapest(0).second==0);
}
~~~

## 成立する理由

左の店舗では $p_i-i+j$、右では $p_i+i-j$ になる。両形の最小値と添字をセグメント木に持ち、$j$ を境に左右から一回ずつ区間最小を集める。金額と添字の辞書順で同額時の規則を保てる。

**関連問題：** [CSES 2206](https://cses.fi/problemset/task/2206/)
