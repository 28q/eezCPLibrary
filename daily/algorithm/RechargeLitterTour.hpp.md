---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_14.cpp
    title: tests/sequence_grid2_14.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_14_samples.cpp
    title: tests/sequence_grid2_14_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RechargeLitterTour.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RechargeLitterTour.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/RechargeLitterTour.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/RechargeLitterTour.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RechargeLitterTour.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline std::optional<int> recharge_litter_tour(const Bits &g, int capacity)\
    \ {\n  auto [h, w] = detail::shape(g);\n  if (!h || !w || h > 20 || w > 20 ||\
    \ capacity < 0 || capacity > 50) {\n    throw std::invalid_argument(\"size/capacity\"\
    );\n  }\n  int n = h * w, s = -1, m = 0;\n  std::vector<int> items(n);\n  for\
    \ (int i = 0; i < n; ++i) {\n    char x = g[i / w][i % w];\n    if (x == 'S')\
    \ {\n      if (s >= 0) {\n        throw std::invalid_argument(\"multiple starts\"\
    );\n      }\n      s = i;\n    } else if (x == 'L') {\n      if (m == 10) {\n\
    \        throw std::invalid_argument(\"too much litter\");\n      }\n      items[i]\
    \ = 1 << m++;\n    } else if (x != 'R' && x != 'X' && x != '.') {\n      throw\
    \ std::invalid_argument(\"cell\");\n    }\n  }\n  if (s < 0) {\n    throw std::invalid_argument(\"\
    no start\");\n  }\n  int full = (1 << m) - 1;\n  std::vector<signed char> best((1\
    \ << m) * n, -1);\n  struct State {\n    int v, mask, e;\n  };\n  std::vector<State>\
    \ q{{s, 0, capacity}}, next;\n  best[s] = static_cast<signed char>(capacity);\n\
    \  for (int d = 0; !q.empty(); ++d) {\n    next.clear();\n    for (auto p : q)\
    \ {\n      if (p.mask == full) {\n        return d;\n      }\n      if (!p.e)\
    \ {\n        continue;\n      }\n      for (int i = 0; i < 4; ++i) {\n       \
    \ int r = p.v / w + detail::dr[i], c = p.v % w + detail::dc[i];\n        if (r\
    \ < 0 || r >= h || c < 0 || c >= w || g[r][c] == 'X') {\n          continue;\n\
    \        }\n        int v = r * w + c, mask = p.mask | items[v], e = g[r][c] ==\
    \ 'R' ? capacity : p.e - 1;\n        auto &record = best[mask * n + v];\n    \
    \    if (e > record) {\n          record = static_cast<signed char>(e);\n    \
    \      next.push_back({v, mask, e});\n        }\n      }\n    }\n    q.swap(next);\n\
    \  }\n  return std::nullopt;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/RechargeLitterTour.hpp
  requiredBy:
  - tests/sequence_grid2_14.cpp
  - tests/sequence_grid2_14_samples.cpp
  timestamp: '2026-12-27 03:09:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RechargeLitterTour.hpp
layout: document
title: "\u6700\u5927\u6B8B\u79FB\u52D5\u6570\u306E\u30EA\u30BB\u30C3\u30C8\u70B9\u4ED8\
  \u304D\u5168\u6307\u5B9A\u9802\u70B9\u8A2A\u554F\u6700\u77ED\u8DEF"
---

壁付き盤に開始点・ごみ・充電セルがある。1歩ごとに残量1を消費し、充電セル到着時は必ず満充電に戻る。すべてのごみを少なくとも一度訪れる最少歩数を求める。

## API

`recharge_litter_tour(g,capacity)`。20×20以下、ごみ10個以下、容量0..50。S=開始、L=ごみ、R=充電、X=壁、.=床。到着で残量が0になる歩行は可能。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/RechargeLitterTour.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(recharge_litter_tour({"SR.L"},2)==3);
}
~~~
{% endraw %}

## 正当性

状態をセル・回収済み集合・残量に分ける。さらに、同じセル・集合で既に同じ歩数以下かつ高残量の状態が届いていたら以降の行動を再現できる。BFSで時刻順に新しい残量記録だけを追加するので初めて全回収になった時刻が最短。

## 計算量・制約

セル数 $S$、ごみ数 $L$、満充電 $E$ として最悪時間・領域 $O(S2^L(E+1))$。最大残量表自体は $O(S2^L)$。
