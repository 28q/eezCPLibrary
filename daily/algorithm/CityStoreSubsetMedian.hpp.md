---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_27.cpp
    title: tests/sequence_grid2_27.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_27_samples.cpp
    title: tests/sequence_grid2_27_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CityStoreSubsetMedian.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CityStoreSubsetMedian.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/CityStoreSubsetMedian.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/CityStoreSubsetMedian.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CityStoreSubsetMedian.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline std::optional<std::pair<std::int64_t, std::vector<int>>>\ncity_store_subset_median(const\
    \ std::vector<Cell> &homes, const std::vector<Cell> &sites, int k) {\n  using\
    \ I = std::int64_t;\n  int n = sites.size();\n  if (sites.size() > 20 || homes.size()\
    \ > 1000000 || k < 0 || k > n) {\n    throw std::invalid_argument(\"store count\"\
    );\n  }\n  if (!k && !homes.empty()) {\n    return std::nullopt;\n  }\n  std::vector<int>\
    \ cur, ans;\n  I best = std::numeric_limits<I>::max();\n  auto search = [&](auto\
    \ &&self, int i, const std::vector<I> &dist) -> void {\n    if (int(cur.size())\
    \ == k) {\n      I total = 0;\n      for (I x : dist) {\n        total += x;\n\
    \      }\n      if (total < best) {\n        best = total;\n        ans = cur;\n\
    \      }\n      return;\n    }\n    for (int t = i; t <= n - (k - int(cur.size()));\
    \ ++t) {\n      auto d = dist;\n      for (std::size_t j = 0; j < homes.size();\
    \ ++j) {\n        I v = std::abs(I(homes[j].r) - sites[t].r) + std::abs(I(homes[j].c)\
    \ - sites[t].c);\n        d[j] = std::min(d[j], v);\n      }\n      cur.push_back(t);\n\
    \      self(self, t + 1, d);\n      cur.pop_back();\n    }\n  };\n  search(search,\
    \ 0, std::vector<I>(homes.size(), std::numeric_limits<I>::max()));\n  return std::pair{best,\
    \ ans};\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/CityStoreSubsetMedian.hpp
  requiredBy:
  - tests/sequence_grid2_27.cpp
  - tests/sequence_grid2_27_samples.cpp
  timestamp: '2026-12-27 17:55:14+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CityStoreSubsetMedian.hpp
layout: document
title: "K \u70B9\u9078\u629E\u306B\u3088\u308B\u6700\u8FD1\u508D\u30DE\u30F3\u30CF\
  \u30C3\u30BF\u30F3\u8DDD\u96E2\u7DCF\u548C\u6700\u5C0F\u5316"
---

住宅と店舗候補の格子座標、残す店舗数 K に対し、各住宅から最寄りの選択店舗までのマンハッタン距離の総和を最小化する。

## API

`city_store_subset_median(houses,sites,k)`。候補20以下。住宅があって店舗数0なら nullopt。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/CityStoreSubsetMedian.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto v=city_store_subset_median({{0,0},{0,3}},{{0,2},{9,0}},1); assert(v && v->first==3 && v->second[0]==0);
}
~~~
{% endraw %}

## 正当性

選ぶ店舗の番号を昇順に列挙すれば各 K 部分集合が一度だけ現れる。探索中の住宅別最短距離を新しい店舗との距離で更新して葉で合計する。

## 計算量・制約

$P$ 候補、$H$ 住宅として時間上界 $O((H+1)2^P)$、空間 $O((H+1)(K+1))$。
