---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_15.cpp
    title: tests/sequence_grid2_15.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_15_samples.cpp
    title: tests/sequence_grid2_15_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TimedBulbGarden.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TimedBulbGarden.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/TimedBulbGarden.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/TimedBulbGarden.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TimedBulbGarden.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline Bits timed_bulb_garden(const Bits &initial, std::uint64_t t) {\n \
    \ auto [h, w] = detail::bits(initial);\n  if (t < 1) {\n    throw std::invalid_argument(\"\
    positive time\");\n  }\n  if (t == 1) {\n    return initial;\n  }\n  if (!(t &\
    \ 1)) {\n    return Bits(h, std::string(w, '1'));\n  }\n  auto next = [&](const\
    \ Bits &a) {\n    Bits b(h, std::string(w, '1'));\n    for (int r = 0; r < h;\
    \ ++r) {\n      for (int c = 0; c < w; ++c) {\n        if (a[r][c] == '1') {\n\
    \          b[r][c] = '0';\n          for (int j = 0; j < 4; ++j) {\n         \
    \   int y = r + detail::dr[j], x = c + detail::dc[j];\n            if (y >= 0\
    \ && y < h && x >= 0 && x < w) {\n              b[y][x] = '0';\n            }\n\
    \          }\n        }\n      }\n    }\n    return b;\n  };\n  auto a = next(initial);\n\
    \  return t % 4 == 3 ? a : next(a);\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/TimedBulbGarden.hpp
  requiredBy:
  - tests/sequence_grid2_15.cpp
  - tests/sequence_grid2_15_samples.cpp
  timestamp: '2026-12-27 03:28:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TimedBulbGarden.hpp
layout: document
title: "\u5468\u671F\u7684\u5168\u88DC\u5B8C\u3068\u904E\u53BB\u8FFD\u52A0\u30BB\u30EB\
  \u306E\u5341\u5B57\u8FD1\u508D\u524A\u9664\u306B\u3088\u308B\u4E8C\u5024\u76E4\u306E\
  \u9577\u6642\u9593\u66F4\u65B0"
---

時刻1の点灯盤を与える。偶数時刻は空セルに電球を置いてすべて点灯する。各奇数時刻（3以降）に3刻前に置いた電球が、自分自身と4近傍を同時に消灯する。指定時刻の点灯盤を求める。

## API

`timed_bulb_garden(initial,t)`。t≥1、1=点灯、0=空。時刻1の電球は時刻0に置いたものとして時刻3に消える。新しい近傍電球は連鎖消灯の中心にはならない。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/TimedBulbGarden.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert((timed_bulb_garden({"1000"},3)==Bits{"0011"}));
}
~~~
{% endraw %}

## 正当性

奇数時刻同士の写像を F(A)=全セルから A の閉近傍を引いた集合と書ける。閉近傍は対称なので A は F²(A) に含まれ、F は反単調。これより F³(A)=F(A)。時刻3以降の奇数時刻は F(A) と F²(A) の交互になる。

## 計算量・制約

時間・領域 $O(HW)$。
