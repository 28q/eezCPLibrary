---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_34.cpp
    title: tests/sequence_transforms/range2_34.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/AudienceAndRoleAssignment.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AudienceAndRoleAssignment.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/AudienceAndRoleAssignment.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AudienceAndRoleAssignment.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/AudienceAndRoleAssignment.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <bit>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <limits>\n#include <numeric>\n#include <optional>\n#include\
    \ <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\ninline std::optional<std::int64_t>\n\
    audience_and_role_assignment(const std::vector<int> &a, const std::vector<std::vector<int>>\
    \ &roles,\n                             int p, int k) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (p <\
    \ 0 || p > 19 || k < 0 || a.size() != roles.size()) {\n    throw std::invalid_argument(\"\
    invalid assignment dimensions\");\n  }\n  int n = int(a.size());\n  for (int i\
    \ = 0; i < n; ++i) {\n    if (a[i] < 0 || (int)roles[i].size() != p) {\n     \
    \ throw std::invalid_argument(\"invalid candidate\");\n    }\n    for (int s :\
    \ roles[i]) {\n      if (s < 0) {\n        throw std::invalid_argument(\"negative\
    \ role value\");\n      }\n    }\n  }\n  if (p > n) {\n    return std::nullopt;\n\
    \  }\n  std::vector<int> order(n);\n  std::iota(order.begin(), order.end(), 0);\n\
    \  std::sort(order.begin(), order.end(), [&](int x, int y) { return a[x] > a[y];\
    \ });\n  using I = std::int64_t;\n  int states = 1 << p;\n  std::vector<I> dp(states,\
    \ -1);\n  dp[0] = 0;\n  for (int j = 0; j < n; ++j) {\n    int v = order[j];\n\
    \    for (int mask = states - 1; mask >= 0; --mask) {\n      I best = dp[mask];\n\
    \      if (best >= 0 && j - std::popcount((unsigned)mask) < k) {\n        best\
    \ += a[v];\n      }\n      for (unsigned bits = (unsigned)mask; bits; bits &=\
    \ bits - 1) {\n        int i = std::countr_zero(bits);\n        I prev = dp[mask\
    \ ^ (1 << i)];\n        if (prev >= 0) {\n          best = std::max(best, prev\
    \ + roles[v][i]);\n        }\n      }\n      dp[mask] = best;\n    }\n  }\n  return\
    \ dp.back();\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/AudienceAndRoleAssignment.hpp
  requiredBy:
  - tests/sequence_transforms/range2_34.cpp
  timestamp: '2026-12-27 17:58:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/AudienceAndRoleAssignment.hpp
layout: document
title: "\u5F79\u5272\u5225\u91CD\u307F\u306E\u5358\u5C04\u5272\u5F53\u3068\u6B8B\u4F59\
  \u306E\u9AD8\u3005 K \u500B\u306E\u9078\u629E\u306E\u6700\u5927\u91CD\u307F\u548C"
---

各要素に一般選択の重みと役割別の重みが与えられる。各役割へ相異なる要素を1つずつ割り当て、残った要素から高々 K 個を一般選択として追加し、総重み和を最大化する。

## API

`eez::daily::audience_and_role_assignment(general,roles,position_count,k)`

最大価値。必要な役割を埋められなければ nullopt。 役割数 $P$ は 0 以上 19 以下。一般価値と各役割価値は非負 int。候補ごとに一般・いずれか一役・不選択のいずれか。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N+N(P+1)2^P)$ 時間、入力を除き $O(N+2^P)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/AudienceAndRoleAssignment.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(audience_and_role_assignment({5,3,1},{ {1},{7},{8} },1,1)==13);
}
~~~

## 成立する理由

一般価値の高い順に処理する。役に就けない人は最初の $K$ 人だけ一般枠へ入れれば最適で、処理人数から割当済み役数を引けば一般枠の対象順位が分かる。割り当て済み役集合だけを DP 状態にする。

**関連問題：** [CF1316E](https://codeforces.com/contest/1316/problem/E)
