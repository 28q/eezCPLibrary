---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_50.cpp
    title: tests/sequence_transforms/range2_50.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CardFlipVisibleSumCosts.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CardFlipVisibleSumCosts.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/CardFlipVisibleSumCosts.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CardFlipVisibleSumCosts.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CardFlipVisibleSumCosts.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <map>\n#include <stdexcept>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::daily {\ninline std::vector<int> card_flip_visible_sum_costs(const\
    \ std::vector<std::pair<int, int>> &cards) {\n  if (cards.size() > std::size_t(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"too many cards\");\n  }\n  using I =\
    \ std::int64_t;\n  I w = 0, initial = 0;\n  std::map<int, int> freq;\n  for (auto\
    \ [a, b] : cards) {\n    if (a < 0 || b < 0) {\n      throw std::invalid_argument(\"\
    negative card\");\n    }\n    w += std::max(a, b);\n    if (w > std::numeric_limits<int>::max()\
    \ / 2) {\n      throw std::length_error(\"sum budget too large\");\n    }\n  \
    \  initial += a;\n    if (a != b) {\n      ++freq[b - a];\n    }\n  }\n  int m\
    \ = int(w), inf = int(cards.size()) + 1;\n  std::vector<int> dp(m + 1, inf);\n\
    \  dp[initial] = 0;\n  for (auto [delta, c] : freq) {\n    int chunk = 1;\n  \
    \  while (c > 0) {\n      int count = std::min(c, chunk);\n      c -= count;\n\
    \      int step = delta * count;\n      if (step > 0) {\n        for (int s =\
    \ m; s >= step; --s) {\n          if (dp[s - step] < inf) {\n            dp[s]\
    \ = std::min(dp[s], dp[s - step] + count);\n          }\n        }\n      } else\
    \ {\n        for (int s = 0; s <= m + step; ++s) {\n          if (dp[s - step]\
    \ < inf) {\n            dp[s] = std::min(dp[s], dp[s - step] + count);\n     \
    \     }\n        }\n      }\n      if (c) {\n        chunk = int(std::min<I>(I(chunk)\
    \ * 2, c));\n      }\n    }\n  }\n  for (int &x : dp) {\n    if (x == inf) {\n\
    \      x = -1;\n    }\n  }\n  return dp;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/CardFlipVisibleSumCosts.hpp
  requiredBy:
  - tests/sequence_transforms/range2_50.cpp
  timestamp: '2026-12-27 18:42:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CardFlipVisibleSumCosts.hpp
layout: document
title: "\u5404\u6DFB\u5B57\u306E\u4E8C\u5019\u88DC\u304B\u3089\u9078\u3076\u5404\u7DCF\
  \u548C\u306E\u6700\u5C0F\u7B2C2\u5019\u88DC\u9078\u629E\u6570"
---

各位置に非負整数の候補が2つあり、初期状態では第1候補を選んでいる。各選択和について、第2候補を選ぶ最小位置数を求める。

## API

`eez::daily::card_flip_visible_sum_costs(cards)`

出力 [s] は合計 s の最少枚数。不可能なら -1。出力範囲より大きい合計も到達不能。 各カードは {front,back}。最大可視和 $W=\sum\max(A_i,B_i)$ は INT_MAX/2 以下。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N+W(1+G))$ 時間、$O(N+W)$ 空間。$G$ は相異なる非零差ごとの二進分割ブロック数の合計。

## 使用例

~~~cpp
#include "daily/algorithm/CardFlipVisibleSumCosts.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=card_flip_visible_sum_costs({ {1,3},{2,1} }); assert(q[2]==1 && q[3]==0 && q[5]==1);
}
~~~

## 成立する理由

裏返すと合計が $B_i-A_i$ だけ動く。同じ差を持つ $c$ 枚は、1 枚から $c$ 枚まで全枚数を表せる二進分割でまとめる。ブロックの符号で走査を反転し、各ブロックを一回だけ使う最少枚数 DP を行う。

**関連問題：** [ABC269G](https://atcoder.jp/contests/abc269/tasks/abc269_g)
