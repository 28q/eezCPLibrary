---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_40.cpp
    title: tests/sequence_grid2_40.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_40_samples.cpp
    title: tests/sequence_grid2_40_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/GoAreaTerritoryScore.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GoAreaTerritoryScore.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/GoAreaTerritoryScore.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/GoAreaTerritoryScore.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GoAreaTerritoryScore.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nstruct GoAreaScore {\n  int black = 0, white = 0, neutral = 0;\n  Bits owners;\n\
    };\ninline GoAreaScore go_area_territory_score(const Bits &g) {\n  auto [h, w]\
    \ = detail::shape(g);\n  GoAreaScore z;\n  z.owners = g;\n  std::vector<bool>\
    \ seen(h * w);\n  for (int p = 0; p < h * w; ++p) {\n    char c = g[p / w][p %\
    \ w];\n    if (c == 'X') {\n      ++z.black;\n      continue;\n    }\n    if (c\
    \ == 'O') {\n      ++z.white;\n      continue;\n    }\n    if (c != '.') {\n \
    \     throw std::invalid_argument(\"go board\");\n    }\n    if (seen[p]) {\n\
    \      continue;\n    }\n    int adj = 0;\n    std::vector<int> q{p};\n    seen[p]\
    \ = true;\n    for (std::size_t j = 0; j < q.size(); ++j) {\n      int u = q[j];\n\
    \      for (int d = 0; d < 4; ++d) {\n        int r = u / w + detail::dr[d], s\
    \ = u % w + detail::dc[d];\n        if (r < 0 || r >= h || s < 0 || s >= w) {\n\
    \          continue;\n        }\n        char x = g[r][s];\n        if (x == 'X')\
    \ {\n          adj |= 1;\n        } else if (x == 'O') {\n          adj |= 2;\n\
    \        } else if (!seen[r * w + s] && x == '.') {\n          seen[r * w + s]\
    \ = true;\n          q.push_back(r * w + s);\n        }\n      }\n    }\n    char\
    \ own = adj == 1 ? 'X' : adj == 2 ? 'O' : '.';\n    (adj == 1 ? z.black : adj\
    \ == 2 ? z.white : z.neutral) += int(q.size());\n    for (int u : q) {\n     \
    \ z.owners[u / w][u % w] = own;\n    }\n  }\n  return z;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/GoAreaTerritoryScore.hpp
  requiredBy:
  - tests/sequence_grid2_40.cpp
  - tests/sequence_grid2_40_samples.cpp
  timestamp: '2026-12-28 17:13:56+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/GoAreaTerritoryScore.hpp
layout: document
title: "\u56F2\u7881\u306E\u7D42\u5C40\u76E4\u3067\u77F3\u3068\u4E00\u8272\u306E\u307F\
  \u304C\u56F2\u3080\u7A7A\u70B9\u3092\u96C6\u8A08\u3059\u308B"
---

死石処理の済んだ囲碁盤を与える。各色の石自体と、一色の石だけを境界に持つ空点の四近傍領域を足し、両色の面積得点と中立点を求める。

## API

`go_area_territory_score(board)`。Xは黒、Oは白、.は空点。死活・劫・コミを判定しない。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/GoAreaTerritoryScore.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    Bits b; b.emplace_back("X.X"); b.emplace_back("XXX"); auto z=go_area_territory_score(b); assert(z.black==6 && z.neutral==0);
}
~~~
{% endraw %}

## 正当性

同じ空連結成分の点はすべて同一の石境界に面する。探索中に接する色の集合を記録し、一色だけなら全点をその色、どちらも無いか両方なら中立とする。

## 計算量・制約

時間・空間 $O(HW)$。
