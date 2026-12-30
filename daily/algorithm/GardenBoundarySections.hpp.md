---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_08.cpp
    title: tests/sequence_grid2_08.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/GardenBoundarySections.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GardenBoundarySections.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/GardenBoundarySections.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/GardenBoundarySections.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GardenBoundarySections.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nstruct GardenSection {\n  Cell first;\n  char label;\n  int area;\n  std::int64_t\
    \ perimeter, sides;\n};\ninline std::vector<GardenSection> garden_boundary_sections(const\
    \ Bits &g) {\n  auto [h, w] = detail::shape(g);\n  std::vector<char> seen(h *\
    \ w);\n  std::vector<GardenSection> result;\n  for (int source = 0; source < h\
    \ * w; ++source) {\n    if (!seen[source]) {\n      char mark = g[source / w][source\
    \ % w];\n      GardenSection p{{source / w, source % w}, mark, 0, 0, 0};\n   \
    \   std::queue<int> q;\n      q.push(source);\n      seen[source] = 1;\n     \
    \ auto same = [&](int r, int c) {\n        return r >= 0 && r < h && c >= 0 &&\
    \ c < w && g[r][c] == mark;\n      };\n      while (!q.empty()) {\n        int\
    \ v = q.front();\n        q.pop();\n        ++p.area;\n        int r = v / w,\
    \ c = v % w;\n        for (int d = 0; d < 4; ++d) {\n          int j = (d + 1)\
    \ % 4, rr = r + detail::dr[d], cc = c + detail::dc[d];\n          bool a = same(rr,\
    \ cc), b = same(r + detail::dr[j], c + detail::dc[j]);\n          if (!a) {\n\
    \            ++p.perimeter;\n          } else if (!seen[rr * w + cc]) {\n    \
    \        seen[rr * w + cc] = 1;\n            q.push(rr * w + cc);\n          }\n\
    \          p.sides += (!a && !b) || (a && b && !same(rr + detail::dr[j], cc +\
    \ detail::dc[j]));\n        }\n      }\n      result.push_back(p);\n    }\n  }\n\
    \  return result;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/GardenBoundarySections.hpp
  requiredBy:
  - tests/sequence_grid2_08.cpp
  timestamp: '2026-12-27 02:46:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/GardenBoundarySections.hpp
layout: document
title: "\u540C\u5024\u56DB\u9023\u7D50\u6210\u5206\u3054\u3068\u306E\u9762\u7A4D\u30FB\
  \u5468\u9577\u30FB\u5883\u754C\u76F4\u7DDA\u533A\u9593\u6570"
---

文字盤の同じ文字で四連結な各区画について、面積、露出辺の長さ、外周と穴を取り囲む最大直線区間の本数を求める。同じ直線上でも離れた柵は別々に数える。

## API

`garden_boundary_sections(g)`。任意の1バイト文字を区画の種類とし、結果は行優先の発見順。穴があればその境界も含める。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/GardenBoundarySections.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto a=garden_boundary_sections({"aaa","aba","aaa"});
    assert(a[0].area==8&&a[0].perimeter==16&&a[0].sides==8);
}
~~~
{% endraw %}

## 正当性

各セルの四隅について、両側の直交隣接セルが両方とも区画外なら凸角、両方とも区画内で斜めだけが外なら凹角である。セル辺で作る各境界の折れ曲がりをこれで一度ずつ数えられ、直線柵の本数に一致する。周長は隣が区画外の辺を足す。

## 計算量・制約

時間・領域 $O(HW)$。幅0では行検査 $O(H)$。
