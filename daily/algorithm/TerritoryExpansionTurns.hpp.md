---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_09.cpp
    title: tests/sequence_grid2_09.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_09_samples.cpp
    title: tests/sequence_grid2_09_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TerritoryExpansionTurns.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TerritoryExpansionTurns.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/TerritoryExpansionTurns.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/TerritoryExpansionTurns.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TerritoryExpansionTurns.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nstruct TerritoryResult {\n  Matrix owner;\n  std::vector<int> counts;\n};\n\
    inline TerritoryResult territory_expansion_turns(Matrix a, const std::vector<int>\
    \ &speed) {\n  auto [h, w] = detail::shape(a);\n  if (speed.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()))\
    \ {\n    throw std::length_error(\"factions\");\n  }\n  int p = static_cast<int>(speed.size());\n\
    \  std::vector<std::queue<int>> front(p);\n  std::vector<int> count(p);\n  for\
    \ (int v : speed) {\n    if (v <= 0) {\n      throw std::invalid_argument(\"speed\"\
    );\n    }\n  }\n  for (int i = 0; i < h; ++i) {\n    for (int j = 0; j < w; ++j)\
    \ {\n      int c = a[i][j];\n      if (c < -2 || c >= p) {\n        throw std::invalid_argument(\"\
    owner\");\n      }\n      if (c >= 0) {\n        front[c].push(i * w + j);\n \
    \       ++count[c];\n      }\n    }\n  }\n  for (;;) {\n    bool changed = false;\n\
    \    for (int side = 0; side < p; ++side) {\n      auto &q = front[side];\n  \
    \    for (int layer = 0; layer < speed[side] && !q.empty(); ++layer) {\n     \
    \   auto n = q.size();\n        while (n--) {\n          int u = q.front();\n\
    \          q.pop();\n          for (int d = 0; d < 4; ++d) {\n            int\
    \ r = u / w + detail::dr[d], c = u % w + detail::dc[d];\n            if (r < 0\
    \ || r >= h || c < 0 || c >= w || a[r][c] != -1) {\n              continue;\n\
    \            }\n            a[r][c] = side;\n            ++count[side];\n    \
    \        changed = true;\n            q.push(r * w + c);\n          }\n      \
    \  }\n      }\n    }\n    if (!changed) {\n      break;\n    }\n  }\n  return\
    \ {std::move(a), std::move(count)};\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/TerritoryExpansionTurns.hpp
  requiredBy:
  - tests/sequence_grid2_09.cpp
  - tests/sequence_grid2_09_samples.cpp
  timestamp: '2026-12-27 02:46:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TerritoryExpansionTurns.hpp
layout: document
title: "\u5404\u9663\u55B6\u306E\u901F\u5EA6\u3068\u624B\u756A\u306B\u5F93\u3063\u3066\
  \u7A7A\u304D\u30DE\u30B9\u3092\u5360\u6709\u3059\u308B"
---

壁・空きマスと各陣営の初期領土を与える。陣営0,1,…が順に、自陣から自陣と空きが使える経路で速度分以内に届く全空きセルを占有する。これを繰り返した最終領土を求める。

## API

`territory_expansion_turns(a,speed)`。−2が壁、−1が空き、非負は陣営番号。全陣営の速度は正。境界は閉じている。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/TerritoryExpansionTurns.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto a=territory_expansion_turns({{0,-1,-1,-1,1}},{1,2});
    assert((a.counts==std::vector<int>{2,3}));
}
~~~
{% endraw %}

## 正当性

各陣営に独立したBFSの前線を持ち、手番では速度回だけ層を進める。陣営順に所有権を確定するので、他陣営が既に取ったセルは通れない。新規占領が一手もない一巡で今後も変化しない。

## 計算量・制約

セル数 $N=HW$、陣営数 $P$、実行ラウンド数 $R$ として時間 $O(N+PR)$、領域 $O(N+P)$。
