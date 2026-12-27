---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_40.cpp
    title: tests/sequence_transforms/range2_40.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SubarrayRankOwnership.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SubarrayRankOwnership.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/SubarrayRankOwnership.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SubarrayRankOwnership.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SubarrayRankOwnership.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <numeric>\n#include <set>\n#include <stdexcept>\n#include\
    \ <vector>\n\nnamespace eez::daily {\ninline std::vector<std::int64_t> subarray_rank_ownership(const\
    \ std::vector<int> &a, int k) {\n  using I = std::int64_t;\n  if (a.size() > std::size_t(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (k <=\
    \ 0) {\n    throw std::invalid_argument(\"nonpositive rank\");\n  }\n  int n =\
    \ int(a.size());\n  std::vector<I> v(n);\n  if (k > n) {\n    return v;\n  }\n\
    \  std::vector<int> order(n);\n  std::iota(order.begin(), order.end(), 0);\n \
    \ std::sort(order.begin(), order.end(),\n            [&](int i, int j) { return\
    \ a[i] == a[j] ? i < j : a[i] > a[j]; });\n  std::set<int> higher;\n  for (int\
    \ i : order) {\n    auto it = higher.lower_bound(i), u = it, z = it;\n    std::vector<int>\
    \ left(k + 1, -1), right(k + 1, n);\n    left[0] = right[0] = i;\n    for (int\
    \ j = 1; j <= k && u != higher.begin(); ++j) {\n      left[j] = *--u;\n    }\n\
    \    for (int j = 1; j <= k && z != higher.end(); ++j) {\n      right[j] = *z++;\n\
    \    }\n    for (int j = 0; j < k; ++j) {\n      v[i] += I(left[j] - left[j +\
    \ 1]) * (right[k - j] - right[k - j - 1]);\n    }\n    higher.insert(i);\n  }\n\
    \  return v;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SubarrayRankOwnership.hpp
  requiredBy:
  - tests/sequence_transforms/range2_40.cpp
  timestamp: '2026-12-27 18:19:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SubarrayRankOwnership.hpp
layout: document
title: "\u5404\u8981\u7D20\u304C\u533A\u9593\u5185\u3067\u7B2C k \u6700\u5927\u306B\
  \u306A\u308B\u533A\u9593\u6570\u3092\u6C42\u3081\u308B"
---

整数列と順位 $k$ が与えられる。各位置を含む区間のうち、その位置が第 $k$ 最大になる区間の数を位置別に求める。

## API

`eez::daily::subarray_rank_ownership(values,k)`

長さ $N$ の 64 bit 個数列。値で重み付けすれば第 $k$ 最大値の全区間合計も得られる。 $k\ge1$。同値では元添字が小さい方が上位。$k>N$ なら全要素 0。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $k\le N$ で $O(N(\log N+k))$ 時間、$O(N+k)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/SubarrayRankOwnership.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=subarray_rank_ownership({1,3,2},2); assert((q==std::vector<std::int64_t>{1,0,2}));
}
~~~

## 成立する理由

大きい順に位置を加え、上位の位置を左右それぞれ近い順に記録する。左に $p$ 個、右に $k-1-p$ 個の上位要素が入る端点数を掛け、左右への配分を足す。

**関連問題：** [ABC140E](https://atcoder.jp/contests/abc140/tasks/abc140_e)
