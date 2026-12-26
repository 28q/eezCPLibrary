---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_12.cpp
    title: tests/sequence_transforms/range2_12.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MinimumGapCarryRaises.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MinimumGapCarryRaises.hpp
  bundledCode: "#line 2 \"daily/algorithm/MinimumGapCarryRaises.hpp\"\n          \
    \   // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MinimumGapCarryRaises.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MinimumGapCarryRaises.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nclass MinimumGapCarryRaises\
    \ {\n  using L = std::int64_t;\n  static constexpr L nil = std::numeric_limits<L>::min();\n\
    \  int n_;\n  L bound_;\n  std::vector<L> offset_, pref_, sum_, high_, lazy_;\n\
    \  void setnode(std::size_t p, int l, int r, L x) {\n    sum_[p] = x * (r - l);\n\
    \    high_[p] = x;\n    lazy_[p] = x;\n  }\n  void push(std::size_t p, int l,\
    \ int r) {\n    if (lazy_[p] == nil || r - l <= 1) {\n      return;\n    }\n \
    \   int m = l + (r - l) / 2;\n    setnode(2 * p, l, m, lazy_[p]);\n    setnode(2\
    \ * p + 1, m, r, lazy_[p]);\n    lazy_[p] = nil;\n  }\n  void pull(std::size_t\
    \ p) {\n    sum_[p] = sum_[2 * p] + sum_[2 * p + 1];\n    high_[p] = std::max(high_[2\
    \ * p], high_[2 * p + 1]);\n  }\n  void build(std::size_t p, int l, int r, const\
    \ std::vector<int> &a) {\n    if (r - l == 1) {\n      setnode(p, l, r, L(a[l])\
    \ - offset_[l]);\n      return;\n    }\n    int m = l + (r - l) / 2;\n    build(2\
    \ * p, l, m, a);\n    build(2 * p + 1, m, r, a);\n    pull(p);\n  }\n  void assign(std::size_t\
    \ p, int l, int r, int ql, int qr, L x) {\n    if (qr <= l || r <= ql) {\n   \
    \   return;\n    }\n    if (ql <= l && r <= qr) {\n      setnode(p, l, r, x);\n\
    \      return;\n    }\n    push(p, l, r);\n    int m = l + (r - l) / 2;\n    assign(2\
    \ * p, l, m, ql, qr, x);\n    assign(2 * p + 1, m, r, ql, qr, x);\n    pull(p);\n\
    \  }\n  L query(std::size_t p, int l, int r, int ql, int qr) {\n    if (qr <=\
    \ l || r <= ql) {\n      return 0;\n    }\n    if (ql <= l && r <= qr) {\n   \
    \   return sum_[p];\n    }\n    push(p, l, r);\n    int m = l + (r - l) / 2;\n\
    \    return query(2 * p, l, m, ql, qr) + query(2 * p + 1, m, r, ql, qr);\n  }\n\
    \  int first(std::size_t p, int l, int r, L x) {\n    if (high_[p] < x) {\n  \
    \    return n_;\n    }\n    if (r - l == 1) {\n      return l;\n    }\n    push(p,\
    \ l, r);\n    int m = l + (r - l) / 2;\n    return high_[2 * p] >= x ? first(2\
    \ * p, l, m, x) : first(2 * p + 1, m, r, x);\n  }\n  void index(int i) const {\n\
    \    if (i < 0 || i >= n_) {\n      throw std::out_of_range(\"invalid point\"\
    );\n    }\n  }\n\npublic:\n  MinimumGapCarryRaises(const std::vector<int> &a,\
    \ const std::vector<int> &gaps) {\n    if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n      throw std::length_error(\"sequence too long\");\n    }\n    n_\
    \ = (int)a.size();\n    if (gaps.size() != (a.empty() ? 0 : a.size() - 1)) {\n\
    \      throw std::invalid_argument(\"invalid gap count\");\n    }\n    bound_\
    \ = std::numeric_limits<L>::max() / (4 * L(std::max(1, n_)));\n    offset_.resize(n_);\n\
    \    pref_.resize(a.size() + 1);\n    for (int i = 0; i < n_; ++i) {\n      if\
    \ (i) {\n        if (L(a[i - 1]) + gaps[i - 1] > a[i]) {\n          throw std::invalid_argument(\"\
    initial gaps violated\");\n        }\n        offset_[i] = offset_[i - 1] + gaps[i\
    \ - 1];\n      }\n      L t = L(a[i]) - offset_[i];\n      if (offset_[i] < -bound_\
    \ || offset_[i] > bound_ || t < -bound_ || t > bound_) {\n        throw std::overflow_error(\"\
    safe sum domain exceeded\");\n      }\n      pref_[i + 1] = pref_[i] + offset_[i];\n\
    \    }\n    if (n_) {\n      sum_.resize(4 * a.size());\n      high_.resize(4\
    \ * a.size());\n      lazy_.assign(4 * a.size(), nil);\n      build(1, 0, n_,\
    \ a);\n    }\n  }\n  void increment(int i, L d) {\n    index(i);\n    if (d <\
    \ 0) {\n      throw std::invalid_argument(\"negative increment\");\n    }\n  \
    \  if (!d) {\n      return;\n    }\n    L old = query(1, 0, n_, i, i + 1);\n \
    \   if (d > bound_ - old) {\n      throw std::overflow_error(\"safe sum domain\
    \ exceeded\");\n    }\n    L x = old + d;\n    int r = first(1, 0, n_, x);\n \
    \   assign(1, 0, n_, i, r, x);\n  }\n  L sum(int l, int r) {\n    if (l < 0 ||\
    \ l > r || r > n_) {\n      throw std::out_of_range(\"invalid range\");\n    }\n\
    \    return l == r ? 0 : query(1, 0, n_, l, r) + pref_[r] - pref_[l];\n  }\n \
    \ L at(int i) {\n    index(i);\n    return sum(i, i + 1);\n  }\n};\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MinimumGapCarryRaises.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MinimumGapCarryRaises.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nclass MinimumGapCarryRaises\
    \ {\n  using L = std::int64_t;\n  static constexpr L nil = std::numeric_limits<L>::min();\n\
    \  int n_;\n  L bound_;\n  std::vector<L> offset_, pref_, sum_, high_, lazy_;\n\
    \  void setnode(std::size_t p, int l, int r, L x) {\n    sum_[p] = x * (r - l);\n\
    \    high_[p] = x;\n    lazy_[p] = x;\n  }\n  void push(std::size_t p, int l,\
    \ int r) {\n    if (lazy_[p] == nil || r - l <= 1) {\n      return;\n    }\n \
    \   int m = l + (r - l) / 2;\n    setnode(2 * p, l, m, lazy_[p]);\n    setnode(2\
    \ * p + 1, m, r, lazy_[p]);\n    lazy_[p] = nil;\n  }\n  void pull(std::size_t\
    \ p) {\n    sum_[p] = sum_[2 * p] + sum_[2 * p + 1];\n    high_[p] = std::max(high_[2\
    \ * p], high_[2 * p + 1]);\n  }\n  void build(std::size_t p, int l, int r, const\
    \ std::vector<int> &a) {\n    if (r - l == 1) {\n      setnode(p, l, r, L(a[l])\
    \ - offset_[l]);\n      return;\n    }\n    int m = l + (r - l) / 2;\n    build(2\
    \ * p, l, m, a);\n    build(2 * p + 1, m, r, a);\n    pull(p);\n  }\n  void assign(std::size_t\
    \ p, int l, int r, int ql, int qr, L x) {\n    if (qr <= l || r <= ql) {\n   \
    \   return;\n    }\n    if (ql <= l && r <= qr) {\n      setnode(p, l, r, x);\n\
    \      return;\n    }\n    push(p, l, r);\n    int m = l + (r - l) / 2;\n    assign(2\
    \ * p, l, m, ql, qr, x);\n    assign(2 * p + 1, m, r, ql, qr, x);\n    pull(p);\n\
    \  }\n  L query(std::size_t p, int l, int r, int ql, int qr) {\n    if (qr <=\
    \ l || r <= ql) {\n      return 0;\n    }\n    if (ql <= l && r <= qr) {\n   \
    \   return sum_[p];\n    }\n    push(p, l, r);\n    int m = l + (r - l) / 2;\n\
    \    return query(2 * p, l, m, ql, qr) + query(2 * p + 1, m, r, ql, qr);\n  }\n\
    \  int first(std::size_t p, int l, int r, L x) {\n    if (high_[p] < x) {\n  \
    \    return n_;\n    }\n    if (r - l == 1) {\n      return l;\n    }\n    push(p,\
    \ l, r);\n    int m = l + (r - l) / 2;\n    return high_[2 * p] >= x ? first(2\
    \ * p, l, m, x) : first(2 * p + 1, m, r, x);\n  }\n  void index(int i) const {\n\
    \    if (i < 0 || i >= n_) {\n      throw std::out_of_range(\"invalid point\"\
    );\n    }\n  }\n\npublic:\n  MinimumGapCarryRaises(const std::vector<int> &a,\
    \ const std::vector<int> &gaps) {\n    if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n      throw std::length_error(\"sequence too long\");\n    }\n    n_\
    \ = (int)a.size();\n    if (gaps.size() != (a.empty() ? 0 : a.size() - 1)) {\n\
    \      throw std::invalid_argument(\"invalid gap count\");\n    }\n    bound_\
    \ = std::numeric_limits<L>::max() / (4 * L(std::max(1, n_)));\n    offset_.resize(n_);\n\
    \    pref_.resize(a.size() + 1);\n    for (int i = 0; i < n_; ++i) {\n      if\
    \ (i) {\n        if (L(a[i - 1]) + gaps[i - 1] > a[i]) {\n          throw std::invalid_argument(\"\
    initial gaps violated\");\n        }\n        offset_[i] = offset_[i - 1] + gaps[i\
    \ - 1];\n      }\n      L t = L(a[i]) - offset_[i];\n      if (offset_[i] < -bound_\
    \ || offset_[i] > bound_ || t < -bound_ || t > bound_) {\n        throw std::overflow_error(\"\
    safe sum domain exceeded\");\n      }\n      pref_[i + 1] = pref_[i] + offset_[i];\n\
    \    }\n    if (n_) {\n      sum_.resize(4 * a.size());\n      high_.resize(4\
    \ * a.size());\n      lazy_.assign(4 * a.size(), nil);\n      build(1, 0, n_,\
    \ a);\n    }\n  }\n  void increment(int i, L d) {\n    index(i);\n    if (d <\
    \ 0) {\n      throw std::invalid_argument(\"negative increment\");\n    }\n  \
    \  if (!d) {\n      return;\n    }\n    L old = query(1, 0, n_, i, i + 1);\n \
    \   if (d > bound_ - old) {\n      throw std::overflow_error(\"safe sum domain\
    \ exceeded\");\n    }\n    L x = old + d;\n    int r = first(1, 0, n_, x);\n \
    \   assign(1, 0, n_, i, r, x);\n  }\n  L sum(int l, int r) {\n    if (l < 0 ||\
    \ l > r || r > n_) {\n      throw std::out_of_range(\"invalid range\");\n    }\n\
    \    return l == r ? 0 : query(1, 0, n_, l, r) + pref_[r] - pref_[l];\n  }\n \
    \ L at(int i) {\n    index(i);\n    return sum(i, i + 1);\n  }\n};\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/MinimumGapCarryRaises.hpp
  requiredBy:
  - tests/sequence_transforms/range2_12.cpp
  timestamp: '2026-12-27 02:47:34+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MinimumGapCarryRaises.hpp
layout: document
title: "\u4E00\u70B9\u52A0\u7B97\u3092\u53F3\u3078\u5FC5\u8981\u306A\u3060\u3051\u4F1D\
  \u64AD\u3057\u533A\u9593\u548C\u3092\u7B54\u3048\u308B"
---

整数列 $A$ と隣接差の下限 $K_i$ があり、初期列は制約を満たす。点を増やすたび、右側を必要最小限だけ増やして制約を維持し、指定区間の総和を答える。

## API

`eez::daily::MinimumGapCarryRaises(a,gaps); increment(i,delta); sum(l,r); at(i)`

オンライン加算、半開区間和、各点の現在値。 下限は負でも可。長さ不一致・制約違反・負の増分は `invalid_argument`。累積下限およびそこからの差の絶対値は $B=\lfloor\mathrm{INT64\_MAX}/(4\max(1,N))\rfloor$ 以下。超過時は `overflow_error`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 初期化 $O(N)$、各操作 $O(\log N)$、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/MinimumGapCarryRaises.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    MinimumGapCarryRaises p({2,3,7},{1,2}); p.increment(0,3); assert(p.at(2)==8 && p.sum(0,3)==19);
}
~~~

## 成立する理由

下限の累積を引くと初期列は非減少となる。点の新しい値以上の最初の場所まで、変換後の値を一括代入するのが必要十分。最大値と総和を持つ木で境界探索と代入を実行する。

**関連問題：** [CF1136E](https://codeforces.com/contest/1136/problem/E)
