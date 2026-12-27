---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_32.cpp
    title: tests/sequence_grid2_32.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_32_samples.cpp
    title: tests/sequence_grid2_32_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/AisleFamilySeatPacking.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AisleFamilySeatPacking.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/AisleFamilySeatPacking.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/AisleFamilySeatPacking.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AisleFamilySeatPacking.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline std::int64_t aisle_family_seat_packing(int rows, const std::vector<Cell>\
    \ &reserved) {\n  if (rows < 0) {\n    throw std::invalid_argument(\"rows\");\n\
    \  }\n  std::map<int, unsigned> mask;\n  for (auto p : reserved) {\n    if (p.r\
    \ < 0 || p.r >= rows || p.c < 0 || p.c >= 10) {\n      throw std::invalid_argument(\"\
    seat\");\n    }\n    mask[p.r] |= 1U << p.c;\n  }\n  std::int64_t ans = 2LL *\
    \ rows;\n  for (auto [r, b] : mask) {\n    (void)r;\n    int sides = ((b & (15U\
    \ << 1)) == 0) + ((b & (15U << 5)) == 0);\n    ans -= 2 - (sides ? sides : int((b\
    \ & (15U << 3)) == 0));\n  }\n  return ans;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/AisleFamilySeatPacking.hpp
  requiredBy:
  - tests/sequence_grid2_32.cpp
  - tests/sequence_grid2_32_samples.cpp
  timestamp: '2026-12-27 18:09:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/AisleFamilySeatPacking.hpp
layout: document
title: "\u4E88\u7D04\u6E08\u307F\u306E\u6620\u753B\u9928\u30674\u4EBA\u5BB6\u65CF\u306E\
  \u5EA7\u308C\u308B\u5217\u5185\u30B0\u30EB\u30FC\u30D7\u3092\u6700\u5927\u5316\u3059\
  \u308B"
---

各列が10席の映画館で、家族4人が使用できる席群を2～5、4～7、6～9番とする。既予約席を避け、互いに席を共用しない家族の最大数を求める。

## API

`aisle_family_seat_packing(row_count,reserved)`。入力座標は全て0始まり、許容群は列番号 [1,4], [3,6], [5,8]。同一席の重複予約を許す。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/AisleFamilySeatPacking.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(aisle_family_seat_packing(1000000000,{{0,1},{0,8}})==1999999999LL);
}
~~~
{% endraw %}

## 正当性

一つの行で2群同時に取れるのは左と右の組だけ。左右を先に試し、どちらも取れないときだけ中央配置が可能かを調べれば最大。予約のない行には常に2群入る。

## 計算量・制約

予約数 $R$ として時間 $O(R\log R)$、空間 $O(R)$。
