---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_47.cpp
    title: tests/sequence_grid2_47.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_47_samples.cpp
    title: tests/sequence_grid2_47_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OccupiedRectangleMeetingHome.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OccupiedRectangleMeetingHome.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/OccupiedRectangleMeetingHome.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/OccupiedRectangleMeetingHome.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OccupiedRectangleMeetingHome.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nstruct MeetingHomeBlock {\n  int x1, y1, x2, y2;\n};\nstruct MeetingHomeChoice\
    \ {\n  int x, y;\n  std::int64_t distance;\n};\ninline MeetingHomeChoice occupied_rectangle_meeting_home(const\
    \ std::vector<MeetingHomeBlock> &a) {\n  std::vector<std::pair<int, int>> p;\n\
    \  std::vector<int> x, y;\n  for (auto b : a) {\n    for (int c : {b.x1, b.y1,\
    \ b.x2, b.y2}) {\n      if (std::abs(std::int64_t(c)) > 1000000000) {\n      \
    \  throw std::invalid_argument(\"coordinate\");\n      }\n    }\n    if (b.x1\
    \ > b.x2 || b.y1 > b.y2) {\n      throw std::invalid_argument(\"rectangle\");\n\
    \    }\n    auto z = (std::int64_t(b.x2) - b.x1 + 1) * (std::int64_t(b.y2) - b.y1\
    \ + 1);\n    if (z > 1000000 - std::int64_t(p.size())) {\n      throw std::length_error(\"\
    one million homes\");\n    }\n    for (int i = b.x1; i <= b.x2; ++i) {\n     \
    \ for (int j = b.y1; j <= b.y2; ++j) {\n        p.emplace_back(i, j);\n      \
    \  x.push_back(i);\n        y.push_back(j);\n      }\n    }\n  }\n  if (p.empty())\
    \ {\n    throw std::invalid_argument(\"homes\");\n  }\n  std::sort(p.begin(),\
    \ p.end());\n  if (std::adjacent_find(p.begin(), p.end()) != p.end()) {\n    throw\
    \ std::invalid_argument(\"overlap\");\n  }\n  auto prefix = [](auto &v) {\n  \
    \  std::sort(v.begin(), v.end());\n    std::vector<std::int64_t> s(v.size() +\
    \ 1);\n    for (std::size_t i = 0; i < v.size(); ++i) {\n      s[i + 1] = s[i]\
    \ + v[i];\n    }\n    return s;\n  };\n  auto px = prefix(x), py = prefix(y);\n\
    \  auto cost = [](auto const &v, auto const &s, int z) {\n    std::int64_t k =\
    \ std::lower_bound(v.begin(), v.end(), z) - v.begin();\n    return k * z - s[k]\
    \ + s.back() - s[k] - (std::int64_t(v.size()) - k) * z;\n  };\n  MeetingHomeChoice\
    \ out{0, 0, std::numeric_limits<std::int64_t>::max()};\n  for (auto [u, v] : p)\
    \ {\n    auto d = cost(x, px, u) + cost(y, py, v);\n    if (d < out.distance)\
    \ {\n      out = {u, v, d};\n    }\n  }\n  return out;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/OccupiedRectangleMeetingHome.hpp
  requiredBy:
  - tests/sequence_grid2_47_samples.cpp
  - tests/sequence_grid2_47.cpp
  timestamp: '2026-12-28 18:03:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/OccupiedRectangleMeetingHome.hpp
layout: document
title: "\u4F4F\u5B85\u9577\u65B9\u5F62\u306E\u5B9F\u5728\u3059\u308B\u5BB6\u304B\u3089\
  \u7DCF\u79FB\u52D5\u8DDD\u96E2\u6700\u5C0F\u306E\u96C6\u5408\u5834\u6240\u3092\u9078\
  \u3076"
---

重ならない閉整数長方形内の各格子点に一世帯ずつ住む。参加者宅のうち全世帯からのマンハッタン距離の和が最小で、同点時は座標辞書順が最小の家を求める。

## API

`occupied_rectangle_meeting_home(blocks)`。座標±10億、合計100万世帯以下。座標軸はx,y。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/OccupiedRectangleMeetingHome.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto z=occupied_rectangle_meeting_home({{0,0,2,2}});assert(z.x==1&&z.y==1&&z.distance==12);
}
~~~
{% endraw %}

## 正当性

全宅のx,yを別々にソートして前計算し、ある座標で左右の距離和を二分探索する。会場を中央値そのものに固定せず、実在する各候補だけを比べる。

## 計算量・制約

総世帯数を $P$ として時間 $O(P\log P)$、空間 $O(P)$。
