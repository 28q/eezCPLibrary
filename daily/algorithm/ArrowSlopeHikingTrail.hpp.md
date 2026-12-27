---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_37.cpp
    title: tests/sequence_grid2_37.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_37_samples.cpp
    title: tests/sequence_grid2_37_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ArrowSlopeHikingTrail.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ArrowSlopeHikingTrail.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/ArrowSlopeHikingTrail.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/ArrowSlopeHikingTrail.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ArrowSlopeHikingTrail.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <string_view>\n\
    namespace eez::daily::board {\ninline std::optional<int> arrow_slope_hiking_trail(const\
    \ std::vector<std::string> &a, Cell s,\n                                     \
    \              Cell t, int cap = 24) {\n  auto [h, w] = detail::shape(a);\n  auto\
    \ inside = [&](int r, int c) { return r >= 0 && c >= 0 && r < h && c < w && a[r][c]\
    \ != '#'; };\n  if (!inside(s.r, s.c) || !inside(t.r, t.c) || cap < 1 || cap >\
    \ 30) {\n    throw std::invalid_argument(\"trail endpoints\");\n  }\n  for (auto\
    \ &r : a) {\n    if (r.find_first_not_of(\"#.^>v<\") != std::string::npos) {\n\
    \      throw std::invalid_argument(\"slope\");\n    }\n  }\n  if (s == t) {\n\
    \    return 0;\n  }\n  int n = h * w, src = s.r * w + s.c, end = t.r * w + t.c;\n\
    \  std::vector<std::vector<std::pair<int, int>>> adj(n);\n  std::vector<int> id(n,\
    \ -1), verts;\n  for (int i = 0; i < n; ++i) {\n    if (a[i / w][i % w] != '#')\
    \ {\n      for (int d = 0; d < 4; ++d) {\n        int y = i / w + detail::dr[d],\
    \ x = i % w + detail::dc[d];\n        if (inside(y, x)) {\n          adj[i].emplace_back(y\
    \ * w + x, d);\n        }\n      }\n      if (i == src || i == end || adj[i].size()\
    \ != 2) {\n        id[i] = verts.size();\n        verts.push_back(i);\n      }\n\
    \    }\n  }\n  if (int(verts.size()) > cap) {\n    throw std::length_error(\"\
    junction budget\");\n  }\n  std::vector<std::vector<std::pair<int, int>>> g(verts.size());\n\
    \  auto can = [&](int i, int d) {\n    char ch = a[i / w][i % w];\n    return\
    \ ch == '.' || ch == std::string_view(\"^>v<\")[d];\n  };\n  for (auto u : verts)\
    \ {\n    for (auto [v, k] : adj[u]) {\n      if (!can(u, k)) {\n        continue;\n\
    \      }\n      int prev = u, at = v, len = 1;\n      bool ok = true;\n      while\
    \ (id[at] < 0) {\n        auto [next, d] = adj[at][0].first == prev ? adj[at][1]\
    \ : adj[at][0];\n        if (!can(at, d)) {\n          ok = false;\n         \
    \ break;\n        }\n        prev = at;\n        at = next;\n        ++len;\n\
    \      }\n      if (ok && at != u) {\n        g[id[u]].emplace_back(id[at], len);\n\
    \      }\n    }\n  }\n  std::map<std::pair<unsigned, int>, int> memo;\n  auto\
    \ solve = [&](auto &&self, unsigned mask, int v) -> int {\n    if (v == id[end])\
    \ {\n      return 0;\n    }\n    auto key = std::pair{mask, v};\n    if (auto\
    \ it = memo.find(key); it != memo.end()) {\n      return it->second;\n    }\n\
    \    int best = -1;\n    for (auto [u, c] : g[v]) {\n      if (!(mask >> u & 1U))\
    \ {\n        int rest = self(self, mask | (1U << u), u);\n        if (rest >=\
    \ 0) {\n          best = std::max(best, c + rest);\n        }\n      }\n    }\n\
    \    memo.emplace(key, best);\n    return best;\n  };\n  int v = solve(solve,\
    \ 1U << id[src], id[src]);\n  if (v < 0) {\n    return {};\n  }\n  return v;\n\
    }\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ArrowSlopeHikingTrail.hpp
  requiredBy:
  - tests/sequence_grid2_37_samples.cpp
  - tests/sequence_grid2_37.cpp
  timestamp: '2026-12-27 18:43:46+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ArrowSlopeHikingTrail.hpp
layout: document
title: "\u659C\u9762\u306E\u5411\u304D\u306B\u5F93\u3044\u540C\u3058\u30BB\u30EB\u3092\
  \u4E8C\u5EA6\u8E0F\u307E\u306A\u3044\u6700\u9577\u5C71\u9053\u3092\u6C42\u3081\u308B"
---

壁・平地・矢印からなる盤で、矢印セルを出るときはその方向にだけ進む。始点から終点までセルを再訪しない道の最長歩数を求める。

## API

`arrow_slope_hiking_trail(board,s,t,junction_limit=24)`。上限は1〜30。探索は指数時間であり広い開放盤には適さない。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ArrowSlopeHikingTrail.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto v=arrow_slope_hiking_trail({".>."},{0,0},{0,2}); assert(v==2);
}
~~~
{% endraw %}

## 正当性

始終点と無向次数が2でないセルを分岐とする。単純路は次数2の通路に入ると逆戻りできず次の分岐まで一意に進むため、通路が許す方向だけを長さ付き辺にする。通路内部は他の通路と交わらない。訪問済み分岐集合を記録した探索は元の盤の単純路と一対一に対応する（長さ違いの並行通路も保持）。

## 計算量・制約

分岐数 $J$、圧縮辺数 $E$ として時間 $O(HW+2^J E\log(2^J J+2))$、空間 $O(HW+J2^J)$。
