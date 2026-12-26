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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RecurrenceRangeAddSum.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RecurrenceRangeAddSum.hpp
  bundledCode: "#line 2 \"daily/algorithm/RecurrenceRangeAddSum.hpp\"\n          \
    \   // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RecurrenceRangeAddSum.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RecurrenceRangeAddSum.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nclass RecurrenceRangeAddSum {\n  using B = std::array<int, 2>;\n  int n_,\
    \ m_;\n  std::vector<B> basis_, prefix_, lazy_;\n  std::vector<int> tree_;\n \
    \ int norm(std::int64_t v) const {\n    v %= m_;\n    return static_cast<int>(v\
    \ < 0 ? v + m_ : v);\n  }\n  int dot(B a, B b) const {\n    return static_cast<int>((std::int64_t(a[0])\
    \ * b[0] + std::int64_t(a[1]) * b[1]) % m_);\n  }\n  void plus(B &a, B b) {\n\
    \    for (int s = 0; s < 2; ++s) {\n      a[s] = norm(std::int64_t(a[s]) + b[s]);\n\
    \    }\n  }\n  B shift(B e, int d) const { return {dot(e, basis_[d]), dot(e, basis_[d\
    \ + 1])}; }\n  void apply(std::size_t p, int l, int r, B v) {\n    tree_[p] =\
    \ norm(std::int64_t(tree_[p]) + dot(v, prefix_[r - l]));\n    plus(lazy_[p], v);\n\
    \  }\n  void push(std::size_t p, int l, int r) {\n    if (r - l <= 1 || (!lazy_[p][0]\
    \ && !lazy_[p][1])) {\n      return;\n    }\n    int m = l + (r - l) / 2;\n  \
    \  apply(2 * p, l, m, lazy_[p]);\n    apply(2 * p + 1, m, r, shift(lazy_[p], m\
    \ - l));\n    lazy_[p] = {0, 0};\n  }\n  void pull(std::size_t p) { tree_[p] =\
    \ norm(std::int64_t(tree_[2 * p]) + tree_[2 * p + 1]); }\n  void build(std::size_t\
    \ p, int l, int r, const std::vector<int> &a) {\n    if (r - l == 1) {\n     \
    \ tree_[p] = norm(a[l]);\n      return;\n    }\n    int m = l + (r - l) / 2;\n\
    \    build(2 * p, l, m, a);\n    build(2 * p + 1, m, r, a);\n    pull(p);\n  }\n\
    \  void update(std::size_t p, int l, int r, int ql, int qr, B v) {\n    if (qr\
    \ <= l || r <= ql) {\n      return;\n    }\n    if (ql <= l && r <= qr) {\n  \
    \    apply(p, l, r, shift(v, l - ql));\n      return;\n    }\n    push(p, l, r);\n\
    \    int m = l + (r - l) / 2;\n    update(2 * p, l, m, ql, qr, v);\n    update(2\
    \ * p + 1, m, r, ql, qr, v);\n    pull(p);\n  }\n  int query(std::size_t p, int\
    \ l, int r, int ql, int qr) {\n    if (qr <= l || r <= ql) {\n      return 0;\n\
    \    }\n    if (ql <= l && r <= qr) {\n      return tree_[p];\n    }\n    push(p,\
    \ l, r);\n    int m = l + (r - l) / 2;\n    return norm(std::int64_t(query(2 *\
    \ p, l, m, ql, qr)) + query(2 * p + 1, m, r, ql, qr));\n  }\n  void check(int\
    \ l, int r) const {\n    if (l < 0 || l > r || r > n_) {\n      throw std::out_of_range(\"\
    invalid interval\");\n    }\n  }\n\npublic:\n  RecurrenceRangeAddSum(const std::vector<int>\
    \ &a, int u, int v, int mod) : m_(mod) {\n    if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n      throw std::length_error(\"sequence too long\");\n    }\n    if\
    \ (m_ <= 0) {\n      throw std::invalid_argument(\"nonpositive modulus\");\n \
    \   }\n    n_ = static_cast<int>(a.size());\n    basis_.resize(a.size() + 2);\n\
    \    prefix_.resize(a.size() + 1);\n    basis_[0] = {1 % m_, 0};\n    basis_[1]\
    \ = {0, 1 % m_};\n    int cu = norm(u), cv = norm(v);\n    for (int i = 0; i <\
    \ n_; ++i) {\n      for (int s = 0; s < 2; ++s) {\n        basis_[i + 2][s] =\
    \ dot({cu, cv}, {basis_[i][s], basis_[i + 1][s]});\n      }\n      prefix_[i +\
    \ 1] = prefix_[i];\n      plus(prefix_[i + 1], basis_[i]);\n    }\n    if (n_)\
    \ {\n      tree_.resize(4 * a.size());\n      lazy_.resize(4 * a.size());\n  \
    \    build(1, 0, n_, a);\n    }\n  }\n  void add(int l, int r, int first, int\
    \ second) {\n    check(l, r);\n    if (l < r) {\n      update(1, 0, n_, l, r,\
    \ {norm(first), norm(second)});\n    }\n  }\n  int sum(int l, int r) {\n    check(l,\
    \ r);\n    return l == r ? 0 : query(1, 0, n_, l, r);\n  }\n};\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RecurrenceRangeAddSum.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RecurrenceRangeAddSum.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nclass RecurrenceRangeAddSum {\n  using B = std::array<int, 2>;\n  int n_,\
    \ m_;\n  std::vector<B> basis_, prefix_, lazy_;\n  std::vector<int> tree_;\n \
    \ int norm(std::int64_t v) const {\n    v %= m_;\n    return static_cast<int>(v\
    \ < 0 ? v + m_ : v);\n  }\n  int dot(B a, B b) const {\n    return static_cast<int>((std::int64_t(a[0])\
    \ * b[0] + std::int64_t(a[1]) * b[1]) % m_);\n  }\n  void plus(B &a, B b) {\n\
    \    for (int s = 0; s < 2; ++s) {\n      a[s] = norm(std::int64_t(a[s]) + b[s]);\n\
    \    }\n  }\n  B shift(B e, int d) const { return {dot(e, basis_[d]), dot(e, basis_[d\
    \ + 1])}; }\n  void apply(std::size_t p, int l, int r, B v) {\n    tree_[p] =\
    \ norm(std::int64_t(tree_[p]) + dot(v, prefix_[r - l]));\n    plus(lazy_[p], v);\n\
    \  }\n  void push(std::size_t p, int l, int r) {\n    if (r - l <= 1 || (!lazy_[p][0]\
    \ && !lazy_[p][1])) {\n      return;\n    }\n    int m = l + (r - l) / 2;\n  \
    \  apply(2 * p, l, m, lazy_[p]);\n    apply(2 * p + 1, m, r, shift(lazy_[p], m\
    \ - l));\n    lazy_[p] = {0, 0};\n  }\n  void pull(std::size_t p) { tree_[p] =\
    \ norm(std::int64_t(tree_[2 * p]) + tree_[2 * p + 1]); }\n  void build(std::size_t\
    \ p, int l, int r, const std::vector<int> &a) {\n    if (r - l == 1) {\n     \
    \ tree_[p] = norm(a[l]);\n      return;\n    }\n    int m = l + (r - l) / 2;\n\
    \    build(2 * p, l, m, a);\n    build(2 * p + 1, m, r, a);\n    pull(p);\n  }\n\
    \  void update(std::size_t p, int l, int r, int ql, int qr, B v) {\n    if (qr\
    \ <= l || r <= ql) {\n      return;\n    }\n    if (ql <= l && r <= qr) {\n  \
    \    apply(p, l, r, shift(v, l - ql));\n      return;\n    }\n    push(p, l, r);\n\
    \    int m = l + (r - l) / 2;\n    update(2 * p, l, m, ql, qr, v);\n    update(2\
    \ * p + 1, m, r, ql, qr, v);\n    pull(p);\n  }\n  int query(std::size_t p, int\
    \ l, int r, int ql, int qr) {\n    if (qr <= l || r <= ql) {\n      return 0;\n\
    \    }\n    if (ql <= l && r <= qr) {\n      return tree_[p];\n    }\n    push(p,\
    \ l, r);\n    int m = l + (r - l) / 2;\n    return norm(std::int64_t(query(2 *\
    \ p, l, m, ql, qr)) + query(2 * p + 1, m, r, ql, qr));\n  }\n  void check(int\
    \ l, int r) const {\n    if (l < 0 || l > r || r > n_) {\n      throw std::out_of_range(\"\
    invalid interval\");\n    }\n  }\n\npublic:\n  RecurrenceRangeAddSum(const std::vector<int>\
    \ &a, int u, int v, int mod) : m_(mod) {\n    if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n      throw std::length_error(\"sequence too long\");\n    }\n    if\
    \ (m_ <= 0) {\n      throw std::invalid_argument(\"nonpositive modulus\");\n \
    \   }\n    n_ = static_cast<int>(a.size());\n    basis_.resize(a.size() + 2);\n\
    \    prefix_.resize(a.size() + 1);\n    basis_[0] = {1 % m_, 0};\n    basis_[1]\
    \ = {0, 1 % m_};\n    int cu = norm(u), cv = norm(v);\n    for (int i = 0; i <\
    \ n_; ++i) {\n      for (int s = 0; s < 2; ++s) {\n        basis_[i + 2][s] =\
    \ dot({cu, cv}, {basis_[i][s], basis_[i + 1][s]});\n      }\n      prefix_[i +\
    \ 1] = prefix_[i];\n      plus(prefix_[i + 1], basis_[i]);\n    }\n    if (n_)\
    \ {\n      tree_.resize(4 * a.size());\n      lazy_.resize(4 * a.size());\n  \
    \    build(1, 0, n_, a);\n    }\n  }\n  void add(int l, int r, int first, int\
    \ second) {\n    check(l, r);\n    if (l < r) {\n      update(1, 0, n_, l, r,\
    \ {norm(first), norm(second)});\n    }\n  }\n  int sum(int l, int r) {\n    check(l,\
    \ r);\n    return l == r ? 0 : query(1, 0, n_, l, r);\n  }\n};\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/RecurrenceRangeAddSum.hpp
  requiredBy:
  - tests/sequence_transforms/range2_10.cpp
  timestamp: '2026-12-27 02:47:34+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RecurrenceRangeAddSum.hpp
layout: document
title: "\u4E8C\u6B21\u7DDA\u5F62\u6F38\u5316\u5217\u3092\u533A\u9593\u3078\u52A0\u7B97\
  \u3057\u3066\u7DCF\u548C\u3092\u4FDD\u3064"
---

固定係数 $u,v$ の漸化式 $f_{i+2}=u f_i+v f_{i+1}$ を用いる。更新ごとに初項・第二項を指定し、任意区間へその数列を加算する。区間和を法 $m$ で管理する。

## API

`eez::daily::RecurrenceRangeAddSum(a,u,v,m); add(l,r,first,second); sum(l,r)`

半開区間への漸化列加算と区間和。Fibonacci 加算は $u=v=1$ の一例。 法は正の int で素数条件なし、値・係数・初期二項は符号付き int。法の違反は `invalid_argument`、不正な区間は `out_of_range`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 構築時間・領域 $O(N)$、更新・照会 $O(\log N)$。

## 使用例

~~~cpp
#include "daily/algorithm/RecurrenceRangeAddSum.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    RecurrenceRangeAddSum p({0,0,0,0,0},1,1,100); p.add(0,5,1,1); p.add(2,4,3,4); assert(p.sum(0,5)==19);
}
~~~

## 成立する理由

初期二項に対し各位置の値と区間和は線形である。二つの基底列とそれぞれの累積和を前計算すれば、開始を任意箇所へずらしたときの新しい二項と節点への加算和が定数時間で決まる。遅延タグは節点左端での二項に統一し、加算同士を係数別に重ねる。

**関連問題：** [CF446C](https://codeforces.com/problemset/problem/446/C)
