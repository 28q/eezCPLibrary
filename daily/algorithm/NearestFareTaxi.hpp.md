---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_15.cpp
    title: tests/sequence_grid2_15.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_15_samples.cpp
    title: tests/sequence_grid2_15_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/NearestFareTaxi.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NearestFareTaxi.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/NearestFareTaxi.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/NearestFareTaxi.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NearestFareTaxi.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <tuple>\n\
    namespace eez::daily::board {\nstruct TaxiDelivery {\n  std::int64_t fuel;\n \
    \ std::vector<int> order;\n};\ninline std::optional<TaxiDelivery>\nnearest_fare_taxi(const\
    \ Bits &g, Cell start, std::int64_t fuel,\n                  const std::vector<std::pair<Cell,\
    \ Cell>> &trips) {\n  auto [h, w] = detail::bits(g);\n  auto valid = [&](Cell\
    \ p) {\n    return p.r >= 0 && p.c >= 0 && p.r < h && p.c < w && g[p.r][p.c] ==\
    \ '0';\n  };\n  if (fuel < 0 || !valid(start) || trips.size() > static_cast<std::size_t>(h\
    \ * w)) {\n    throw std::invalid_argument(\"start/trip count\");\n  }\n  std::vector<bool>\
    \ taken(h * w);\n  for (auto [s, t] : trips) {\n    if (!valid(s) || !valid(t)\
    \ || taken[s.r * w + s.c]) {\n      throw std::invalid_argument(\"trip\");\n \
    \   }\n    taken[s.r * w + s.c] = true;\n  }\n  auto bfs = [&](Cell s) {\n   \
    \ std::vector<int> d(h * w, -1), q{s.r * w + s.c};\n    d[q[0]] = 0;\n    for\
    \ (std::size_t i = 0; i < q.size(); ++i) {\n      int v = q[i];\n      for (int\
    \ j = 0; j < 4; ++j) {\n        Cell p{v / w + detail::dr[j], v % w + detail::dc[j]};\n\
    \        if (valid(p) && d[p.r * w + p.c] < 0) {\n          d[p.r * w + p.c] =\
    \ d[v] + 1;\n          q.push_back(p.r * w + p.c);\n        }\n      }\n    }\n\
    \    return d;\n  };\n  TaxiDelivery out{fuel, {}};\n  std::vector<bool> done(trips.size());\n\
    \  Cell at = start;\n  while (out.order.size() < trips.size()) {\n    auto d =\
    \ bfs(at);\n    int id = -1;\n    std::tuple<int, int, int> best;\n    for (int\
    \ i = 0; i < static_cast<int>(trips.size()); ++i) {\n      auto p = trips[i].first;\n\
    \      int z = d[p.r * w + p.c];\n      if (done[i] || z < 0) {\n        continue;\n\
    \      }\n      auto key = std::tuple{z, p.r, p.c};\n      if (id < 0 || key <\
    \ best) {\n        best = key;\n        id = i;\n      }\n    }\n    if (id <\
    \ 0) {\n      return std::nullopt;\n    }\n    auto [s, t] = trips[id];\n    int\
    \ empty = d[s.r * w + s.c], ride = bfs(s)[t.r * w + t.c];\n    if (ride < 0 ||\
    \ out.fuel < std::int64_t(empty) + ride) {\n      return std::nullopt;\n    }\n\
    \    out.fuel -= empty;\n    if (out.fuel > std::numeric_limits<std::int64_t>::max()\
    \ - ride) {\n      throw std::overflow_error(\"fuel\");\n    }\n    out.fuel +=\
    \ ride;\n    done[id] = true;\n    out.order.push_back(id);\n    at = t;\n  }\n\
    \  return out;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/NearestFareTaxi.hpp
  requiredBy:
  - tests/sequence_grid2_15.cpp
  - tests/sequence_grid2_15_samples.cpp
  timestamp: '2026-12-27 03:28:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/NearestFareTaxi.hpp
layout: document
title: "\u6700\u5BC4\u308A\u59CB\u70B9\u3092\u9078\u3076\u6307\u5B9A\u70B9\u5BFE\u8A2A\
  \u554F\u306E\u6B8B\u91CF\u5236\u7D04\u4ED8\u304D\u30B7\u30DF\u30E5\u30EC\u30FC\u30B7\
  \u30E7\u30F3"
---

壁盤、出発点、燃料と乗客ごとの乗降場所を与える。最短距離、乗車行、乗車列の順で最小の未配達客を選ぶ。移動1辺に燃料1を払い、降車成功時に実車距離の2倍を補給する。

## API

`nearest_fare_taxi(g,start,fuel,trips)`。0=空き、1=壁。乗車点は別々。到着直前に燃料がちょうど0でも補給を受けられるが、足りない燃料を先借りできない。結果はint64以内。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/NearestFareTaxi.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto t=nearest_fare_taxi({"000"},{0,0},2,{{{0,1},{0,2}}});
    assert(t&&t->fuel==2);
}
~~~
{% endraw %}

## 正当性

現在位置からのBFSで全未配達客を距離順・座標順に正しく比較する。選択した乗車点からのBFSで実車距離を求める。乗車点または降車点へ最短経路で届かない時点で、その客へのどの経路でも不足する。

## 計算量・制約

$S=HW$、客数 $P$ として時間 $O(S(P+1))$、領域 $O(S+P)$。
