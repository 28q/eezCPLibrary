---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_44.cpp
    title: tests/sequence_grid2_44.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_44_samples.cpp
    title: tests/sequence_grid2_44_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/KnightThreatKingRoute.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/KnightThreatKingRoute.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/KnightThreatKingRoute.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/KnightThreatKingRoute.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/KnightThreatKingRoute.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline std::optional<std::vector<Cell>> knight_threat_king_route(const Bits\
    \ &a) {\n  auto [h, w] = detail::shape(a);\n  int s = -1, t = -1;\n  std::vector<bool>\
    \ blocked(h * w);\n  for (int p = 0; p < h * w; ++p) {\n    char v = a[p / w][p\
    \ % w];\n    if (v == 'A' || v == 'B') {\n      int &j = v == 'A' ? s : t;\n \
    \     if (j >= 0) {\n        throw std::invalid_argument(\"duplicate endpoint\"\
    );\n      }\n      j = p;\n    } else if (v == 'Z') {\n      blocked[p] = true;\n\
    \      for (int dr = -2; dr <= 2; ++dr) {\n        for (int dc = -2; dc <= 2;\
    \ ++dc) {\n          if (std::abs(dr) * std::abs(dc) == 2) {\n            int\
    \ r = p / w + dr, c = p % w + dc;\n            if (r >= 0 && r < h && c >= 0 &&\
    \ c < w) {\n              blocked[r * w + c] = true;\n            }\n        \
    \  }\n        }\n      }\n    } else if (v != '.') {\n      throw std::invalid_argument(\"\
    board\");\n    }\n  }\n  if (s < 0 || t < 0) {\n    throw std::invalid_argument(\"\
    missing endpoint\");\n  }\n  blocked[s] = blocked[t] = false;\n  std::vector<int>\
    \ parent(h * w, -1), q{s};\n  parent[s] = s;\n  for (std::size_t i = 0; i < q.size()\
    \ && parent[t] < 0; ++i) {\n    int p = q[i];\n    for (int dr = -1; dr <= 1;\
    \ ++dr) {\n      for (int dc = -1; dc <= 1; ++dc) {\n        int r = p / w + dr,\
    \ c = p % w + dc;\n        if (r < 0 || r >= h || c < 0 || c >= w) {\n       \
    \   continue;\n        }\n        int z = r * w + c;\n        if (!blocked[z]\
    \ && parent[z] < 0) {\n          parent[z] = p;\n          q.push_back(z);\n \
    \       }\n      }\n    }\n  }\n  if (parent[t] < 0) {\n    return {};\n  }\n\
    \  std::vector<Cell> path;\n  for (int p = t;; p = parent[p]) {\n    path.push_back({p\
    \ / w, p % w});\n    if (p == s) {\n      break;\n    }\n  }\n  std::reverse(path.begin(),\
    \ path.end());\n  return path;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/KnightThreatKingRoute.hpp
  requiredBy:
  - tests/sequence_grid2_44_samples.cpp
  - tests/sequence_grid2_44.cpp
  timestamp: '2026-12-28 18:03:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/KnightThreatKingRoute.hpp
layout: document
title: "\u56FA\u5B9A\u30CA\u30A4\u30C8\u306E\u5229\u304D\u3092\u907F\u3051\u308B\u30AD\
  \u30F3\u30B0\u306E\u6700\u77ED\u7D4C\u8DEF\u3092\u6C42\u3081\u308B"
---

AからBへ八近傍を1歩で進む。Zのマスとナイトの利くマスには入れないが、出発点と目的地は例外とする。最短手数と一経路を求める。

## API

`knight_threat_king_route(board)`。A/Bを各一つ置く。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/KnightThreatKingRoute.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    Bits b;b.emplace_back("AB");assert(knight_threat_king_route(b)->size()==2);
}
~~~
{% endraw %}

## 正当性

各騎士の固定8候補を先に禁止してから、許されたセルのみで等長辺の幅優先探索を行う。親を引けば最短の一例になる。

## 計算量・制約

時間・空間 $O(HW)$。
