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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TwoPhaseTorusTraffic.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoPhaseTorusTraffic.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/TwoPhaseTorusTraffic.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoPhaseTorusTraffic.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoPhaseTorusTraffic.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nstruct TorusTrafficResult {\n  std::vector<std::string> board;\n  std::optional<int>\
    \ stationary_tick;\n};\ninline TorusTrafficResult two_phase_torus_traffic(std::vector<std::string>\
    \ a, int limit) {\n  auto [h, w] = detail::shape(a);\n  if (limit < 0) {\n   \
    \ throw std::invalid_argument(\"tick limit\");\n  }\n  for (auto &r : a) {\n \
    \   for (auto c : r) {\n      if (c != '.' && c != '>' && c != 'v') {\n      \
    \  throw std::invalid_argument(\"traffic\");\n      }\n    }\n  }\n  for (int\
    \ step = 0; step < limit; ++step) {\n    bool moved = false;\n    for (int d =\
    \ 0; d < 2; ++d) {\n      auto b = a;\n      for (int r = 0; r < h; ++r) {\n \
    \       for (int c = 0; c < w; ++c) {\n          char ch = d ? 'v' : '>';\n  \
    \        if (a[r][c] != ch) {\n            continue;\n          }\n          int\
    \ nr = d ? (r + 1) % h : r, nc = d ? c : (c + 1) % w;\n          if (a[nr][nc]\
    \ == '.') {\n            b[nr][nc] = ch;\n            b[r][c] = '.';\n       \
    \     moved = true;\n          }\n        }\n      }\n      a.swap(b);\n    }\n\
    \    if (!moved) {\n      return {std::move(a), step + 1};\n    }\n  }\n  return\
    \ {std::move(a), {}};\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/TwoPhaseTorusTraffic.hpp
  requiredBy:
  - tests/sequence_grid2_35_samples.cpp
  - tests/sequence_grid2_35.cpp
  timestamp: '2026-12-27 18:25:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TwoPhaseTorusTraffic.hpp
layout: document
title: "\u6771\u884C\u7FA4\u30FB\u5357\u884C\u7FA4\u304C\u9806\u306B\u4E00\u6589\u79FB\
  \u52D5\u3059\u308B\u30C8\u30FC\u30E9\u30B9\u76E4\u306E\u505C\u6B62\u6642\u523B\u3092\
  \u8ABF\u3079\u308B"
---

環状の長方形で、各tickに東行群が移動開始時に空いていた隣セルへ一斉に一歩進み、その後南行群が同じ規則で進む。期限内に全員が動かない初回tickを求める。

## API

`two_phase_torus_traffic(board,limit)`。空所 .、東 >、南 v。limit=0では未試行。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/TwoPhaseTorusTraffic.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto v=two_phase_torus_traffic({">v","vv"},5); assert(v.stationary_tick==1);
}
~~~
{% endraw %}

## 正当性

各群の移動はその群の開始前状態を読む。全員同方向のため異なる移動元から同じ行先は生じず、別盤への更新は一斉移動と同じ。東群を反映した状態から南群を処理する。

## 計算量・制約

初期化 $O(HW)$、1ラウンド $O(HW)$、空間 $O(HW)$。
