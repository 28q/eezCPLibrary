---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_06.cpp
    title: tests/sequence_grid2_06.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RetainKInlandLakes.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RetainKInlandLakes.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/RetainKInlandLakes.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/RetainKInlandLakes.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RetainKInlandLakes.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nstruct InlandLakePlan {\n  int filled;\n  Bits board;\n};\ninline std::optional<InlandLakePlan>\
    \ retain_k_inland_lakes(Bits g, int k) {\n  auto [h, w] = detail::shape(g);\n\
    \  if (!h || !w || k < 0) {\n    throw std::invalid_argument(\"dimensions or k\"\
    );\n  }\n  for (auto &row : g) {\n    for (char c : row) {\n      if (c != '.'\
    \ && c != '*') {\n        throw std::invalid_argument(\"terrain\");\n      }\n\
    \    }\n  }\n  std::vector<bool> seen(h * w);\n  std::vector<std::vector<int>>\
    \ lakes;\n  for (int v = 0; v < h * w; ++v) {\n    if (!seen[v] && g[v / w][v\
    \ % w] == '.') {\n      std::vector<int> cells{v};\n      seen[v] = true;\n  \
    \    bool shore = false;\n      for (std::size_t i = 0; i < cells.size(); ++i)\
    \ {\n        int y = cells[i] / w, x = cells[i] % w;\n        shore |= (y == 0\
    \ || y == h - 1 || x == 0 || x == w - 1);\n        for (int d = 0; d < 4; ++d)\
    \ {\n          int r = y + detail::dr[d], c = x + detail::dc[d];\n          if\
    \ (r < 0 || r >= h || c < 0 || c >= w) {\n            continue;\n          }\n\
    \          int u = r * w + c;\n          if (!seen[u] && g[r][c] == '.') {\n \
    \           seen[u] = true;\n            cells.push_back(u);\n          }\n  \
    \      }\n      }\n      if (!shore) {\n        lakes.push_back(std::move(cells));\n\
    \      }\n    }\n  }\n  if (k > static_cast<int>(lakes.size())) {\n    return\
    \ std::nullopt;\n  }\n  std::sort(lakes.begin(), lakes.end(), [](const auto &a,\
    \ const auto &b) {\n    return std::pair{a.size(), a.front()} < std::pair{b.size(),\
    \ b.front()};\n  });\n  int filled = 0;\n  for (std::size_t i = 0; i < lakes.size()\
    \ - static_cast<std::size_t>(k); ++i) {\n    for (int u : lakes[i]) {\n      g[u\
    \ / w][u % w] = '*';\n      ++filled;\n    }\n  }\n  return InlandLakePlan{filled,\
    \ std::move(g)};\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/RetainKInlandLakes.hpp
  requiredBy:
  - tests/sequence_grid2_06.cpp
  timestamp: '2026-12-27 02:30:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RetainKInlandLakes.hpp
layout: document
title: "\u5916\u5468\u3068\u975E\u9023\u7D50\u306A\u56DB\u9023\u7D50\u6210\u5206\u3092\
  \ K \u500B\u6B8B\u3059\u6700\u5C11\u30BB\u30EB\u524A\u9664"
---

長方形の水・陸盤のうち、外周に接しない水の四連結成分を湖とする。湖を選んで成分全体を陸に変え、ちょうど K 湖を残すときの最少埋め立てセル数と完成盤を求める。

## API

`retain_k_inland_lakes(g,k)`。水は `.`、陸は `*`。Kは非負。海の分断・新しい湖の造成は操作に含めない。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/RetainKInlandLakes.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=retain_k_inland_lakes({"***","*.*","***"},0);
    assert(p&&p->filled==1&&p->board[1][1]=='*');
}
~~~
{% endraw %}

## 正当性

外周成分を除いて各湖の面積を数える。同じ湖を部分的に埋めても湖を1個なくせない。異なる湖は独立なので、消すべき個数だけ小さい順に埋めるのが最少。

## 計算量・制約

セル数 $N$、湖数 $L$。時間 $O(N+L\log L)$、領域 $O(N)$。
