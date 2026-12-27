---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_22.cpp
    title: tests/multiset_expansion_22.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_22_samples.cpp
    title: tests/multiset_expansion_22_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OneStepOccupiedHouses.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OneStepOccupiedHouses.hpp
  bundledCode: "#line 2 \"daily/algorithm/OneStepOccupiedHouses.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/OneStepOccupiedHouses.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::pair<std::size_t, std::size_t> one_step_occupied_houses(std::span<const\
    \ std::int32_t> v) {\n    std::vector<std::int32_t> a(v.begin(), v.end());\n \
    \   std::sort(a.begin(), a.end());\n    std::int64_t cover = std::numeric_limits<std::int64_t>::min(),\
    \ last = cover;\n    std::size_t lo = 0, hi = 0;\n    for (std::int64_t p : a)\
    \ {\n        if (cover < p - 1) {\n            cover = p + 1;\n            ++lo;\n\
    \        }\n        auto at = std::max(last + 1, p - 1);\n        if (at <= p\
    \ + 1) {\n            last = at;\n            ++hi;\n        }\n    }\n    return\
    \ {lo, hi};\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OneStepOccupiedHouses.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OneStepOccupiedHouses.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::pair<std::size_t, std::size_t> one_step_occupied_houses(std::span<const\
    \ std::int32_t> v) {\n    std::vector<std::int32_t> a(v.begin(), v.end());\n \
    \   std::sort(a.begin(), a.end());\n    std::int64_t cover = std::numeric_limits<std::int64_t>::min(),\
    \ last = cover;\n    std::size_t lo = 0, hi = 0;\n    for (std::int64_t p : a)\
    \ {\n        if (cover < p - 1) {\n            cover = p + 1;\n            ++lo;\n\
    \        }\n        auto at = std::max(last + 1, p - 1);\n        if (at <= p\
    \ + 1) {\n            last = at;\n            ++hi;\n        }\n    }\n    return\
    \ {lo, hi};\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/OneStepOccupiedHouses.hpp
  requiredBy:
  - tests/multiset_expansion_22_samples.cpp
  - tests/multiset_expansion_22.cpp
  timestamp: '2026-12-27 18:11:16+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/OneStepOccupiedHouses.hpp
layout: document
title: "\u5404\u4EBA\u3092\u76F4\u7DDA\u4E0A\u3067\u4E00\u6B69\u307E\u3067\u52D5\u304B\
  \u3057\u3066\u3001\u4F7F\u3046\u5BB6\u306E\u6570\u306E\u6700\u5C0F\u3068\u6700\u5927\
  \u3092\u6C42\u3081\u308B"
---

各人は整数座標の家に住み、独立に左隣・元の家・右隣から移転先を選ぶ。人数に制限はない。 少なくとも一人住む家の最小数と最大数を返す。

## API

`one_step_occupied_houses(positions)`。符号付き32ビット座標。範囲外への一歩も許し、空列で両方0。

~~~cpp
#include "daily/algorithm/OneStepOccupiedHouses.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::int32_t>a{1,2,4,4}; auto [lo,hi]=one_step_occupied_houses(a); assert(lo==2 && hi==4);
}
~~~

## 正当性と計算量

位置を昇順に走査する。最小化では直前に選んだ座標が届かないときに限り、許容区間の右端を選ぶ。この選択なら次の区間を最も多く覆える。最大化では各区間で直前に割り当てた異なる座標より右にある最左の空き座標を採る。左端・右端がともに非減少なので、最適な異なる家への割当をこの選択に交換できる。

時間 $O(N\log N)$、空間 $O(N)$。
