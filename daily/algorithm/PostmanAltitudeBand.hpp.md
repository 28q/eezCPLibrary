---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_11.cpp
    title: tests/sequence_grid2_11.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_11_samples.cpp
    title: tests/sequence_grid2_11_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PostmanAltitudeBand.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PostmanAltitudeBand.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/PostmanAltitudeBand.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/PostmanAltitudeBand.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PostmanAltitudeBand.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nstruct AltitudeBand {\n  std::int64_t width;\n  int low, high;\n};\ninline\
    \ AltitudeBand postman_altitude_band(const Matrix &a, Cell s,\n              \
    \                            const std::vector<Cell> &houses) {\n  auto [h, w]\
    \ = detail::shape(a);\n  auto ok = [&](Cell p) { return p.r >= 0 && p.r < h &&\
    \ p.c >= 0 && p.c < w; };\n  if (!ok(s)) {\n    throw std::invalid_argument(\"\
    start\");\n  }\n  std::vector<bool> marked(h * w);\n  int remain = 0;\n  int lo\
    \ = a[s.r][s.c], hi = lo;\n  for (auto p : houses) {\n    if (!ok(p)) {\n    \
    \  throw std::invalid_argument(\"house\");\n    }\n    int id = p.r * w + p.c;\n\
    \    if (!marked[id]) {\n      marked[id] = true;\n      ++remain;\n    }\n  \
    \  lo = std::min(lo, int(a[p.r][p.c]));\n    hi = std::max(hi, int(a[p.r][p.c]));\n\
    \  }\n  std::vector<int> v;\n  for (auto const &row : a) {\n    v.insert(v.end(),\
    \ row.begin(), row.end());\n  }\n  std::sort(v.begin(), v.end());\n  v.erase(std::unique(v.begin(),\
    \ v.end()), v.end());\n  auto reaches = [&](int L, int U) {\n    std::vector<char>\
    \ seen(h * w);\n    std::vector<int> q{s.r * w + s.c};\n    seen[q[0]] = true;\n\
    \    int need = remain;\n    for (std::size_t i = 0; i < q.size(); ++i) {\n  \
    \    int p = q[i];\n      need -= marked[p];\n      if (need == 0) {\n       \
    \ return true;\n      }\n      for (int d = -1; d <= 1; ++d) {\n        for (int\
    \ e = -1; e <= 1; ++e) {\n          int r = p / w + d, c = p % w + e;\n      \
    \    if (r >= 0 && c >= 0 && r < h && c < w && !seen[r * w + c] && a[r][c] >=\
    \ L &&\n              a[r][c] <= U) {\n            q.push_back(r * w + c);\n \
    \           seen[r * w + c] = true;\n          }\n        }\n      }\n    }\n\
    \    return false;\n  };\n  AltitudeBand best{std::int64_t(v.back()) - v.front(),\
    \ v.front(), v.back()};\n  auto t = std::lower_bound(v.begin(), v.end(), hi);\n\
    \  for (int L : v) {\n    if (L > lo) {\n      break;\n    }\n    while (t !=\
    \ v.end() && !reaches(L, *t)) {\n      ++t;\n    }\n    if (t == v.end()) {\n\
    \      break;\n    }\n    auto width = std::int64_t(*t) - L;\n    if (width <\
    \ best.width) {\n      best = {width, L, *t};\n    }\n  }\n  return best;\n}\n\
    } // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/PostmanAltitudeBand.hpp
  requiredBy:
  - tests/sequence_grid2_11.cpp
  - tests/sequence_grid2_11_samples.cpp
  timestamp: '2026-12-27 03:09:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PostmanAltitudeBand.hpp
layout: document
title: "\u51FA\u767A\u70B9\u304B\u3089\u5168\u5BB6\u3092\u8A2A\u554F\u3067\u304D\u308B\
  \u6700\u3082\u72ED\u3044\u6A19\u9AD8\u5E2F\u3092\u6C42\u3081\u308B"
---

標高盤・出発点・家の集合に対し、縦横斜めに隣り合うセルを歩いて全家を訪問する。経路上の最高標高と最低標高の差を最小化する。

## API

`postman_altitude_band(a,start,houses)`。出発点と家がすべて帯に含まれること。空の家集合も可。辺ごとの高低差制限ではない。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/PostmanAltitudeBand.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto b=postman_altitude_band({{1,4,7}},{0,0},{{0,2}});
    assert(b.width==6 && b.low==1 && b.high==7);
}
~~~
{% endraw %}

## 正当性

下限を高くすると使えるセルは減るので、到達に必要な最小上限は下がらない。ソートした実在標高に対して2本のポインタを動かし、各候補帯で出発点から到達できるか確認する。

## 計算量・制約

$S=HW$、異なる標高数 $D$、家の指定数 $P$ として時間 $O(S\log S+DS+P)$、領域 $O(S)$。
