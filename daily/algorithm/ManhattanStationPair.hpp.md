---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_19.cpp
    title: tests/sequence_grid2_19.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_19_samples.cpp
    title: tests/sequence_grid2_19_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ManhattanStationPair.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ManhattanStationPair.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/ManhattanStationPair.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/ManhattanStationPair.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ManhattanStationPair.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nstruct StationPairPlacement {\n  std::int64_t cost;\n  Cell first, second;\n\
    };\ninline std::optional<StationPairPlacement> manhattan_station_pair(const Matrix\
    \ &a, int unit) {\n  auto [h, w] = detail::shape(a);\n  if (unit < 0) {\n    throw\
    \ std::invalid_argument(\"negative unit cost\");\n  }\n  using L = std::int64_t;\n\
    \  using P = std::pair<L, int>;\n  std::optional<StationPairPlacement> best;\n\
    \  for (bool reverse : {false, true}) {\n    const P none{std::numeric_limits<L>::max(),\
    \ -1};\n    std::vector<P> up(w, none);\n    for (int r = 0; r < h; ++r) {\n \
    \     P left = none;\n      for (int j = 0; j < w; ++j) {\n        int c = reverse\
    \ ? w - 1 - j : j;\n        P old = std::min(left, up[j]);\n        L d = L(unit)\
    \ * (L(r) + j);\n        if (old.second >= 0) {\n          L v = old.first + a[r][c]\
    \ + d;\n          if (!best || v < best->cost) {\n            best = StationPairPlacement{v,\
    \ {old.second / w, old.second % w}, {r, c}};\n          }\n        }\n       \
    \ up[j] = left = std::min(old, P{L(a[r][c]) - d, r * w + c});\n      }\n    }\n\
    \  }\n  return best;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ManhattanStationPair.hpp
  requiredBy:
  - tests/sequence_grid2_19_samples.cpp
  - tests/sequence_grid2_19.cpp
  timestamp: '2026-12-27 03:28:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ManhattanStationPair.hpp
layout: document
title: "\u4E8C\u5730\u70B9\u306E\u8A2D\u7F6E\u8CBB\u3068\u30DE\u30F3\u30CF\u30C3\u30BF\
  \u30F3\u63A5\u7D9A\u8CBB\u306E\u548C\u3092\u6700\u5C0F\u5316\u3059\u308B"
---

セルごとの設置費と1歩当たりの接続費 C に対し、異なる二セルに設備を置き、設置費の和と C 倍のマンハッタン距離の合計を最小化する。

## API

`manhattan_station_pair(cost,c)`。設置費は符号付き int32、接続費は非負 int32。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ManhattanStationPair.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=manhattan_station_pair({{3,1,4}},2); assert(p && p->cost==6);
}
~~~
{% endraw %}

## 正当性

行列がともに増える向きでは、前地点の設置費から C 倍の座標和を引いた最小値だけ保持すればよい。自分を使う前に上と左の接頭最小を参照して別地点を保証し、左右反転も走査して全ての対を覆う。

## 計算量・制約

時間 $O(HW)$、追加空間 $O(W)$。
