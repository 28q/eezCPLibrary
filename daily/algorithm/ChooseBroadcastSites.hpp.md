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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ChooseBroadcastSites.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ChooseBroadcastSites.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/ChooseBroadcastSites.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/ChooseBroadcastSites.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ChooseBroadcastSites.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nstruct BroadcastSites {\n  int time;\n  std::vector<Cell> active;\n};\ninline\
    \ std::optional<BroadcastSites> choose_broadcast_sites(const Matrix &a, int m)\
    \ {\n  auto [h, w] = detail::shape(a);\n  int n = h * w;\n  std::vector<int> sites,\
    \ targets;\n  for (int v = 0; v < n; ++v) {\n    int x = a[v / w][v % w];\n  \
    \  if (x == 0) {\n      targets.push_back(v);\n    } else if (x == 2) {\n    \
    \  sites.push_back(v);\n    } else if (x != 1) {\n      throw std::invalid_argument(\"\
    cell\");\n    }\n  }\n  int C = static_cast<int>(sites.size());\n  if (C > 10\
    \ || m < 0 || m > C) {\n    throw std::invalid_argument(\"site count\");\n  }\n\
    \  if (targets.empty()) {\n    BroadcastSites result{0, {}};\n    for (int j =\
    \ 0; j < m; ++j) {\n      result.active.push_back({sites[j] / w, sites[j] % w});\n\
    \    }\n    return result;\n  }\n  if (m == 0) {\n    return std::nullopt;\n \
    \ }\n  std::vector<std::vector<int>> dist;\n  for (int s : sites) {\n    std::vector<int>\
    \ d(n, n), q{s};\n    d[s] = 0;\n    for (std::size_t i = 0; i < q.size(); ++i)\
    \ {\n      int v = q[i];\n      for (int j = 0; j < 4; ++j) {\n        int r =\
    \ v / w + detail::dr[j], c = v % w + detail::dc[j];\n        if (r >= 0 && r <\
    \ h && c >= 0 && c < w && a[r][c] != 1 && d[r * w + c] == n) {\n          d[r\
    \ * w + c] = d[v] + 1;\n          q.push_back(r * w + c);\n        }\n      }\n\
    \    }\n    dist.emplace_back();\n    for (int t : targets) {\n      dist.back().push_back(d[t]);\n\
    \    }\n  }\n  std::optional<BroadcastSites> out;\n  for (unsigned mask = 0; mask\
    \ < (1u << C); ++mask) {\n    if (std::popcount(mask) != m) {\n      continue;\n\
    \    }\n    int worst = 0;\n    for (std::size_t t = 0; t < targets.size(); ++t)\
    \ {\n      int near = n;\n      for (unsigned p = mask; p; p &= p - 1) {\n   \
    \     near = std::min(near, dist[std::countr_zero(p)][t]);\n      }\n      worst\
    \ = std::max(worst, near);\n    }\n    if ((targets.empty() || worst < n) && (!out\
    \ || worst < out->time)) {\n      out = BroadcastSites{worst, {}};\n      for\
    \ (unsigned p = mask; p; p &= p - 1) {\n        int v = sites[std::countr_zero(p)];\n\
    \        out->active.push_back({v / w, v % w});\n      }\n    }\n  }\n  return\
    \ out;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ChooseBroadcastSites.hpp
  requiredBy:
  - tests/sequence_grid2_15.cpp
  - tests/sequence_grid2_15_samples.cpp
  timestamp: '2026-12-27 03:28:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ChooseBroadcastSites.hpp
layout: document
title: "\u5019\u88DC\u5730\u70B9\u3092\u6307\u5B9A\u6570\u3060\u3051\u8D77\u52D5\u3057\
  \u3066\u5168\u3066\u306E\u5BFE\u8C61\u30BB\u30EB\u306B\u5C4A\u304F\u6700\u5C11\u6642\
  \u9593"
---

壁・対象セル・起動候補の盤で、候補からちょうど M 個を選ぶ。4近傍に1刻で伝播する信号が全ての対象セルに届く最少時間を求める。未選択の候補も通過できるが、そこに届く必要はない。

## API

`choose_broadcast_sites(a,m)`。0=対象、1=壁、2=候補、候補数は10以下。対象がなければ0時間。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ChooseBroadcastSites.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto a=choose_broadcast_sites({{2,2,0}},1);
    assert(a&&a->time==1);
}
~~~
{% endraw %}

## 正当性

各候補からBFSを行い、壁を避けて各対象に到達する時間を保存する。選択集合を固定すればある対象に最初に届く時刻はその集合からの距離の最小値であり、最後の対象の時刻はそれらの最大。全候補部分集合でこの値を比較する。

## 計算量・制約

$S=HW$、候補 $C\le10$、対象 $T$ として時間 $O(S+CS+2^C+\binom CM MT)$、領域 $O(S+CT)$。
