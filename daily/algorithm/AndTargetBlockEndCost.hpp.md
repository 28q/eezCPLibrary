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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/AndTargetBlockEndCost.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AndTargetBlockEndCost.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/AndTargetBlockEndCost.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AndTargetBlockEndCost.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/AndTargetBlockEndCost.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <optional>\n#include <stdexcept>\n#include <vector>\n\nnamespace\
    \ eez::daily {\nstruct AndTargetCuts {\n  std::int64_t cost;\n  std::vector<int>\
    \ ends;\n};\ninline std::optional<AndTargetCuts> and_target_block_end_cost(const\
    \ std::vector<int> &a,\n                                                     \
    \         const std::vector<int> &target) {\n  using I = std::int64_t;\n  if (a.size()\
    \ > std::size_t(std::numeric_limits<int>::max() / 2)) {\n    throw std::length_error(\"\
    sequence too long\");\n  }\n  for (int x : a) {\n    if (x < 0) {\n      throw\
    \ std::invalid_argument(\"negative value\");\n    }\n  }\n  for (int x : target)\
    \ {\n    if (x < 0) {\n      throw std::invalid_argument(\"negative AND target\"\
    );\n    }\n  }\n  if (target.size() > a.size()) {\n    return std::nullopt;\n\
    \  }\n  int n = int(a.size()), m = int(target.size());\n  constexpr I inf = std::numeric_limits<I>::max();\n\
    \  std::vector<I> dp(n + 1, inf);\n  dp[0] = 0;\n  std::vector<std::vector<int>>\
    \ par(m, std::vector<int>(n + 1, -1));\n  struct E {\n    int mask;\n    I cost;\n\
    \    int cut;\n  };\n  for (int j = 0; j < m; ++j) {\n    std::vector<I> nd(n\
    \ + 1, inf);\n    std::vector<E> old;\n    for (int i = 0; i < n; ++i) {\n   \
    \   std::vector<E> cur;\n      auto add = [&](int mask, I cost, int cut) {\n \
    \       if (!cur.empty() && cur.back().mask == mask) {\n          if (cost < cur.back().cost)\
    \ {\n            cur.back() = {mask, cost, cut};\n          }\n        } else\
    \ {\n          cur.push_back({mask, cost, cut});\n        }\n      };\n      if\
    \ (dp[i] != inf) {\n        add(a[i], dp[i], i);\n      }\n      for (auto [mask,\
    \ cost, cut] : old) {\n        add(mask & a[i], cost, cut);\n      }\n      for\
    \ (auto [mask, cost, cut] : cur) {\n        if (mask == target[j]) {\n       \
    \   nd[i + 1] = cost + a[i];\n          par[j][i + 1] = cut;\n        }\n    \
    \  }\n      old.swap(cur);\n    }\n    dp.swap(nd);\n  }\n  if (dp[n] == inf)\
    \ {\n    return std::nullopt;\n  }\n  AndTargetCuts result{dp[n], std::vector<int>(m)};\n\
    \  for (int j = m, r = n; j-- > 0;) {\n    result.ends[j] = r;\n    r = par[j][r];\n\
    \  }\n  return result;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/AndTargetBlockEndCost.hpp
  requiredBy:
  - tests/sequence_transforms/range2_58.cpp
  timestamp: '2026-12-28 17:16:07+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/AndTargetBlockEndCost.hpp
layout: document
title: "\u5404\u533A\u9593\u306EAND\u304C\u6307\u5B9A\u5217\u306B\u7B49\u3057\u3044\
  \u5206\u5272\u3067\u672B\u5C3E\u5024\u306E\u548C\u3092\u6700\u5C0F\u5316\u3059\u308B"
---

非負整数列を非空区間に分ける。順に各区間のビットANDが指定列に一致するとき、各区間の末尾値の総和の最小と切れ目を求める。

## API

`eez::daily::and_target_block_end_cost(a,target)`

cost と半開終端 ends、不能なら nullopt。 空の区間は使わない。0および同値を許す。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 区間数 $K$、ビット幅 $W$ に対し $O(KNW)$ 時間、$O(KN+W+N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/AndTargetBlockEndCost.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=and_target_block_end_cost({7,3,2},{3,2}); assert(q && q->cost==5);
}
~~~

## 成立する理由

同じ右端の区間ANDは、区間を延ばすにつれ各ビットが高々一度落ちる。そのため同じANDを持つ候補ごとに前段費用の最小と切れ目だけを残せる。

**関連問題：** [LC3117](https://leetcode.com/problems/minimum-sum-of-values-by-dividing-array/)
