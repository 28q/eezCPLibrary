---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_07.cpp
    title: tests/sequence_grid2_07.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_07_samples.cpp
    title: tests/sequence_grid2_07_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/BlockedRoomLampSight.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BlockedRoomLampSight.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/BlockedRoomLampSight.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/BlockedRoomLampSight.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BlockedRoomLampSight.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nstruct LampSight {\n  Bits lit;\n  int gain;\n  std::optional<Cell> position;\n\
    };\ninline LampSight blocked_room_lamp_sight(const Bits &g) {\n  auto [h, w] =\
    \ detail::shape(g);\n  if (!h || !w) {\n    throw std::invalid_argument(\"empty\"\
    );\n  }\n  int n = h * w;\n  std::vector<int> row(n, -1), col(n, -1);\n  std::vector<char>\
    \ hr, hc;\n  for (int i = 0; i < h; ++i) {\n    for (int j = 0; j < w; ++j) {\n\
    \      char s = g[i][j];\n      if (s == '#') {\n        continue;\n      }\n\
    \      if (s != 'L' && s != '.') {\n        throw std::invalid_argument(\"cell\"\
    );\n      }\n      int v = i * w + j;\n      if (!j || row[v - 1] < 0) {\n   \
    \     row[v] = static_cast<int>(hr.size());\n        hr.push_back(0);\n      }\
    \ else {\n        row[v] = row[v - 1];\n      }\n      if (!i || col[v - w] <\
    \ 0) {\n        col[v] = static_cast<int>(hc.size());\n        hc.push_back(0);\n\
    \      } else {\n        col[v] = col[v - w];\n      }\n      if (s == 'L') {\n\
    \        hr[row[v]] = 1;\n        hc[col[v]] = 1;\n      }\n    }\n  }\n  LampSight\
    \ out{Bits(h, std::string(w, '0')), 0, std::nullopt};\n  std::vector<int> unlit_r(hr.size()),\
    \ unlit_c(hc.size());\n  for (int v = 0; v < n; ++v) {\n    if (row[v] >= 0) {\n\
    \      if (hr[row[v]] || hc[col[v]]) {\n        out.lit[v / w][v % w] = '1';\n\
    \      } else {\n        ++unlit_r[row[v]];\n        ++unlit_c[col[v]];\n    \
    \  }\n    }\n  }\n  for (int v = 0; v < n; ++v) {\n    if (g[v / w][v % w] ==\
    \ '.') {\n      int extra = unlit_r[row[v]] + unlit_c[col[v]] - (out.lit[v / w][v\
    \ % w] == '0');\n      if (!out.position || extra > out.gain) {\n        out.gain\
    \ = extra;\n        out.position = Cell{v / w, v % w};\n      }\n    }\n  }\n\
    \  return out;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/BlockedRoomLampSight.hpp
  requiredBy:
  - tests/sequence_grid2_07_samples.cpp
  - tests/sequence_grid2_07.cpp
  timestamp: '2026-12-27 02:30:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/BlockedRoomLampSight.hpp
layout: document
title: "\u969C\u5BB3\u7269\u3067\u906E\u3089\u308C\u308B\u56DB\u65B9\u5411\u706F\u306E\
  \u7167\u660E\u57DF\u3068\u8FFD\u52A0\u706F\u306E\u6700\u9069\u4F4D\u7F6E"
---

壁と床、設置済みの灯りを与える。各灯りは壁まで四方向を照らす。現在の照明域を求め、さらに空いている床に1灯を追加して新しく照らせる最大セル数とその位置を求める。

## API

`blocked_room_lamp_sight(g)`。#は壁、.は空き床、Lは既設灯。壁は照明盤では0。未使用の設置場所がなければ position は空。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/BlockedRoomLampSight.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=blocked_room_lamp_sight({"..L",".#.","..."});
    assert(p.gain==3&&p.position);
}
~~~
{% endraw %}

## 正当性

各行・列で壁に挟まれた連続区間を同定する。そこに既設灯があれば区間全体が明るい。空き床に置く新灯の増分は、属する横と縦の区間の未点灯数の和から、二重に数えた自身を引いたもの。

## 計算量・制約

時間・領域 $O(HW)$。
