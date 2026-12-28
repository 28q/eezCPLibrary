---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_59.cpp
    title: tests/sequence_transforms/range2_59.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ForwardJumpEndpointScores.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ForwardJumpEndpointScores.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/ForwardJumpEndpointScores.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ForwardJumpEndpointScores.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ForwardJumpEndpointScores.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\
    struct EndpointScoreRoute {\n  std::int64_t score = 0;\n  std::vector<int> positions;\n\
    };\ninline EndpointScoreRoute forward_jump_endpoint_scores(const std::vector<int>\
    \ &a,\n                                                       bool charge_landing\
    \ = false) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  EndpointScoreRoute\
    \ out;\n  if (a.empty()) {\n    return out;\n  }\n  const int n = int(a.size());\n\
    \  auto orig = [&](int i) { return charge_landing ? n - 1 - i : i; };\n  int best\
    \ = 0;\n  out.positions.push_back(orig(0));\n  for (int i = 1; i < n; ++i) {\n\
    \    out.score += a[orig(best)];\n    if (i == n - 1 || a[orig(i)] > a[orig(best)])\
    \ {\n      out.positions.push_back(orig(i));\n      best = i;\n    }\n  }\n  if\
    \ (charge_landing) {\n    std::reverse(out.positions.begin(), out.positions.end());\n\
    \  }\n  return out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ForwardJumpEndpointScores.hpp
  requiredBy:
  - tests/sequence_transforms/range2_59.cpp
  timestamp: '2026-12-28 17:16:07+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ForwardJumpEndpointScores.hpp
layout: document
title: "\u8DDD\u96E2\u306B\u51FA\u767A\u70B9\u307E\u305F\u306F\u5230\u7740\u70B9\u306E\
  \u5024\u3092\u639B\u3051\u305F\u524D\u9032\u5F97\u70B9\u3092\u6700\u5927\u5316\u3059\
  \u308B"
---

列の先頭から末尾まで添字を狭義増加に選び、各ジャンプの距離に出発点の値を掛ける。最大合計と、そのジャンプ列を求める。到着点基準も選べる。

## API

`eez::daily::forward_jump_endpoint_scores(a,charge_landing=false)`

score と0始まりの positions を返す。空列は得点0・空経路。 符号付き int の値を許す。フラグは全ジャンプで共通。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間、経路を除き $O(1)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/ForwardJumpEndpointScores.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(forward_jump_endpoint_scores({1,3,1,5}).score==7);
}
~~~

## 成立する理由

各単位区間の出発価値はこれまでの最大値以下。最大値が更新される全地点を訪れると上界を同時達成する。到着点課金は配列を逆から読めば同じ。

**関連問題：** [LC3282](https://leetcode.com/problems/reach-end-of-array-with-max-score/)
