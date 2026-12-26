---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_21.cpp
    title: tests/sequence_transforms/range2_21.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RankedRunPaintScores.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RankedRunPaintScores.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/RankedRunPaintScores.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RankedRunPaintScores.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RankedRunPaintScores.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <functional>\n#include <limits>\n#include <queue>\n#include <stdexcept>\n#include\
    \ <utility>\n#include <vector>\n\nnamespace eez::daily {\ninline std::vector<std::int64_t>\
    \ ranked_run_paint_scores(const std::vector<std::vector<int>> &a,\n          \
    \                                               int k) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  using I\
    \ = std::int64_t;\n  const int n = (int)a.size();\n  if (k < 0) {\n    throw std::invalid_argument(\"\
    negative rank count\");\n  }\n  for (int l = 0; l < n; ++l) {\n    if (a[l].size()\
    \ != static_cast<std::size_t>(n - l)) {\n      throw std::invalid_argument(\"\
    triangular reward table required\");\n    }\n  }\n  if (!k) {\n    return {};\n\
    \  }\n  struct Item {\n    I score, delta;\n    int earlier, j;\n    bool operator<(const\
    \ Item &b) const { return score < b.score; }\n  };\n  std::vector<std::vector<I>>\
    \ dp(n + 1);\n  dp[0] = {0};\n  for (int r = 1; r <= n; ++r) {\n    std::vector<Item>\
    \ choices;\n    choices.push_back({dp[r - 1][0], 0, r - 1, 0});\n    for (int\
    \ l = 0; l < r; ++l) {\n      I d = a[l][r - 1 - l];\n      int p = std::max(0,\
    \ l - 1);\n      choices.push_back({dp[p][0] + d, d, p, 0});\n    }\n    std::priority_queue<Item>\
    \ heap(std::less<Item>(), std::move(choices));\n    while (!heap.empty() && (int)dp[r].size()\
    \ < k) {\n      auto top = heap.top();\n      heap.pop();\n      dp[r].push_back(top.score);\n\
    \      ++top.j;\n      if (top.j < (int)dp[top.earlier].size()) {\n        top.score\
    \ = dp[top.earlier][top.j] + top.delta;\n        heap.push(top);\n      }\n  \
    \  }\n  }\n  return std::move(dp[n]);\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/RankedRunPaintScores.hpp
  requiredBy:
  - tests/sequence_transforms/range2_21.cpp
  timestamp: '2026-12-27 03:34:13+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RankedRunPaintScores.hpp
layout: document
title: "\u9023\u7D9A\u3057\u3066\u5857\u3063\u305F\u5404\u6210\u5206\u306B\u5F97\u70B9\
  \u304C\u4ED8\u304F\u5857\u308A\u65B9\u306E\u4E0A\u4F4D\u3092\u6C42\u3081\u308B"
---

各非空区間の得点が指定される。好きな位置を塗り、塗った連結成分ごとに得点を得るとき、異なる塗り方の合計得点を大きい順に求める。

## API

`eez::daily::ranked_run_paint_scores(reward,k)`

上位 $K$ 個、同点は異なる塗り方の個数だけ繰り返す。 reward[l][r-l] は閉区間 $[l,r]$ を一成分とした int 得点。$2^N<K$ なら全件。$K=0$ は空。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N^2+NK\log N)$ 時間（$N\ge2$）、入力を除いて $O(NK+N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/RankedRunPaintScores.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto v=ranked_run_paint_scores({ {3,1},{4} },3); assert((v==std::vector<std::int64_t>{4,3,1}));
}
~~~

## 成立する理由

最後の点を塗らない場合と、最後を塗り終わる成分の始点ごとに場合分けする。各場合は短い接頭辞の順位付きリストに定数を足したものなので、最上位候補を優先度付きキューで併合する。

**関連問題：** [CF1942D](https://codeforces.com/contest/1942/problem/D)
