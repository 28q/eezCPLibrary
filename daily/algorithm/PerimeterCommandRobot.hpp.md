---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_34.cpp
    title: tests/sequence_grid2_34.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_34_samples.cpp
    title: tests/sequence_grid2_34_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PerimeterCommandRobot.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PerimeterCommandRobot.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/PerimeterCommandRobot.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/PerimeterCommandRobot.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PerimeterCommandRobot.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nstruct PerimeterPose {\n  int x, y;\n  std::string direction;\n};\nclass\
    \ PerimeterCommandRobot {\n  std::int64_t w, h, per, pos = 0;\n  bool moved =\
    \ false;\n\npublic:\n  PerimeterCommandRobot(int width, int height)\n      : w(std::int64_t(width)\
    \ - 1), h(std::int64_t(height) - 1), per(2 * (w + h)) {\n    if (w < 1 || h <\
    \ 1) {\n      throw std::invalid_argument(\"robot board\");\n    }\n  }\n  void\
    \ step(std::uint64_t k) {\n    if (k) {\n      moved = true;\n    }\n    pos =\
    \ (pos + std::int64_t(k % per)) % per;\n  }\n  PerimeterPose pose() const {\n\
    \    if (!pos) {\n      return {0, 0, moved ? \"South\" : \"East\"};\n    }\n\
    \    if (pos <= w) {\n      return {int(pos), 0, \"East\"};\n    }\n    if (pos\
    \ <= w + h) {\n      return {int(w), int(pos - w), \"North\"};\n    }\n    if\
    \ (pos <= 2 * w + h) {\n      return {int(2 * w + h - pos), int(h), \"West\"};\n\
    \    }\n    return {0, int(per - pos), \"South\"};\n  }\n};\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/PerimeterCommandRobot.hpp
  requiredBy:
  - tests/sequence_grid2_34.cpp
  - tests/sequence_grid2_34_samples.cpp
  timestamp: '2026-12-27 18:25:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PerimeterCommandRobot.hpp
layout: document
title: "\u9577\u65B9\u5F62\u306E\u7E01\u3092\u53CD\u6642\u8A08\u56DE\u308A\u306B\u9032\
  \u3080\u30ED\u30DC\u30C3\u30C8\u306E\u4F4D\u7F6E\u3068\u5230\u7740\u65B9\u5411\u3092\
  \u5F97\u308B"
---

左下から東を向いて進み、次の一歩で外に出るときだけ左へ90度曲がる。複数の大量歩行命令の後の位置と向きを求める。

## API

`PerimeterCommandRobot(w,h)`、`step(uint64_t)`、`pose()`。幅・高さ2以上、yは上向き。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/PerimeterCommandRobot.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    PerimeterCommandRobot b(3,2); b.step(6); auto p=b.pose(); assert(p.x==0 && p.y==0 && p.direction=="South");
}
~~~
{% endraw %}

## 正当性

外周の格子点位置を周長で割った剰余に対応させる。角では次に出る方向でなく最後に入った辺の向きを返す。開始前だけは東向きという例外があるため、一度でも動いたかを保持する。

## 計算量・制約

各命令・照会とも時間 $O(1)$、空間 $O(1)$。
