---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_62.cpp
    title: tests/sequence_transforms/range2_62.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingTargetXorCuts.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AlternatingTargetXorCuts.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/AlternatingTargetXorCuts.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AlternatingTargetXorCuts.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingTargetXorCuts.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <vector>\n#include <map>\n#include\
    \ <array>\nnamespace eez::daily {\nstruct AlternatingXorCount {\n  int odd, even;\n\
    };\ninline AlternatingXorCount alternating_target_xor_cuts(const std::vector<std::uint32_t>\
    \ &a,\n                                                       std::uint32_t u,\
    \ std::uint32_t v) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  constexpr\
    \ int M = 1000000007;\n  std::map<std::uint32_t, std::array<int, 2>> dp;\n  dp[0][0]\
    \ = 1;\n  AlternatingXorCount res{0, 1};\n  std::uint32_t p = 0;\n  for (auto\
    \ x : a) {\n    p ^= x;\n    res = {dp[p ^ u][0], dp[p ^ v][1]};\n    auto &f\
    \ = dp[p];\n    f[0] = (f[0] + res.even) % M;\n    f[1] = (f[1] + res.odd) % M;\n\
    \  }\n  return res;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/AlternatingTargetXorCuts.hpp
  requiredBy:
  - tests/sequence_transforms/range2_62.cpp
  timestamp: '2026-12-28 17:34:30+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/AlternatingTargetXorCuts.hpp
layout: document
title: "\u4E8C\u7A2E\u985E\u306E\u6307\u5B9A XOR \u304C\u4EA4\u4E92\u306B\u73FE\u308C\
  \u308B\u533A\u9593\u5206\u5272\u3092\u6570\u3048\u308B"
---

32ビット列を非空区間に分け、区間 XOR が先頭から $U,V,U,V,\ldots$ となる分割を数える。

## API

`eez::daily::alternating_target_xor_cuts(a,u,v)`

奇数本 odd、偶数本 even で終わる分割数を法1000000007で返す。空列は0本の1通り。U=Vも可。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/AlternatingTargetXorCuts.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=alternating_target_xor_cuts({2,3,1,4},1,5); assert(p.odd+p.even==1);
}
~~~

## 成立する理由

累積 XOR と前の区間数の偶奇により、過去の分割を集計する。最後の区間の XOR が次の目標となる累積キーだけを参照する。

**関連問題：** [LC3811](https://leetcode.com/problems/number-of-alternating-xor-partitions/)
