---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_44.cpp
    title: tests/sequence_grid2_44.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_44_samples.cpp
    title: tests/sequence_grid2_44_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RotatedBoardWrap.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RotatedBoardWrap.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/RotatedBoardWrap.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/RotatedBoardWrap.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RotatedBoardWrap.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <cmath>\n\n\
    namespace eez::daily::board {\nstruct WrappedBoard {\n  long double x, y, width,\
    \ height, clockwise_degrees;\n};\nusing BoardWrapPoint = std::pair<long double,\
    \ long double>;\nstruct BoardWrapping {\n  long double area, frame, utilization;\n\
    \  std::vector<BoardWrapPoint> hull;\n};\ninline BoardWrapping rotated_board_wrap(const\
    \ std::vector<WrappedBoard> &a) {\n  using P = BoardWrapPoint;\n  std::vector<P>\
    \ p;\n  long double area = 0;\n  for (auto b : a) {\n    if (!(b.width > 0 &&\
    \ b.height > 0) || !std::isfinite(b.x) || !std::isfinite(b.y) ||\n        !std::isfinite(b.clockwise_degrees)\
    \ || !std::isfinite(b.width) ||\n        !std::isfinite(b.height)) {\n      throw\
    \ std::invalid_argument(\"board\");\n    }\n    long double t = -b.clockwise_degrees\
    \ * std::acos(-1.L) / 180, c = std::cos(t), s = std::sin(t);\n    area += b.width\
    \ * b.height;\n    for (int i : {-1, 1}) {\n      for (int j : {-1, 1}) {\n  \
    \      long double u = i * b.width / 2, v = j * b.height / 2;\n        p.emplace_back(b.x\
    \ + c * u - s * v, b.y + s * u + c * v);\n      }\n    }\n  }\n  if (p.empty())\
    \ {\n    return {0, 0, 0, {}};\n  }\n  std::sort(p.begin(), p.end());\n  p.erase(std::unique(p.begin(),\
    \ p.end()), p.end());\n  auto cross = [](P a, P b, P c) {\n    return (b.first\
    \ - a.first) * (c.second - a.second) -\n           (b.second - a.second) * (c.first\
    \ - a.first);\n  };\n  std::vector<P> q;\n  for (int side = 0; side < 2; ++side)\
    \ {\n    auto base = q.size();\n    for (P x : p) {\n      while (q.size() >=\
    \ base + 2 && cross(q[q.size() - 2], q.back(), x) <= 0) {\n        q.pop_back();\n\
    \      }\n      q.push_back(x);\n    }\n    q.pop_back();\n    std::reverse(p.begin(),\
    \ p.end());\n  }\n  long double frame = 0;\n  for (std::size_t i = 1; i + 1 <\
    \ q.size(); ++i) {\n    frame += cross(q[0], q[i], q[i + 1]) / 2;\n  }\n  if (!(frame\
    \ > 0)) {\n    throw std::domain_error(\"degenerate numerical hull\");\n  }\n\
    \  return {area, frame, area / frame, std::move(q)};\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/RotatedBoardWrap.hpp
  requiredBy:
  - tests/sequence_grid2_44.cpp
  - tests/sequence_grid2_44_samples.cpp
  timestamp: '2026-12-28 18:03:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RotatedBoardWrap.hpp
layout: document
title: "\u56DE\u8EE2\u3057\u305F\u975E\u91CD\u8907\u9577\u65B9\u5F62\u7FA4\u3092\u5305\
  \u3080\u51F8\u5916\u67A0\u306E\u9762\u7A4D\u3068\u5145\u586B\u7387\u3092\u6C42\u3081\
  \u308B"
---

中心・幅・高さ・時計回り角度で与えた非重複の板を、角を結ぶ最小凸包で覆う。総板面積、包囲面積と面積充填率を返す。

## API

`rotated_board_wrap(boards)`。入力で正の幅・高さと非重複を仮定。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/RotatedBoardWrap.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto z=rotated_board_wrap({{0,0,3,2,30}});assert(std::abs(z.utilization-1)<1e-10L);
}
~~~
{% endraw %}

## 正当性

板群の凸包はすべての角の凸包に等しい。時計回り回転で四隅を復元し単調鎖で凸包を得る。多角形面積と各板の面積和を比較する。

## 計算量・制約

板数 $N$ に対して時間 $O(N\log N)$、空間 $O(N)$。浮動小数。
