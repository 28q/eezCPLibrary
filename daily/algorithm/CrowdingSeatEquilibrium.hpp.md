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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CrowdingSeatEquilibrium.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CrowdingSeatEquilibrium.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/CrowdingSeatEquilibrium.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/CrowdingSeatEquilibrium.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CrowdingSeatEquilibrium.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nstruct SeatEquilibrium {\n  std::vector<std::string> board;\n  int occupied,\
    \ rounds;\n  bool stable;\n};\ninline SeatEquilibrium crowding_seat_equilibrium(std::vector<std::string>\
    \ a, int limit) {\n  auto [h, w] = detail::shape(a);\n  if (limit < 0) {\n   \
    \ throw std::invalid_argument(\"seat limit\");\n  }\n  int occupied = 0;\n  for\
    \ (auto &r : a) {\n    for (char c : r) {\n      if (c != '.' && c != '#' && c\
    \ != 'L') {\n        throw std::invalid_argument(\"seat\");\n      }\n      occupied\
    \ += c == '#';\n    }\n  }\n  auto b = a;\n  int steps = 0;\n  for (;;) {\n  \
    \  int changes = 0, next_count = 0;\n    for (int r = 0; r < h; ++r) {\n     \
    \ for (int c = 0; c < w; ++c) {\n        char v = a[r][c];\n        if (v != '.')\
    \ {\n          int near = 0;\n          for (int y = std::max(0, r - 1); y <=\
    \ std::min(h - 1, r + 1); ++y) {\n            for (int x = std::max(0, c - 1);\
    \ x <= std::min(w - 1, c + 1); ++x) {\n              near += (y != r || x != c)\
    \ && a[y][x] == '#';\n            }\n          }\n          if (v == 'L' && !near)\
    \ {\n            v = '#';\n          } else if (v == '#' && near >= 4) {\n   \
    \         v = 'L';\n          }\n        }\n        b[r][c] = v;\n        changes\
    \ += v != a[r][c];\n        next_count += v == '#';\n      }\n    }\n    if (!changes\
    \ || steps == limit) {\n      return {std::move(a), occupied, steps, !changes};\n\
    \    }\n    a.swap(b);\n    occupied = next_count;\n    ++steps;\n  }\n}\n} //\
    \ namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/CrowdingSeatEquilibrium.hpp
  requiredBy:
  - tests/sequence_grid2_35_samples.cpp
  - tests/sequence_grid2_35.cpp
  timestamp: '2026-12-27 18:25:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CrowdingSeatEquilibrium.hpp
layout: document
title: "\u5468\u56F2\u306E\u6DF7\u307F\u5177\u5408\u3067\u4E00\u6589\u306B\u7740\u5E2D\
  \u30FB\u96E2\u5E2D\u3059\u308B\u5EA7\u5E2D\u76E4\u3092\u5B89\u5B9A\u307E\u3067\u66F4\
  \u65B0\u3059\u308B"
---

床・空席・使用中席からなる盤で、周囲8セルに誰もいない空席は埋まり、4席以上埋まった隣接席を持つ使用中席は空く。すべてを同時に更新し、指定回数以内の安定盤を調べる。

## API

`crowding_seat_equilibrium(board,limit)`。床 .、空席 L、使用中 # 。roundsは実際に盤が変化した回数。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/CrowdingSeatEquilibrium.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto v=crowding_seat_equilibrium({"LL","LL"},5); assert(v.stable && v.occupied==4 && v.rounds==1);
}
~~~
{% endraw %}

## 正当性

各ラウンドの空席・使用席判定は直前の盤からだけ行い、別盤に書く。全席で前後が一致した場合に限って固定点と判定する。期限で打ち切る場合にも最後の盤でさらに変化可能かを一度調べる。

## 計算量・制約

初期化 $O(HW)$、1ラウンド $O(HW)$、空間 $O(HW)$。
