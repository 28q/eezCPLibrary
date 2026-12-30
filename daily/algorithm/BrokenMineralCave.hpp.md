---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_08.cpp
    title: tests/sequence_grid2_08.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_08_samples.cpp
    title: tests/sequence_grid2_08_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/BrokenMineralCave.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BrokenMineralCave.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/BrokenMineralCave.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/BrokenMineralCave.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BrokenMineralCave.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline Bits broken_mineral_cave(Bits g, const std::vector<int> &rows) {\n\
    \  auto [h, w] = detail::bits(g);\n  if (!h || !w) {\n    throw std::invalid_argument(\"\
    empty\");\n  }\n  auto fill = [&](std::vector<char> &seen, std::vector<int> &queue)\
    \ {\n    for (std::size_t k = 0; k < queue.size(); ++k) {\n      int v = queue[k];\n\
    \      for (int d = 0; d < 4; ++d) {\n        int r = v / w + detail::dr[d], c\
    \ = v % w + detail::dc[d];\n        if (r < 0 || r >= h || c < 0 || c >= w ||\
    \ g[r][c] != '1' || seen[r * w + c]) {\n          continue;\n        }\n     \
    \   seen[r * w + c] = 1;\n        queue.push_back(r * w + c);\n      }\n    }\n\
    \  };\n  auto hanging = [&]() {\n    std::vector<char> seen(h * w);\n    std::vector<int>\
    \ floor;\n    for (int j = 0; j < w; ++j) {\n      if (g.back()[j] == '1') {\n\
    \        floor.push_back((h - 1) * w + j);\n        seen[floor.back()] = 1;\n\
    \      }\n    }\n    fill(seen, floor);\n    std::vector<int> flies;\n    for\
    \ (int v = 0; v < h * w; ++v) {\n      if (g[v / w][v % w] == '1' && !seen[v])\
    \ {\n        flies.push_back(v);\n      }\n    }\n    return flies;\n  };\n  if\
    \ (!hanging().empty()) {\n    throw std::invalid_argument(\"floating initial minerals\"\
    );\n  }\n  bool left = true;\n  for (int r : rows) {\n    if (r < 0 || r >= h)\
    \ {\n      throw std::invalid_argument(\"shot height\");\n    }\n    auto pos\
    \ = left ? g[r].find('1') : g[r].rfind('1');\n    left = !left;\n    if (pos ==\
    \ std::string::npos) {\n      continue;\n    }\n    g[r][pos] = '0';\n    auto\
    \ cluster = hanging();\n    if (cluster.empty()) {\n      continue;\n    }\n \
    \   std::vector<char> mask(h * w);\n    std::vector<int> connected{cluster[0]};\n\
    \    mask[cluster[0]] = 1;\n    fill(mask, connected);\n    if (connected.size()\
    \ != cluster.size()) {\n      throw std::invalid_argument(\"multiple falling clusters\"\
    );\n    }\n    for (int v : cluster) {\n      g[v / w][v % w] = '0';\n    }\n\
    \    int drop = h;\n    for (int j = 0; j < w; ++j) {\n      int floor = h;\n\
    \      for (int i = h - 1; i >= 0; --i) {\n        if (g[i][j] == '1') {\n   \
    \       floor = i;\n        } else if (mask[i * w + j]) {\n          drop = std::min(drop,\
    \ floor - i - 1);\n        }\n      }\n    }\n    for (int v : cluster) {\n  \
    \    g[v / w + drop][v % w] = '1';\n    }\n  }\n  return g;\n}\n} // namespace\
    \ eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/BrokenMineralCave.hpp
  requiredBy:
  - tests/sequence_grid2_08_samples.cpp
  - tests/sequence_grid2_08.cpp
  timestamp: '2026-12-27 02:46:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/BrokenMineralCave.hpp
layout: document
title: "\u884C\u65B9\u5411\u306E\u5148\u982D\u30BB\u30EB\u524A\u9664\u3068\u975E\u652F\
  \u6301\u56DB\u9023\u7D50\u6210\u5206\u306E\u843D\u4E0B"
---

床に支えられた鉱石の洞窟に、指定された行へ左・右交互に棒を投げる。最初の鉱石を砕き、床と四連結でなくなった一つの塊を形のまま垂直に落とす。全投擲後の盤面を求める。

## API

`broken_mineral_cave(g,rows)`。1が鉱石、最初は左から投げる。rowsは上から数えた0始まりの行。初期鉱石はすべて床に連結し、各投擲で浮く四連結成分は高々一つとする。満たさなければ例外。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/BrokenMineralCave.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto a=broken_mineral_cave({"011","010","010"},{1});
    assert((a==Bits{"000","011","010"}));
}
~~~
{% endraw %}

## 正当性

床から洪水探索して支えられた鉱石を残す。浮いた塊だけを一旦取り出し、列を下から走査すると各構成セルの下端・直近の支持物までの落下可能距離が分かる。その全セルの最小値が、最初の衝突まで剛体として落ちる距離である。

## 計算量・制約

セル数 $N=HW$、投擲数 $K$。時間 $O(N+KN)$、領域 $O(N)$。
