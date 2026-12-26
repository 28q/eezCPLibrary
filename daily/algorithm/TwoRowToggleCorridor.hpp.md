---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_17.cpp
    title: tests/sequence_grid2_17.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_17_samples.cpp
    title: tests/sequence_grid2_17_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TwoRowToggleCorridor.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoRowToggleCorridor.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/TwoRowToggleCorridor.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoRowToggleCorridor.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoRowToggleCorridor.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nclass TwoRowToggleCorridor {\n  int w;\n  Bits taken;\n  std::int64_t bad\
    \ = 0;\n\npublic:\n  explicit TwoRowToggleCorridor(int width) : w(width) {\n \
    \   if (w <= 0) {\n      throw std::invalid_argument(\"width\");\n    }\n    taken.assign(2,\
    \ std::string(w, '0'));\n  }\n  bool connected() const { return !bad && taken[0][0]\
    \ == '0' && taken[1][w - 1] == '0'; }\n  bool toggle(Cell a) {\n    auto [r, c]\
    \ = a;\n    if (r < 0 || r > 1 || c < 0 || c >= w) {\n      throw std::out_of_range(\"\
    cell\");\n    }\n    bool add = taken[r][c] == '0';\n    for (int j = std::max(0,\
    \ c - 1); j <= std::min(w - 1, c + 1); ++j) {\n      if (taken[1 - r][j] == '1')\
    \ {\n        bad += add ? 1 : -1;\n      }\n    }\n    taken[r][c] = add ? '1'\
    \ : '0';\n    return connected();\n  }\n};\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/TwoRowToggleCorridor.hpp
  requiredBy:
  - tests/sequence_grid2_17.cpp
  - tests/sequence_grid2_17_samples.cpp
  timestamp: '2026-12-27 03:28:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TwoRowToggleCorridor.hpp
layout: document
title: "\u4E8C\u6BB5\u306E\u8FF7\u8DEF\u306E\u958B\u9589\u5F8C\u306B\u5BFE\u89D2\u306E\
  \u7AEF\u70B9\u304C\u3064\u306A\u304C\u308B\u304B"
---

幅 W の二段通路の各マスを順に閉鎖・開放する。各変更後、左上から右下まで四近傍で通り抜けられるかを判定する。

## API

`TwoRowToggleCorridor(width)` は全開で開始する。`toggle(Cell)` と `connected()` は現在の可否を返す。端点も閉鎖可。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/TwoRowToggleCorridor.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    TwoRowToggleCorridor m(3); assert(m.toggle({0,1}) && !m.toggle({1,2}));
}
~~~
{% endraw %}

## 正当性

上下の閉鎖マスが同じ列または隣列なら障壁になる。逆にそのような対がなければ、上段で前進し、障害物の直前に下段へ降りて通過できる（下段も同様）。端点が開き、障壁がないことが必要十分。

## 計算量・制約

構築・空間 $O(W)$、更新と判定 $O(1)$。
