---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_40.cpp
    title: tests/sequence_grid2_40.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_40_samples.cpp
    title: tests/sequence_grid2_40_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/EdgeWarningExplorers.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EdgeWarningExplorers.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/EdgeWarningExplorers.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/EdgeWarningExplorers.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EdgeWarningExplorers.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <unordered_set>\n\
    namespace eez::daily::board {\nstruct EdgeExplorer {\n  Cell position;\n  int\
    \ dir;\n  std::string program;\n};\nstruct EdgeExplorerEnd {\n  Cell position;\n\
    \  int dir;\n  bool lost;\n};\ninline std::vector<EdgeExplorerEnd>\nedge_warning_explorers(int\
    \ h, int w, const std::vector<EdgeExplorer> &robots) {\n  if (h < 1 || w < 1)\
    \ {\n    throw std::invalid_argument(\"shape\");\n  }\n  std::unordered_set<std::int64_t>\
    \ warn;\n  std::vector<EdgeExplorerEnd> out;\n  for (auto &z : robots) {\n   \
    \ Cell p = z.position;\n    int d = z.dir;\n    if (p.r < 0 || p.r >= h || p.c\
    \ < 0 || p.c >= w || d < 0 || d > 3) {\n      throw std::invalid_argument(\"start\"\
    );\n    }\n    bool lost = false;\n    for (char c : z.program) {\n      if (c\
    \ != 'L' && c != 'R' && c != 'F') {\n        throw std::invalid_argument(\"instruction\"\
    );\n      }\n      if (lost) {\n        continue;\n      }\n      if (c == 'L')\
    \ {\n        d = (d + 3) % 4;\n      } else if (c == 'R') {\n        d = (d +\
    \ 1) % 4;\n      } else {\n        Cell q{p.r + detail::dr[d], p.c + detail::dc[d]};\n\
    \        if (q.r >= 0 && q.r < h && q.c >= 0 && q.c < w) {\n          p = q;\n\
    \        } else if (warn.insert(std::int64_t(p.r) * w + p.c).second) {\n     \
    \     lost = true;\n        }\n      }\n    }\n    out.push_back({p, d, lost});\n\
    \  }\n  return out;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/EdgeWarningExplorers.hpp
  requiredBy:
  - tests/sequence_grid2_40.cpp
  - tests/sequence_grid2_40_samples.cpp
  timestamp: '2026-12-28 17:13:56+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/EdgeWarningExplorers.hpp
layout: document
title: "\u683C\u5B50\u5916\u9077\u79FB\u304C\u767A\u751F\u3057\u305F\u4F4D\u7F6E\u3092\
  \u4FDD\u5B58\u3059\u308B\u8907\u6570\u79FB\u52D5\u547D\u4EE4\u306E\u5B9F\u884C"
---

有限長方形格子上で各駒の開始位置・向き・左右回転/前進列を順に与える。境界から落ちた駒は消え、その地点からの以降の盤外前進は方向によらず無効になる。各駒の最終位置と落下を求める。

## API

`edge_warning_explorers(h,w,programs)`。行は下向き。向きは北東南西の0..3。L/R/Fのみ。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/EdgeWarningExplorers.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    std::vector<EdgeExplorer> a; a.push_back({{0,0},0,"F"}); a.push_back({{0,0},3,"F"}); auto z=edge_warning_explorers(1,1,a); assert(z[0].lost && !z[1].lost);
}
~~~
{% endraw %}

## 正当性

落下の影響は「そのセルに以前の落下印があるか」だけで決まる。命令順で集合に追加し、駒が落ちた後の残り命令は処理しない。

## 計算量・制約

命令総数 $L$、駒数 $K$。ハッシュ集合を用い期待時間 $O(L+K)$、追加空間 $O(K)$。
