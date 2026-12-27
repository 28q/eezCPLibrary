---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_35.cpp
    title: tests/sequence_grid2_35.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_35_samples.cpp
    title: tests/sequence_grid2_35_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ReadingOrderRailCollision.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ReadingOrderRailCollision.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/ReadingOrderRailCollision.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/ReadingOrderRailCollision.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ReadingOrderRailCollision.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <string_view>\n\
    namespace eez::daily::board {\nstruct RailCrash {\n  Cell at;\n  std::uint64_t\
    \ tick;\n};\ninline std::optional<RailCrash> reading_order_rail_collision(std::vector<std::string>\
    \ a,\n                                                             std::uint64_t\
    \ limit) {\n  auto [h, w] = detail::shape(a);\n  struct Cart {\n    int r, c,\
    \ d, t;\n  };\n  std::vector<Cart> carts;\n  std::vector<int> occ(h * w, -1),\
    \ order;\n  for (int r = 0; r < h; ++r) {\n    for (int c = 0; c < w; ++c) {\n\
    \      char ch = a[r][c];\n      auto f = std::string_view(\"^>v<\").find(ch);\n\
    \      if (f != std::string_view::npos) {\n        int i = carts.size();\n   \
    \     carts.push_back({r, c, int(f), 0});\n        occ[r * w + c] = i;\n     \
    \   order.push_back(i);\n        a[r][c] = f % 2 ? '-' : '|';\n      } else if\
    \ (std::string_view(\" -|+/\\\\\").find(ch) == std::string_view::npos) {\n   \
    \     throw std::invalid_argument(\"track glyph\");\n      }\n    }\n  }\n  if\
    \ (carts.size() < 2) {\n    return {};\n  }\n  for (std::uint64_t t = 0; t < limit;\
    \ ++t) {\n    std::sort(order.begin(), order.end(), [&](int x, int y) {\n    \
    \  return std::pair{carts[x].r, carts[x].c} < std::pair{carts[y].r, carts[y].c};\n\
    \    });\n    for (int i : order) {\n      auto &v = carts[i];\n      occ[v.r\
    \ * w + v.c] = -1;\n      v.r += detail::dr[v.d];\n      v.c += detail::dc[v.d];\n\
    \      if (v.r < 0 || v.c < 0 || v.r >= h || v.c >= w || a[v.r][v.c] == ' ') {\n\
    \        throw std::invalid_argument(\"off track\");\n      }\n      int &here\
    \ = occ[v.r * w + v.c];\n      if (here >= 0) {\n        return RailCrash{{v.r,\
    \ v.c}, t + 1};\n      }\n      here = i;\n      char ch = a[v.r][v.c];\n    \
    \  if (ch == '/') {\n        v.d ^= 1;\n      } else if (ch == '\\\\') {\n   \
    \     v.d ^= 3;\n      } else if (ch == '+') {\n        v.d = (v.d + v.t + 3)\
    \ % 4;\n        v.t = (v.t + 1) % 3;\n      } else if ((ch == '|') != (v.d % 2\
    \ == 0)) {\n        throw std::invalid_argument(\"broken rail\");\n      }\n \
    \   }\n  }\n  return {};\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ReadingOrderRailCollision.hpp
  requiredBy:
  - tests/sequence_grid2_35_samples.cpp
  - tests/sequence_grid2_35.cpp
  timestamp: '2026-12-27 18:25:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ReadingOrderRailCollision.hpp
layout: document
title: "\u8AAD\u66F8\u9806\u306B\u8D70\u308B\u30C8\u30ED\u30C3\u30B3\u304C\u6700\u521D\
  \u306B\u885D\u7A81\u3059\u308B\u30DE\u30B9\u3068\u6642\u523B\u3092\u6C42\u3081\u308B"
---

レール図のトロッコが上から下・左から右の順で各tickに一歩進む。曲線で向きを変え、交差点では各車が左・直進・右を繰り返す。指定tickまでの最初の同一マス衝突を求める。

## API

`reading_order_rail_collision(tracks,tick_limit)`。レールは | - / バックスラッシュ +、車は ^ > v <。各車の真下には対応する直線があるものとする。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ReadingOrderRailCollision.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto v=reading_order_rail_collision({">-<"},1); assert((v && v->at==Cell{0,1} && v->tick==1));
}
~~~
{% endraw %}

## 正当性

各tick開始時の位置で処理順を固定する。移動前に元位置を占有表から外し、移動先に既動車・未動車のどちらがいてもその瞬間に衝突とする。車ごとの交差点カウンタを保持するので、曲がる順序は個別に再現される。

## 計算量・制約

車数 $P$、時刻上限 $T$ として時間 $O(HW+TP\log(P+2))$、空間 $O(HW+P)$。
