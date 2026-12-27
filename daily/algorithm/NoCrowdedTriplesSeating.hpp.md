---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_31.cpp
    title: tests/sequence_grid2_31.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_31_samples.cpp
    title: tests/sequence_grid2_31_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/NoCrowdedTriplesSeating.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NoCrowdedTriplesSeating.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/NoCrowdedTriplesSeating.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/NoCrowdedTriplesSeating.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NoCrowdedTriplesSeating.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <array>\n\
    namespace eez::daily::board {\ninline std::int64_t no_crowded_seating_capacity(int\
    \ h, int w) {\n  if (h < 0 || w < 0) {\n    throw std::invalid_argument(\"negative\
    \ dimension\");\n  }\n  auto n = std::int64_t(h) * w;\n  if (std::min(h, w) <\
    \ 3) {\n    int l = std::max(h, w);\n    return std::int64_t(std::min(h, w)) *\
    \ (l - l / 3);\n  }\n  return n - n / 3;\n}\ninline Bits no_crowded_seating_layout(int\
    \ h, int w) {\n  if (h < 0 || w < 0 || std::int64_t(h) * w > 10000000) {\n   \
    \ throw std::invalid_argument(\"layout bounds\");\n  }\n  Bits b(h, std::string(w,\
    \ '0'));\n  int least = 0;\n  if (std::min(h, w) >= 3) {\n    std::array<int,\
    \ 3> cnt{};\n    for (int r = 0; r < h; ++r) {\n      for (int c = 0; c < w; ++c)\
    \ {\n        ++cnt[(r + c) % 3];\n      }\n    }\n    least = std::min_element(cnt.begin(),\
    \ cnt.end()) - cnt.begin();\n  }\n  for (int r = 0; r < h; ++r) {\n    for (int\
    \ c = 0; c < w; ++c) {\n      b[r][c] = std::min(h, w) < 3 ? char('0' + ((h <=\
    \ w ? c : r) % 3 != 2))\n                                   : char('0' + ((r +\
    \ c) % 3 != least));\n    }\n  }\n  return b;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/NoCrowdedTriplesSeating.hpp
  requiredBy:
  - tests/sequence_grid2_31.cpp
  - tests/sequence_grid2_31_samples.cpp
  timestamp: '2026-12-27 18:09:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/NoCrowdedTriplesSeating.hpp
layout: document
title: "\u7E26\u6A2A\u306E\u9023\u7D9A3\u5E2D\u3092\u3059\u3079\u3066\u57CB\u3081\u306A\
  \u3044\u6700\u5927\u7740\u5E2D\u914D\u7F6E"
---

H×Wの座席に対し、横または縦に3つの連続する着席席がない条件での最大人数と、その一例を求める。

## API

`no_crowded_seating_capacity(h,w)` と `no_crowded_seating_layout(h,w)`。前者は盤を確保しない。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/NoCrowdedTriplesSeating.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(no_crowded_seating_capacity(5,5)==17); auto seats=no_crowded_seating_layout(2,5); assert(seats[0]=="11011");
}
~~~
{% endraw %}

## 正当性

短辺2以下では長辺方向を各行独立に110の周期で埋める。両辺3以上では (行+列) mod 3 の最少頻度の剰余だけ空ければ ⌈2HW/3⌉ 人。上界には互いに素な直線3連を ⌊HW/3⌋ 個取ればよい。寸法から3ずつ帯を除くと残りは両辺3,4,5。辺3と4×4,4×5は帯で分けられ、5×5の例は ABCCC / ABDDD / AB.EF / GGGEF / HHHEF（同字が1本の直線3連）。

## 計算量・制約

最大人数は $O(1)$ 時間・空間、配置は $O(HW)$ 時間・空間。
