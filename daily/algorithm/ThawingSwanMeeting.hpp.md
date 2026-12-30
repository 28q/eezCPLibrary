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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ThawingSwanMeeting.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThawingSwanMeeting.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/ThawingSwanMeeting.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/ThawingSwanMeeting.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThawingSwanMeeting.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline int thawing_swan_meeting(Bits g, Cell a, Cell b) {\n  auto [h, w]\
    \ = detail::bits(g);\n  auto ok = [&](Cell p) {\n    return p.r >= 0 && p.r <\
    \ h && p.c >= 0 && p.c < w && g[p.r][p.c] == '0';\n  };\n  if (!ok(a) || !ok(b))\
    \ {\n    throw std::invalid_argument(\"swan position\");\n  }\n  auto near = [&](int\
    \ v, auto fn) {\n    for (int d = 0; d < 4; ++d) {\n      int i = v / w + detail::dr[d],\
    \ j = v % w + detail::dc[d];\n      if (i >= 0 && i < h && j >= 0 && j < w) {\n\
    \        fn(i * w + j);\n      }\n    }\n  };\n  std::queue<int> water, reach;\n\
    \  for (int v = 0; v < h * w; ++v) {\n    if (g[v / w][v % w] == '0') {\n    \
    \  water.push(v);\n    }\n  }\n  std::vector<char> seen(h * w);\n  reach.push(a.r\
    \ * w + a.c);\n  seen[reach.front()] = 1;\n  int target = b.r * w + b.c;\n  for\
    \ (int day = 0;; ++day) {\n    std::queue<int> later;\n    while (!reach.empty())\
    \ {\n      int v = reach.front();\n      reach.pop();\n      if (v == target)\
    \ {\n        return day;\n      }\n      near(v, [&](int u) {\n        if (!seen[u])\
    \ {\n          seen[u] = 1;\n          (g[u / w][u % w] == '0' ? reach : later).push(u);\n\
    \        }\n      });\n    }\n    auto current = water.size();\n    while (current--)\
    \ {\n      int v = water.front();\n      water.pop();\n      near(v, [&](int u)\
    \ {\n        if (g[u / w][u % w] == '1') {\n          g[u / w][u % w] = '0';\n\
    \          water.push(u);\n        }\n      });\n    }\n    reach = std::move(later);\n\
    \  }\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ThawingSwanMeeting.hpp
  requiredBy:
  - tests/sequence_grid2_07_samples.cpp
  - tests/sequence_grid2_07.cpp
  timestamp: '2026-12-27 02:30:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ThawingSwanMeeting.hpp
layout: document
title: "\u56DB\u8FD1\u508D\u306E\u7A7A\u9818\u57DF\u306E\u53CD\u5FA9\u62E1\u5F35\u3067\
  \u6307\u5B9A\u4E8C\u30BB\u30EB\u304C\u9023\u7D50\u3059\u308B\u6700\u65E9\u6642\u523B"
---

水または氷のセルからなる長方形がある。水に四近傍で接する氷は1日で一斉に水になる。2羽の白鳥が水だけを歩いて出会える最初の日を求める。

## API

`thawing_swan_meeting(g,a,b)`。水は0、氷は1。両端は水とする。毎日任意距離を泳げる。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ThawingSwanMeeting.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(thawing_swan_meeting({"01110"},{0,0},{0,4})==2);
}
~~~
{% endraw %}

## 正当性

現在時刻の水と、ちょうど次に融ける氷を2本のキューで区別する。1羽目からの探索も水には直ちに、氷の境界には翌日進める形で2段階にする。その日到達できる水をすべて調べてから次の融解層へ進むので、2羽目に初めて届いた日が最少。

## 計算量・制約

時間・領域 $O(HW)$。
