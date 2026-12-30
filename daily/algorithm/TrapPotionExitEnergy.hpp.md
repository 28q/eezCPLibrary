---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_31.cpp
    title: tests/sequence_grid2_31.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_31_samples.cpp
    title: tests/sequence_grid2_31_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TrapPotionExitEnergy.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TrapPotionExitEnergy.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/TrapPotionExitEnergy.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/TrapPotionExitEnergy.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TrapPotionExitEnergy.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline std::optional<std::int64_t> trap_potion_exit_energy(const Matrix &a,\
    \ int initial, Cell s,\n                                                     \
    \      Cell g) {\n  auto [h, w] = detail::shape(a);\n  int n = h * w;\n  auto\
    \ id = [&](Cell p) {\n    if (p.r < 0 || p.c < 0 || p.r >= h || p.c >= w || a[p.r][p.c]\
    \ != 0) {\n      throw std::invalid_argument(\"empty endpoint\");\n    }\n   \
    \ return p.r * w + p.c;\n  };\n  int start = id(s), goal = id(g);\n  if (initial\
    \ < 0) {\n    throw std::invalid_argument(\"energy\");\n  }\n  std::vector<int>\
    \ comp(n, -1), trap(n, -1), pos, amount;\n  for (int i = 0; i < n; ++i) {\n  \
    \  int v = a[i / w][i % w];\n    if (v < -100000 || v > 99999) {\n      throw\
    \ std::invalid_argument(\"cave value\");\n    }\n    if (v < 0 && v != -100000)\
    \ {\n      trap[i] = pos.size();\n      pos.push_back(i);\n      amount.push_back(-v);\n\
    \    }\n  }\n  int T = pos.size();\n  if (T > 15) {\n    throw std::length_error(\"\
    trap count\");\n  }\n  auto neighbors = [&](int i, auto f) {\n    for (int d =\
    \ 0; d < 4; ++d) {\n      int r = i / w + detail::dr[d], c = i % w + detail::dc[d];\n\
    \      if (r >= 0 && c >= 0 && r < h && c < w) {\n        f(r * w + c);\n    \
    \  }\n    }\n  };\n  std::vector<std::int64_t> gain;\n  std::vector<unsigned>\
    \ touch;\n  for (int i = 0; i < n; ++i) {\n    if (comp[i] < 0 && a[i / w][i %\
    \ w] >= 0) {\n      int z = gain.size();\n      gain.push_back(0);\n      touch.push_back(0);\n\
    \      std::vector<int> q{i};\n      comp[i] = z;\n      for (std::size_t t =\
    \ 0; t < q.size(); ++t) {\n        int j = q[t];\n        gain[z] += a[j / w][j\
    \ % w];\n        neighbors(j, [&](int v) {\n          if (trap[v] >= 0) {\n  \
    \          touch[z] |= 1U << trap[v];\n          } else if (a[v / w][v % w] >=\
    \ 0 && comp[v] < 0) {\n            comp[v] = z;\n            q.push_back(v);\n\
    \          }\n        });\n      }\n    }\n  }\n  int sc = comp[start], gc = comp[goal];\n\
    \  std::vector<int> nearby;\n  for (int j = 0; j < int(gain.size()); ++j) {\n\
    \    if (touch[j] && j != sc) {\n      nearby.push_back(j);\n    }\n  }\n  std::vector<unsigned>\
    \ adj(T);\n  for (int t = 0; t < T; ++t) {\n    neighbors(pos[t], [&](int v) {\n\
    \      if (trap[v] >= 0) {\n        adj[t] |= 1U << trap[v];\n      }\n    });\n\
    \  }\n  unsigned end = 1U << T;\n  std::vector<bool> ok(end);\n  ok[0] = true;\n\
    \  std::optional<std::int64_t> ans;\n  for (unsigned mask = 0; mask < end; ++mask)\
    \ {\n    if (ok[mask]) {\n      auto energy = initial + gain[sc];\n      unsigned\
    \ choices = touch[sc];\n      bool escape = sc == gc;\n      for (int t = 0; t\
    \ < T; ++t) {\n        if (mask & (1U << t)) {\n          energy -= amount[t];\n\
    \          choices |= adj[t];\n        }\n      }\n      for (int j : nearby)\
    \ {\n        if (touch[j] & mask) {\n          energy += gain[j];\n          choices\
    \ |= touch[j];\n          if (j == gc) {\n            escape = true;\n       \
    \   }\n        }\n      }\n      if (escape && (!ans || *ans < energy)) {\n  \
    \      ans = energy;\n      }\n      for (int t = 0; t < T; ++t) {\n        if\
    \ (!(mask & (1U << t)) && (choices & (1U << t)) && energy >= amount[t]) {\n  \
    \        ok[mask | (1U << t)] = true;\n        }\n      }\n    }\n  }\n  return\
    \ ans;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/TrapPotionExitEnergy.hpp
  requiredBy:
  - tests/sequence_grid2_31_samples.cpp
  - tests/sequence_grid2_31.cpp
  timestamp: '2026-12-27 18:09:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TrapPotionExitEnergy.hpp
layout: document
title: "\u521D\u56DE\u3060\u3051\u9802\u70B9\u91CD\u307F\u3092\u52A0\u7B97\u3059\u308B\
  \u975E\u8CA0\u6B8B\u91CF\u5236\u7D04\u4ED8\u304D\u7D4C\u8DEF\u306E\u6700\u5927\u7D42\
  \u7AEF\u5024"
---

正のセルの薬は一度だけ回収でき、負のセルの罠を初めて踏むときは残量から費用を支払う。壁つき四近傍盤、初期残量、入口・出口に対し、出口で得られるエネルギーの最大値を求める。

## API

`trap_potion_exit_energy(board,initial,start,goal)`。−100000は壁、それより大きな負数は罠。出入口は0。罠は15個以下。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/TrapPotionExitEnergy.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=trap_potion_exit_energy({{0,-2,0},{4,-100000,1}},0,{0,0},{0,2}); assert(p && *p==3);
}
~~~
{% endraw %}

## 正当性

罠以外の連結成分内は無料で自由に往復できるので、到達した全成分の薬を回収してよい。踏んだ罠の集合を固定すると、到達領域は入口の成分とそれらに隣接する成分で決まり、残量も一意。現在到達できる未踏の罠を支払える場合だけ集合に加える。

## 計算量・制約

罠数 $T$ とし時間 $O(HW+2^T T^2)$、空間 $O(HW+2^T+T^2)$。罠に接する成分は高々 $4T$。
