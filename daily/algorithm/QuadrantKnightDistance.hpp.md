---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_16.cpp
    title: tests/sequence_grid2_16.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_16_samples.cpp
    title: tests/sequence_grid2_16_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/QuadrantKnightDistance.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/QuadrantKnightDistance.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/QuadrantKnightDistance.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/QuadrantKnightDistance.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/QuadrantKnightDistance.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline std::int64_t quadrant_knight_distance(std::int64_t x, std::int64_t\
    \ y) {\n  constexpr std::int64_t lim = 1000000000000000000LL;\n  if (x < 0 ||\
    \ y < 0 || x > lim || y > lim) {\n    throw std::invalid_argument(\"coordinate\"\
    );\n  }\n  if (x < y) {\n    std::swap(x, y);\n  }\n  if (x == 1 && !y) {\n  \
    \  return 3;\n  }\n  if ((x == 1 && y == 1) || (x == 2 && y == 2)) {\n    return\
    \ 4;\n  }\n  auto d = std::max((x + 1) / 2, (x + y + 2) / 3);\n  return d + ((d\
    \ ^ x ^ y) & 1);\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/QuadrantKnightDistance.hpp
  requiredBy:
  - tests/sequence_grid2_16_samples.cpp
  - tests/sequence_grid2_16.cpp
  timestamp: '2026-12-27 03:28:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/QuadrantKnightDistance.hpp
layout: document
title: "\u7B2C1\u8C61\u9650\u304B\u3089\u51FA\u3089\u308C\u306A\u3044\u30CA\u30A4\u30C8\
  \u3092\u539F\u70B9\u3078\u904B\u3076\u6700\u5C11\u624B\u6570"
---

非負座標だけからなる無限盤で、ナイトの位置 (r,c) を原点まで移す最少手数を求める。負座標へ出る経路は使えない。

## API

`quadrant_knight_distance(r,c)`。0始まりで各座標は0..10^18。第1象限のため (1,1) は両側無限の盤と異なり4手。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/QuadrantKnightDistance.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(quadrant_knight_distance(1,1)==4);
    assert(quadrant_knight_distance(1,2)==1);
}
~~~
{% endraw %}

## 正当性

大・小の座標を x,y とする。1手で最大座標は高々2、座標和は高々3しか変わらず、手数は x+y と同じ偶奇。従って両下界以上の最小の同偶奇値が下界。x≤6 は有限BFSで直接確認すると例外は (1,0),(1,1),(2,2)。x≥7 で y>0 なら (x−2,y−1)、y=0 なら (x−2,1) へ戻すと次点は例外でなく、下界の各条件は元の手数−1で満たされる（x=y でも和の下界が最大座標条件を満たす）。帰納法で上界も一致する。

## 計算量・制約

時間・領域 $O(1)$。
