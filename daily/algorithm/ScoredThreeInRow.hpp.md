---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_05.cpp
    title: tests/sequence_grid2_05.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_05_samples.cpp
    title: tests/sequence_grid2_05_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ScoredThreeInRow.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ScoredThreeInRow.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/ScoredThreeInRow.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/ScoredThreeInRow.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ScoredThreeInRow.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <array>\n\
    namespace eez::daily::board {\nstruct ScoredThreeResult {\n  int outcome;\n  std::vector<Cell>\
    \ first;\n};\ninline ScoredThreeResult scored_three_in_row(const std::array<std::int32_t,\
    \ 9> &weight) {\n  constexpr int lines[] = {7, 56, 448, 73, 146, 292, 273, 84};\n\
    \  std::array<int, 9> pow3{};\n  pow3[0] = 1;\n  for (int i = 1; i < 9; ++i) {\n\
    \    pow3[i] = 3 * pow3[i - 1];\n  }\n  std::array<std::int8_t, 19683> memo;\n\
    \  memo.fill(2);\n  auto play = [&](auto &&self, int a, int b, int id, int ply)\
    \ -> int {\n    if (memo[id] != 2) {\n      return memo[id];\n    }\n    for (int\
    \ line : lines) {\n      if ((a & line) == line) {\n        return memo[id] =\
    \ 1;\n      }\n      if ((b & line) == line) {\n        return memo[id] = -1;\n\
    \      }\n    }\n    if (ply == 9) {\n      std::int64_t dif = 0;\n      for (int\
    \ i = 0; i < 9; ++i) {\n        dif += (a >> i & 1) ? std::int64_t(weight[i])\
    \ : -std::int64_t(weight[i]);\n      }\n      return memo[id] = (dif > 0) - (dif\
    \ < 0);\n    }\n    const bool first = ply % 2 == 0;\n    int best = first ? -1\
    \ : 1;\n    for (int i = 0; i < 9; ++i) {\n      if (!((a | b) >> i & 1)) {\n\
    \        int p = 1 << i;\n        int val = self(self, first ? (a | p) : a, first\
    \ ? b : (b | p),\n                       id + (first ? 1 : 2) * pow3[i], ply +\
    \ 1);\n        best = first ? std::max(val, best) : std::min(val, best);\n   \
    \   }\n    }\n    return memo[id] = static_cast<std::int8_t>(best);\n  };\n  ScoredThreeResult\
    \ out{play(play, 0, 0, 0, 0), {}};\n  for (int i = 0; i < 9; ++i) {\n    if (play(play,\
    \ 1 << i, 0, pow3[i], 1) == out.outcome) {\n      out.first.push_back({i / 3,\
    \ i % 3});\n    }\n  }\n  return out;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ScoredThreeInRow.hpp
  requiredBy:
  - tests/sequence_grid2_05_samples.cpp
  - tests/sequence_grid2_05.cpp
  timestamp: '2026-12-27 02:30:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ScoredThreeInRow.hpp
layout: document
title: "\u4E09\u76EE\u4E26\u3079\u304C\u5F15\u5206\u306A\u3089\u7372\u5F97\u30DE\u30B9\
  \u306E\u5408\u8A08\u3067\u52DD\u8005\u3092\u6C7A\u3081\u308B"
---

重みが書かれた空の3×3盤に先後が交互に石を置く。先に縦・横・斜めに3石をそろえると即勝利。それが起きず全マスが埋まると、重みの合計が高い側が勝つ。最善プレイ時の勝者と最善の初手を求める。

## API

`scored_three_in_row(weights)`。長さ9の32ビット整数配列で行優先。返値 outcome は先手勝+1/後手勝−1/引分0、first は0始まり座標列。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ScoredThreeInRow.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    std::array<std::int32_t,9> a{};auto r=scored_three_in_row(a);
    assert(r.outcome==0&&r.first.size()==9);
}
~~~
{% endraw %}

## 正当性

盤面を各マス0・1・2の三進数で表す。三目が生じたら残りの得点によらず終了し、満杯なら点差の符号を返す。それ以外では先手は最大値、後手は最小値を取るため、埋まったマスが多い状態からの帰納法で正しい。

## 計算量・制約

9マス固定。時間 $O(9\cdot3^9)$、領域 $O(3^9)$。
