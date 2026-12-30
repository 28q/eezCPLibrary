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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ExpandingRobotFootprint.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExpandingRobotFootprint.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/ExpandingRobotFootprint.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/ExpandingRobotFootprint.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExpandingRobotFootprint.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline Bits expanding_robot_footprint(const Bits &a, int period) {\n  auto\
    \ [h, w] = detail::shape(a);\n  if (!h || !w || period < 1) {\n    throw std::invalid_argument(\"\
    board or period\");\n  }\n  int n = h * w;\n  std::vector<int> wall(n, -1), time(n,\
    \ -1), power(n, -1);\n  std::queue<int> rocks, centers;\n  for (int r = 0; r <\
    \ h; ++r) {\n    for (int c = 0; c < w; ++c) {\n      int i = r * w + c;\n   \
    \   char x = a[r][c];\n      if (x == '#') {\n        wall[i] = 0;\n        rocks.push(i);\n\
    \      } else {\n        if ((x != 'S' && x != '.') || !r || r == h - 1 || !c\
    \ || c == w - 1) {\n          throw std::invalid_argument(\"board boundary or\
    \ character\");\n        }\n        if (x == 'S') {\n          time[i] = 0;\n\
    \          centers.push(i);\n        }\n      }\n    }\n  }\n  auto neighbors\
    \ = [&](int i, auto f) {\n    for (int k = 0; k < 4; ++k) {\n      int r = i /\
    \ w + detail::dr[k], c = i % w + detail::dc[k];\n      if (0 <= r && r < h &&\
    \ 0 <= c && c < w) {\n        f(r * w + c);\n      }\n    }\n  };\n  while (!rocks.empty())\
    \ {\n    int i = rocks.front();\n    rocks.pop();\n    neighbors(i, [&](int j)\
    \ {\n      if (wall[j] < 0) {\n        wall[j] = wall[i] + 1;\n        rocks.push(j);\n\
    \      }\n    });\n  }\n  std::priority_queue<std::pair<int, int>> fill;\n  while\
    \ (!centers.empty()) {\n    int i = centers.front();\n    centers.pop();\n   \
    \ power[i] = wall[i] - 1;\n    fill.emplace(power[i], i);\n    if (time[i] / period\
    \ >= wall[i]) {\n      continue;\n    }\n    neighbors(i, [&](int j) {\n     \
    \ if (time[j] < 0 && time[i] / period < wall[j]) {\n        time[j] = time[i]\
    \ + 1;\n        centers.push(j);\n      }\n    });\n  }\n  while (!fill.empty())\
    \ {\n    auto [p, i] = fill.top();\n    fill.pop();\n    if (power[i] != p ||\
    \ p == 0) {\n      continue;\n    }\n    neighbors(i, [&](int j) {\n      if (power[j]\
    \ < p - 1) {\n        power[j] = p - 1;\n        fill.emplace(p - 1, j);\n   \
    \   }\n    });\n  }\n  Bits out(h, std::string(w, '0'));\n  for (int i = 0; i\
    \ < n; ++i) {\n    if (power[i] >= 0) {\n      out[i / w][i % w] = '1';\n    }\n\
    \  }\n  return out;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ExpandingRobotFootprint.hpp
  requiredBy:
  - tests/sequence_grid2_17.cpp
  - tests/sequence_grid2_17_samples.cpp
  timestamp: '2026-12-27 03:28:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ExpandingRobotFootprint.hpp
layout: document
title: "\u5468\u671F\u7684\u306A\u5341\u5B57\u8FD1\u508D\u5897\u6B96\u3068\u5171\u901A\
  \u65B9\u5411\u79FB\u52D5\u3067\u5360\u6709\u53EF\u80FD\u306A\u5168\u30BB\u30EB"
---

岩壁に囲まれた盤で一つの開始点を選び、全機を同じ方向に動かす。移動を一定回数繰り返すたびに各機の四方にも新たな機体が現れる。岩と衝突せずに機体が占めうる全マスを求める。

## API

`expanding_robot_footprint(board, period)`。# は岩、. は床、S は開始候補。周囲は岩で囲む。移動後かつ成長前に止めてもよい。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ExpandingRobotFootprint.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(expanding_robot_footprint({"###","#S#","###"},1)[1]=="010");
}
~~~
{% endraw %}

## 正当性

群は中心を持つマンハッタン球である。岩までの距離を d とすると半径は d 未満。中心への早い到着ほど有利なので BFS を1回行う。到着だけ可能で直後の成長に失敗する中心からは次へ進まない。訪問した中心 v の距離 d(v) 未満の各点 p は、中心を p へ最短移動し、p を含んだ時点で停止すればよい。それまでの占有球は v を中心とする安全な球内に収まり、途中の成長でも距離は1ずつしか増えない。最後にそれらの球の和を半径順に広げる。

## 計算量・制約

時間 $O(HW\log(HW))$、空間 $O(HW)$。
