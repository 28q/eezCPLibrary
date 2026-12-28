---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_61.cpp
    title: tests/sequence_transforms/range2_61.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MinimaxBlockXorCuts.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MinimaxBlockXorCuts.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/MinimaxBlockXorCuts.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MinimaxBlockXorCuts.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MinimaxBlockXorCuts.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <vector>\n#include <optional>\nnamespace\
    \ eez::daily {\nstruct MinimaxXorCuts {\n  std::uint32_t peak = 0;\n  std::vector<int>\
    \ ends;\n};\ninline std::optional<MinimaxXorCuts> minimax_block_xor_cuts(const\
    \ std::vector<std::uint32_t> &a,\n                                           \
    \                 int k) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  int n =\
    \ int(a.size());\n  if (k < 0) {\n    throw std::invalid_argument(\"negative K\"\
    );\n  }\n  if (k > n || (n && !k)) {\n    return std::nullopt;\n  }\n  constexpr\
    \ std::uint64_t inf = std::uint64_t(1) << 32;\n  std::vector<std::uint32_t> p(n\
    \ + 1);\n  for (int i = 0; i < n; ++i) {\n    p[i + 1] = p[i] ^ a[i];\n  }\n \
    \ std::vector<std::vector<int>> from(k + 1, std::vector<int>(n + 1, -1));\n  std::vector<std::uint64_t>\
    \ dp(n + 1, inf);\n  dp[0] = 0;\n  for (int b = 1; b <= k; ++b) {\n    std::vector<std::uint64_t>\
    \ nx(n + 1, inf);\n    for (int r = b; r <= n; ++r) {\n      for (int l = b -\
    \ 1; l < r; ++l) {\n        auto score = std::max<std::uint64_t>(dp[l], p[r] ^\
    \ p[l]);\n        if (score < nx[r]) {\n          nx[r] = score;\n          from[b][r]\
    \ = l;\n        }\n      }\n    }\n    dp.swap(nx);\n  }\n  MinimaxXorCuts res{std::uint32_t(dp[n]),\
    \ {}};\n  for (int b = k, r = n; b; --b) {\n    res.ends.push_back(r);\n    r\
    \ = from[b][r];\n  }\n  std::reverse(res.ends.begin(), res.ends.end());\n  return\
    \ res;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/MinimaxBlockXorCuts.hpp
  requiredBy:
  - tests/sequence_transforms/range2_61.cpp
  timestamp: '2026-12-28 17:34:30+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MinimaxBlockXorCuts.hpp
layout: document
title: "\u6307\u5B9A\u672C\u6570\u306B\u5206\u5272\u3057\u3066\u30D6\u30ED\u30C3\u30AF\
  \ XOR \u306E\u6700\u5927\u3092\u6700\u5C0F\u5316\u3059\u308B"
---

32ビット非負整数列をちょうど $K$ 個の非空連続区間に分け、各区間の XOR の最大を最小化する。

## API

`eez::daily::minimax_block_xor_cuts(a,k)`

最適値 peak と各半開右端 ends。分割不能は nullopt、空列の0分割は最大0。

**計算量：** $O(KN^2)$ 時間、復元込みで $O(KN)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/MinimaxBlockXorCuts.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(minimax_block_xor_cuts({1,2,3},2)->peak==1);
}
~~~

## 成立する理由

最後の切れ目ごとに、前の最適値と最後の区間 XOR の大きい方を比較する。区間 XOR は累積値から定数時間で得られる。

**関連問題：** [LC3599](https://leetcode.com/problems/partition-array-to-minimize-xor/)
