---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_58.cpp
    title: tests/sequence_transforms/range2_58.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingResidueSumSubsequence.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AlternatingResidueSumSubsequence.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/AlternatingResidueSumSubsequence.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AlternatingResidueSumSubsequence.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingResidueSumSubsequence.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <map>\n#include <stdexcept>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::daily {\nstruct ResidueSumSubsequence {\n  int residue;\n\
    \  std::vector<int> indices;\n};\ninline ResidueSumSubsequence alternating_residue_sum_subsequence(const\
    \ std::vector<int> &a,\n                                                     \
    \            int mod) {\n  if (mod <= 0) {\n    throw std::invalid_argument(\"\
    positive modulus required\");\n  }\n  if (a.size() > std::size_t(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (a.empty())\
    \ {\n    return {0, {}};\n  }\n  auto norm = [&](int v) {\n    int r = v % mod;\n\
    \    return r < 0 ? r + mod : r;\n  };\n  std::vector<int> vals;\n  for (int x\
    \ : a) {\n    vals.push_back(norm(x));\n  }\n  auto un = vals;\n  std::sort(un.begin(),\
    \ un.end());\n  un.erase(std::unique(un.begin(), un.end()), un.end());\n  int\
    \ d = int(un.size());\n  std::vector<std::vector<int>> dp(d, std::vector<int>(d));\n\
    \  int best = 0, aa = 0, bb = 0;\n  for (int r : vals) {\n    int x = int(std::lower_bound(un.begin(),\
    \ un.end(), r) - un.begin());\n    for (int y = 0; y < d; ++y) {\n      int value\
    \ = dp[y][x] + 1;\n      dp[x][y] = std::max(dp[x][y], value);\n      if (dp[x][y]\
    \ > best) {\n        best = dp[x][y];\n        aa = x;\n        bb = y;\n    \
    \  }\n    }\n  }\n  ResidueSumSubsequence res{int((std::int64_t(un[aa]) + un[bb])\
    \ % mod), {}};\n  int last = -1;\n  for (int i = 0; i < int(vals.size()); ++i)\
    \ {\n    int v = vals[i];\n    if ((v == un[aa] || v == un[bb]) && (aa == bb ||\
    \ v != last)) {\n      res.indices.push_back(i);\n      last = v;\n    }\n  }\n\
    \  return res;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/AlternatingResidueSumSubsequence.hpp
  requiredBy:
  - tests/sequence_transforms/range2_58.cpp
  timestamp: '2026-12-28 17:16:07+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/AlternatingResidueSumSubsequence.hpp
layout: document
title: "\u96A3\u308A\u5408\u3046\u63A1\u7528\u5024\u306E\u548C\u304C\u5168\u3066\u540C\
  \u3058\u5270\u4F59\u306B\u306A\u308B\u6700\u9577\u90E8\u5206\u5217\u3092\u6C42\u3081\
  \u308B"
---

整数列と法が与えられる。採用した各隣接対の和が全て同じ剰余となる最長の添字部分列を求める。

## API

`eez::daily::alternating_residue_sum_subsequence(a,mod)`

residue と選択した indices。長さ1の場合は隣接対の条件は自動的に成立。 法は正。負値は非負剰余へ正規化。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 異なる剰余数 $D$ として $O(N\log N+ND)$ 時間、$O(N+D^2)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/AlternatingResidueSumSubsequence.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=alternating_residue_sum_subsequence({1,2,3,4,5},2); assert(q.indices.size()==5 && q.residue==1);
}
~~~

## 成立する理由

連続する二つの隣接和の剰余が等しいことは、2つ離れた値の剰余が等しいことと同値。よって2種類の剰余の交互列として、末尾剰余と相方別に最大長を保てる。最良の二値のみを順に走査して実現添字を取り出す。

**関連問題：** [LC3202](https://leetcode.com/problems/find-the-maximum-length-of-valid-subsequence-ii/)
