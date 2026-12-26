---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_14.cpp
    title: tests/sequence_transforms/range2_14.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/AbsoluteFoldZeroPlan.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AbsoluteFoldZeroPlan.hpp
  bundledCode: "#line 2 \"daily/algorithm/AbsoluteFoldZeroPlan.hpp\"\n           \
    \  // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AbsoluteFoldZeroPlan.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/AbsoluteFoldZeroPlan.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <optional>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\ninline std::optional<std::vector<int>>\
    \ absolute_fold_zero_plan(std::vector<int> a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  for (int\
    \ x : a) {\n    if (x < 0) {\n      throw std::invalid_argument(\"negative entry\"\
    );\n    }\n  }\n  if (a.empty()) {\n    return std::vector<int>{};\n  }\n  for\
    \ (int x : a) {\n    if ((x & 1) != (a[0] & 1)) {\n      return std::nullopt;\n\
    \    }\n  }\n  std::vector<int> centers;\n  for (;;) {\n    auto [l, r] = std::minmax_element(a.begin(),\
    \ a.end());\n    if (!*r) {\n      break;\n    }\n    int x = *l + (*r - *l) /\
    \ 2;\n    centers.push_back(x);\n    for (int &v : a) {\n      v = v >= x ? v\
    \ - x : x - v;\n    }\n  }\n  return centers;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AbsoluteFoldZeroPlan.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/AbsoluteFoldZeroPlan.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <optional>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\ninline std::optional<std::vector<int>>\
    \ absolute_fold_zero_plan(std::vector<int> a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  for (int\
    \ x : a) {\n    if (x < 0) {\n      throw std::invalid_argument(\"negative entry\"\
    );\n    }\n  }\n  if (a.empty()) {\n    return std::vector<int>{};\n  }\n  for\
    \ (int x : a) {\n    if ((x & 1) != (a[0] & 1)) {\n      return std::nullopt;\n\
    \    }\n  }\n  std::vector<int> centers;\n  for (;;) {\n    auto [l, r] = std::minmax_element(a.begin(),\
    \ a.end());\n    if (!*r) {\n      break;\n    }\n    int x = *l + (*r - *l) /\
    \ 2;\n    centers.push_back(x);\n    for (int &v : a) {\n      v = v >= x ? v\
    \ - x : x - v;\n    }\n  }\n  return centers;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/AbsoluteFoldZeroPlan.hpp
  requiredBy:
  - tests/sequence_transforms/range2_14.cpp
  timestamp: '2026-12-27 03:05:41+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/AbsoluteFoldZeroPlan.hpp
layout: document
title: "\u7D76\u5BFE\u5DEE\u3092\u53D6\u308B\u5168\u4F53\u64CD\u4F5C\u3067\u6574\u6570\
  \u5217\u3092\u3059\u3079\u3066\u96F6\u306B\u3059\u308B"
---

非負整数列に対し一手で整数 $x$ を選び、全要素を同時に $|a_i-x|$ へ置き換える。列を全零にできるかと、そのための中心列を求める。

## API

`eez::daily::absolute_fold_zero_plan(a)`

実現する中心の列。不能なら `nullopt`。最短手数は保証しない。 中心も非負整数。空列または既に全零なら零手。入力の負値は拒否する。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N(1+\log(V+1)))$ 時間、作業列 $O(N)$。$V$ は初期最大値。

## 使用例

~~~cpp
#include "daily/algorithm/AbsoluteFoldZeroPlan.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=absolute_fold_zero_plan({2,6,10}); assert(p && !p->empty());
}
~~~

## 成立する理由

一手で全点の偶奇は同時に変化するので偶奇の混在は解消できない。揃っていれば最大と最小の中点は整数であり、折り畳み後の最大値は差の半分以下。単一値になればその値を中心にして零になる。

**関連問題：** [CF1991C](https://codeforces.com/contest/1991/problem/C)
