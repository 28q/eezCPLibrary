---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_17.cpp
    title: tests/sequence_transforms/range2_17.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ProductCollapseMaximumSum.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ProductCollapseMaximumSum.hpp
  bundledCode: "#line 2 \"daily/algorithm/ProductCollapseMaximumSum.hpp\"\n      \
    \       // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ProductCollapseMaximumSum.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ProductCollapseMaximumSum.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct ProductCollapsePlan {\n  int left, right;\n  std::optional<std::int64_t>\
    \ sum;\n};\ninline std::optional<ProductCollapsePlan> product_collapse_maximum_sum(const\
    \ std::vector<int> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  using L\
    \ = std::int64_t;\n  int n = (int)a.size();\n  if (!n) {\n    return std::nullopt;\n\
    \  }\n  std::vector<L> ps(n + 1);\n  std::vector<int> ix;\n  for (int i = 0; i\
    \ < n; ++i) {\n    if (a[i] <= 0) {\n      throw std::invalid_argument(\"nonpositive\
    \ value\");\n    }\n    ps[i + 1] = ps[i] + a[i];\n    if (a[i] > 1) {\n     \
    \ ix.push_back(i);\n    }\n  }\n  if (ix.empty()) {\n    return ProductCollapsePlan{0,\
    \ 1, ps[n]};\n  }\n  L p = 1, cut = 2 * ps[n];\n  bool big = false;\n  for (int\
    \ i : ix) {\n    if (p > cut / a[i]) {\n      big = true;\n      break;\n    }\n\
    \    p *= a[i];\n  }\n  if (big) {\n    int l = ix.front(), r = ix.back() + 1;\n\
    \    L outside = ps[n] - (ps[r] - ps[l]);\n    L lim = std::numeric_limits<L>::max()\
    \ - outside;\n    p = 1;\n    for (int i : ix) {\n      if (p > lim / a[i]) {\n\
    \        return ProductCollapsePlan{l, r, std::nullopt};\n      }\n      p *=\
    \ a[i];\n    }\n    return ProductCollapsePlan{l, r, outside + p};\n  }\n  ProductCollapsePlan\
    \ z{0, 1, ps[n]};\n  for (int x = 0; x < (int)ix.size(); ++x) {\n    L pr = 1;\n\
    \    for (int y = x; y < (int)ix.size(); ++y) {\n      int i = ix[x], j = ix[y];\n\
    \      pr *= a[j];\n      L s = ps[n] - (ps[j + 1] - ps[i]) + pr;\n      if (s\
    \ > *z.sum) {\n        z = {i, j + 1, s};\n      }\n    }\n  }\n  return z;\n\
    }\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ProductCollapseMaximumSum.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ProductCollapseMaximumSum.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct ProductCollapsePlan {\n  int left, right;\n  std::optional<std::int64_t>\
    \ sum;\n};\ninline std::optional<ProductCollapsePlan> product_collapse_maximum_sum(const\
    \ std::vector<int> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  using L\
    \ = std::int64_t;\n  int n = (int)a.size();\n  if (!n) {\n    return std::nullopt;\n\
    \  }\n  std::vector<L> ps(n + 1);\n  std::vector<int> ix;\n  for (int i = 0; i\
    \ < n; ++i) {\n    if (a[i] <= 0) {\n      throw std::invalid_argument(\"nonpositive\
    \ value\");\n    }\n    ps[i + 1] = ps[i] + a[i];\n    if (a[i] > 1) {\n     \
    \ ix.push_back(i);\n    }\n  }\n  if (ix.empty()) {\n    return ProductCollapsePlan{0,\
    \ 1, ps[n]};\n  }\n  L p = 1, cut = 2 * ps[n];\n  bool big = false;\n  for (int\
    \ i : ix) {\n    if (p > cut / a[i]) {\n      big = true;\n      break;\n    }\n\
    \    p *= a[i];\n  }\n  if (big) {\n    int l = ix.front(), r = ix.back() + 1;\n\
    \    L outside = ps[n] - (ps[r] - ps[l]);\n    L lim = std::numeric_limits<L>::max()\
    \ - outside;\n    p = 1;\n    for (int i : ix) {\n      if (p > lim / a[i]) {\n\
    \        return ProductCollapsePlan{l, r, std::nullopt};\n      }\n      p *=\
    \ a[i];\n    }\n    return ProductCollapsePlan{l, r, outside + p};\n  }\n  ProductCollapsePlan\
    \ z{0, 1, ps[n]};\n  for (int x = 0; x < (int)ix.size(); ++x) {\n    L pr = 1;\n\
    \    for (int y = x; y < (int)ix.size(); ++y) {\n      int i = ix[x], j = ix[y];\n\
    \      pr *= a[j];\n      L s = ps[n] - (ps[j + 1] - ps[i]) + pr;\n      if (s\
    \ > *z.sum) {\n        z = {i, j + 1, s};\n      }\n    }\n  }\n  return z;\n\
    }\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ProductCollapseMaximumSum.hpp
  requiredBy:
  - tests/sequence_transforms/range2_17.cpp
  timestamp: '2026-12-27 03:21:48+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ProductCollapseMaximumSum.hpp
layout: document
title: "\u4E00\u3064\u306E\u533A\u9593\u3092\u7A4D\u306B\u5727\u7E2E\u3057\u5217\u5168\
  \u4F53\u306E\u548C\u3092\u6700\u5927\u306B\u3059\u308B"
---

正整数列の一つの非空区間を、その全要素の積一つに置き換える。操作後の列の総和が最大の区間を求める。

## API

`eez::daily::product_collapse_maximum_sum(a)`

厳密に最適な半開区間。最大総和が int64_t に収まるときだけその値も返す。 正整数のみ。空列では nullopt。積が巨大でも区間の最適性は厳密。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N+\log^2(S+1))$ 時間、$O(N)$ 空間。$S$ は元の総和。

## 使用例

~~~cpp
#include "daily/algorithm/ProductCollapseMaximumSum.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=product_collapse_maximum_sum({1,3,1,4,1}); assert(p && p->left==1 && p->right==4 && p->sum==14);
}
~~~

## 成立する理由

一以外の全要素の積が $2S$ を超えるなら、一つでも除いた積は半分以下になり、区間を短くして回復できる元の和を上回る損になる。それ以外は一以外の項が対数個以下なので、両端を列挙できる。

**関連問題：** [CF1872G](https://codeforces.com/contest/1872/problem/G)
