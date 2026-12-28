---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_46.cpp
    title: tests/sequence_grid2_46.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_46_samples.cpp
    title: tests/sequence_grid2_46_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ConsecutiveRoomRun.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ConsecutiveRoomRun.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/ConsecutiveRoomRun.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/ConsecutiveRoomRun.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ConsecutiveRoomRun.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nstruct ConsecutiveRoomVisit {\n  int start;\n  std::vector<Cell> path;\n\
    };\ninline ConsecutiveRoomVisit consecutive_room_run(const Matrix &a) {\n  auto\
    \ [h, w] = detail::shape(a);\n  int n = h * w;\n  if (!n) {\n    throw std::invalid_argument(\"\
    nonempty\");\n  }\n  std::vector<Cell> pos(n + 1, Cell{-1, -1});\n  for (int r\
    \ = 0; r < h; ++r) {\n    for (int c = 0; c < w; ++c) {\n      int x = a[r][c];\n\
    \      if (x < 1 || x > n || pos[x].r != -1) {\n        throw std::invalid_argument(\"\
    permutation\");\n      }\n      pos[x] = {r, c};\n    }\n  }\n  int b = 1, len\
    \ = 1, start = 1;\n  for (int i = 1; i <= n; ++i) {\n    if (i < n && std::abs(pos[i].r\
    \ - pos[i + 1].r) + std::abs(pos[i].c - pos[i + 1].c) == 1) {\n      continue;\n\
    \    }\n    if (i - start + 1 > len) {\n      b = start;\n      len = i - start\
    \ + 1;\n    }\n    start = i + 1;\n  }\n  return {b, {pos.begin() + b, pos.begin()\
    \ + b + len}};\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ConsecutiveRoomRun.hpp
  requiredBy:
  - tests/sequence_grid2_46.cpp
  - tests/sequence_grid2_46_samples.cpp
  timestamp: '2026-12-28 18:03:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ConsecutiveRoomRun.hpp
layout: document
title: "\u9023\u756A\u306E\u90E8\u5C4B\u3060\u3051\u306B\u9032\u3081\u308B\u8FF7\u8DEF\
  \u306E\u6700\u9577\u8A2A\u554F\u5217\u3092\u6C42\u3081\u308B"
---

1..HWの異なる番号の部屋から、隣のちょうど1大きい番号にだけ進める。四近傍の最長訪問列を求め、同長なら最も小さい開始番号を選ぶ。

## API

`consecutive_room_run(board)`。全番号が1..HWの置換であることを検算。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ConsecutiveRoomRun.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    Matrix a(1,std::vector<int>{3,2,1});auto z=consecutive_room_run(a);assert(z.start==1&&z.path.size()==3);
}
~~~
{% endraw %}

## 正当性

各番号の位置を逆引きし、番号kとk+1が隣接する極大区間を列挙する。各移動の次番号は強制なので最長の区間が答え。

## 計算量・制約

時間・空間 $O(HW)$。
