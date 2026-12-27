---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/graph/MinCostFlow.hpp
    title: "\u6700\u5C0F\u8CBB\u7528\u6D41\u30FB\u8CBB\u7528\u306E\u6298\u308C\u7DDA"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_20.cpp
    title: tests/sequence_grid2_20.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_20_samples.cpp
    title: tests/sequence_grid2_20_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/UncoveredDominoObjectives.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UncoveredDominoObjectives.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/UncoveredDominoObjectives.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/UncoveredDominoObjectives.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UncoveredDominoObjectives.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include \"../graph/MinCostFlow.hpp\"\
    \nnamespace eez::daily::board {\ninline std::int64_t uncovered_domino_sum(const\
    \ std::vector<std::vector<std::int64_t>> &a) {\n  auto [h, w] = detail::shape(a);\n\
    \  int n = h * w;\n  if (n > 2000) {\n    throw std::length_error(\"sum board\"\
    );\n  }\n  using L = std::int64_t;\n  L total = 0;\n  for (auto &row : a) {\n\
    \    for (L x : row) {\n      if (x < -1000000000000LL || x > 1000000000000LL)\
    \ {\n        throw std::out_of_range(\"score\");\n      }\n      total += x;\n\
    \    }\n  }\n  eez::daily::MinCostFlow f(n + 2);\n  for (int i = 0; i < n; ++i)\
    \ {\n    int r = i / w, c = i % w;\n    if ((r + c) % 2) {\n      f.add_edge(i,\
    \ n + 1, 1, 0);\n    } else {\n      f.add_edge(n, i, 1, 0);\n      for (int k\
    \ = 0; k < 4; ++k) {\n        int y = r + detail::dr[k], x = c + detail::dc[k];\n\
    \        if (y >= 0 && y < h && x >= 0 && x < w) {\n          f.add_edge(i, y\
    \ * w + x, 1, a[r][c] + a[y][x]);\n        }\n      }\n    }\n  }\n  L best =\
    \ total;\n  for (auto p : f.slope(n, n + 1, n / 2)) {\n    best = std::max<L>(best,\
    \ total - p.cost);\n  }\n  return best;\n}\ninline std::uint64_t uncovered_domino_xor(const\
    \ std::vector<std::vector<std::uint64_t>> &a) {\n  auto [h, w] = detail::shape(a);\n\
    \  int n = h * w;\n  if (n > 20) {\n    throw std::length_error(\"xor board\"\
    );\n  }\n  using U = std::uint64_t;\n  auto f = [&](auto &&self, int i, unsigned\
    \ used, U x) -> U {\n    if (i == n) {\n      return x;\n    }\n    if (used >>\
    \ i & 1) {\n      return self(self, i + 1, used, x);\n    }\n    U best = self(self,\
    \ i + 1, used, x ^ a[i / w][i % w]);\n    if (i % w + 1 < w && !(used >> (i +\
    \ 1) & 1)) {\n      best = std::max(best, self(self, i + 1, used | (1u << (i +\
    \ 1)), x));\n    }\n    if (i + w < n && !(used >> (i + w) & 1)) {\n      best\
    \ = std::max(best, self(self, i + 1, used | (1u << (i + w)), x));\n    }\n   \
    \ return best;\n  };\n  return f(f, 0, 0, 0);\n}\n} // namespace eez::daily::board\n"
  dependsOn:
  - daily/graph/MinCostFlow.hpp
  isVerificationFile: false
  path: daily/algorithm/UncoveredDominoObjectives.hpp
  requiredBy:
  - tests/sequence_grid2_20.cpp
  - tests/sequence_grid2_20_samples.cpp
  timestamp: '2026-12-27 17:10:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/UncoveredDominoObjectives.hpp
layout: document
title: "\u30C9\u30DF\u30CE\u304C\u8986\u308F\u306A\u3044\u30DE\u30B9\u306E\u7DCF\u548C\
  \u30FB\u6392\u4ED6\u7684\u8AD6\u7406\u548C\u3092\u6700\u5927\u5316\u3059\u308B"
---

整数盤に上下左右の隣接二マスを覆うドミノを重ならないよう任意個置く。覆わなかったセルの総和、または小盤では排他的論理和の最大値を求める。

## API

`uncovered_domino_sum(a)` は2000マス以下、各値の絶対値は $10^{12}$ 以下の int64。`uncovered_domino_xor(a)` は20マス以下の uint64。空の配置も可、同じ被覆規則を一つの項目にまとめている。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/UncoveredDominoObjectives.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(uncovered_domino_sum({{-5,-2,4}})==4);
    assert(uncovered_domino_xor({{1,2,7}})==7);
}
~~~
{% endraw %}

## 正当性

総和ではドミノが覆う値の和を最小にする重み付き二部マッチングを使う。個数は自由なので最小費用流の費用曲線の全ての端点から最善を選ぶ。XOR では未処理の先頭セルを残す・右を覆う・下を覆うの三通りを分けて全ての配置を調べる。

## 計算量・制約

$S=HW$ として和版は時間 $O(S^2\log S)$、空間 $O(S)$。XOR 版は時間 $O(3^S)$、スタック $O(S)$。
