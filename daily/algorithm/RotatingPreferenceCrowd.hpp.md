---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_36.cpp
    title: tests/sequence_grid2_36.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_36_samples.cpp
    title: tests/sequence_grid2_36_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RotatingPreferenceCrowd.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RotatingPreferenceCrowd.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/RotatingPreferenceCrowd.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/RotatingPreferenceCrowd.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RotatingPreferenceCrowd.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <set>\nnamespace\
    \ eez::daily::board {\nstruct CrowdDiffusion {\n  std::set<std::pair<std::int64_t,\
    \ std::int64_t>> points;\n  std::uint64_t empty_ground = 0;\n  std::optional<int>\
    \ first_rest;\n};\ninline CrowdDiffusion rotating_preference_crowd(const std::vector<Cell>\
    \ &start, int rounds) {\n  using I = std::int64_t;\n  using P = std::pair<I, I>;\n\
    \  if (rounds < 0) {\n    throw std::invalid_argument(\"round count\");\n  }\n\
    \  CrowdDiffusion res;\n  auto &a = res.points;\n  for (auto p : start) {\n  \
    \  if (!a.emplace(p.r, p.c).second) {\n      throw std::invalid_argument(\"duplicate\
    \ crowd cell\");\n    }\n  }\n  for (int k = 0; k < rounds; ++k) {\n    std::map<P,\
    \ P> target;\n    std::map<P, int> cnt;\n    for (auto p : a) {\n      auto [r,\
    \ c] = p;\n      bool neighbor = false;\n      for (int y = -1; y <= 1; ++y) {\n\
    \        for (int x = -1; x <= 1; ++x) {\n          if ((x || y) && a.count({r\
    \ + y, c + x})) {\n            neighbor = true;\n          }\n        }\n    \
    \  }\n      if (!neighbor) {\n        continue;\n      }\n      for (int i = 0;\
    \ i < 4; ++i) {\n        int d = (k % 4 + i) % 4;\n        int dr = (d == 1) -\
    \ (d == 0), dc = (d == 3) - (d == 2);\n        I y = r + dr, x = c + dc;\n   \
    \     if (a.count({y, x}) || a.count({y + dc, x + dr}) || a.count({y - dc, x -\
    \ dr})) {\n          continue;\n        }\n        P q{y, x};\n        target.emplace(p,\
    \ q);\n        ++cnt[q];\n        break;\n      }\n    }\n    std::set<P> b;\n\
    \    bool moved = false;\n    for (auto p : a) {\n      auto it = target.find(p);\n\
    \      if (it != target.end() && cnt[it->second] == 1) {\n        b.insert(it->second);\n\
    \        moved = true;\n      } else {\n        b.insert(p);\n      }\n    }\n\
    \    a.swap(b);\n    if (!moved && !res.first_rest) {\n      res.first_rest =\
    \ k + 1;\n    }\n    if (target.empty()) {\n      break;\n    }\n  }\n  if (!a.empty())\
    \ {\n    auto [r, c] = *a.begin();\n    I y = r, x = c, Y = r, X = c;\n    for\
    \ (auto [p, q] : a) {\n      x = std::min(x, q);\n      X = std::max(X, q);\n\
    \      y = std::min(y, p);\n      Y = std::max(Y, p);\n    }\n    auto h = std::uint64_t(Y\
    \ - y + 1), w = std::uint64_t(X - x + 1);\n    if (h > UINT64_MAX / w) {\n   \
    \   throw std::overflow_error(\"crowd area\");\n    }\n    res.empty_ground =\
    \ h * w - a.size();\n  }\n  return res;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/RotatingPreferenceCrowd.hpp
  requiredBy:
  - tests/sequence_grid2_36_samples.cpp
  - tests/sequence_grid2_36.cpp
  timestamp: '2026-12-27 18:25:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RotatingPreferenceCrowd.hpp
layout: document
title: "\u5DE1\u56DE\u512A\u5148\u65B9\u5411\u3068\u79FB\u52D5\u5148\u885D\u7A81\u7981\
  \u6B62\u306E\u540C\u6642\u79FB\u52D5"
---

無限格子上に点集合を与える。八近傍が空の点は留まる。他の点は前方3セルが空く方向を北・南・西・東の巡回優先順で一つ選ぶ。移動先が同じ複数の提案はすべて取り消す。反復ごとに方向の優先順を一つ循環シフトする。 指定回数後の点集合、外接矩形内の空セル数、初めて全点が留まる反復番号。

## API

`rotating_preference_crowd(starts,rounds)`。重複開始点は無効。空き数がuint64に入らない場合は例外。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/RotatingPreferenceCrowd.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto r=rotating_preference_crowd({{0,0},{0,1}},1); assert(r.points.count({-1,0}) && r.points.count({-1,1}));
}
~~~
{% endraw %}

## 正当性

更新前の盤で全提案を先に数える。行先の票数が1のときだけその駒を動かせば、処理順に依存せず複数提案の取消しが再現できる。

## 計算量・制約

駒数 $N$、ラウンド数 $T$ として初期化 $O(N\log N)$、各ラウンド $O(N\log N)$、空間 $O(N)$。
