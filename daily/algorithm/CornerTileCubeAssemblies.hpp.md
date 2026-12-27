---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_26.cpp
    title: tests/sequence_grid2_26.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_26_samples.cpp
    title: tests/sequence_grid2_26_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CornerTileCubeAssemblies.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CornerTileCubeAssemblies.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/CornerTileCubeAssemblies.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/CornerTileCubeAssemblies.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CornerTileCubeAssemblies.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <array>\n\
    namespace eez::daily::board {\ninline std::uint64_t corner_tile_cube_assemblies(const\
    \ std::vector<std::array<int, 4>> &tiles) {\n  using A = std::array<int, 4>;\n\
    \  using U = std::uint64_t;\n  if (tiles.size() > 400) {\n    throw std::length_error(\"\
    tile count\");\n  }\n  int n = tiles.size();\n  auto rot = [](A a) {\n    std::rotate(a.begin(),\
    \ a.begin() + 1, a.end());\n    return a;\n  };\n  auto key = [&](A a) {\n   \
    \ A m = a;\n    for (int k = 1; k < 4; ++k) {\n      a = rot(a);\n      m = std::min(m,\
    \ a);\n    }\n    return m;\n  };\n  std::vector<A> keys;\n  std::map<A, std::pair<int,\
    \ int>> stock;\n  for (auto a : tiles) {\n    A t = key(a);\n    keys.push_back(t);\n\
    \    auto &s = stock[t];\n    ++s.first;\n    if (!s.second) {\n      A v = a;\n\
    \      for (int k = 0; k < 4; ++k) {\n        if (v == a) {\n          ++s.second;\n\
    \        }\n        v = rot(v);\n      }\n    }\n  }\n  U ans = 0;\n  for (int\
    \ i = 0; i < n; ++i) {\n    --stock[keys[i]].first;\n    auto a = tiles[i];\n\
    \    for (int j = i + 1; j < n; ++j) {\n      --stock[keys[j]].first;\n      for\
    \ (int o = 0; o < 4; ++o) {\n        U ways = 1;\n        std::array<A, 4> used{};\n\
    \        for (int k = 0; k < 4; ++k) {\n          int p = (k + 1) % 4;\n     \
    \     A req = key({a[p], a[k], tiles[j][(o - k + 4) % 4], tiles[j][(o - p + 4)\
    \ % 4]});\n          auto it = stock.find(req);\n          if (it == stock.end())\
    \ {\n            ways = 0;\n            break;\n          }\n          int left\
    \ = it->second.first - std::count(used.begin(), used.begin() + k, req);\n    \
    \      if (left <= 0) {\n            ways = 0;\n            break;\n         \
    \ }\n          used[k] = req;\n          ways *= unsigned(left * it->second.second);\n\
    \        }\n        ans += ways;\n      }\n      ++stock[keys[j]].first;\n   \
    \ }\n  }\n  return ans;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/CornerTileCubeAssemblies.hpp
  requiredBy:
  - tests/sequence_grid2_26_samples.cpp
  - tests/sequence_grid2_26.cpp
  timestamp: '2026-12-27 17:31:54+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CornerTileCubeAssemblies.hpp
layout: document
title: "\u56DB\u9685\u306E\u8272\u304C\u4E00\u81F4\u3059\u308B\u516D\u679A\u306E\u30BF\
  \u30A4\u30EB\u3067\u7ACB\u65B9\u4F53\u3092\u7D44\u3080\u65B9\u6CD5\u3092\u6570\u3048\
  \u308B"
---

四隅に色があり片面に番号と向きのあるタイルから異なる六枚を選んで立方体を作る。全頂点で三枚の色が一致する組み方を、立方体全体の回転を同一として数える。

## API

`corner_tile_cube_assemblies(tiles)`。各面の四隅は外から見て時計回り。反転不可。400枚以下。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/CornerTileCubeAssemblies.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    std::vector<std::array<int,4>> tiles(6,{0,0,0,0}); assert(corner_tile_cube_assemblies(tiles)==122880);
}
~~~
{% endraw %}

## 正当性

使った番号の最小を上面に固定し、その印の向きも固定すれば、全体の回転による重複がなくなる。下面とその回転を選び、四側面が要求する時計回りの四色を求める。同じ回転型を既に使った枚数だけ残数から引き、その型で一致する向き数も掛ける。

## 計算量・制約

$N$ 枚で時間 $O(N^2\log N)$、空間 $O(N)$。
