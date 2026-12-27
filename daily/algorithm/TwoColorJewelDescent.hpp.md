---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_20.cpp
    title: tests/multiset_expansion_20.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_20_samples.cpp
    title: tests/multiset_expansion_20_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TwoColorJewelDescent.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoColorJewelDescent.hpp
  bundledCode: "#line 2 \"daily/algorithm/TwoColorJewelDescent.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoColorJewelDescent.hpp.html\n\
    #include <cstdint>\n#include <limits>\n#include <stdexcept>\n\nnamespace eez::daily\
    \ {\nstruct JewelDescentCounts {\n    std::uint64_t red, blue;\n};\ninline JewelDescentCounts\
    \ two_color_jewel_descent(unsigned n, std::uint32_t x, std::uint32_t y) {\n  \
    \  if (!n || n > 1000000)\n        throw std::out_of_range(\"jewel level\");\n\
    \    using U = std::uint64_t;\n    auto addmul = [](U a, U b, U c) {\n       \
    \ if (c && b > (std::numeric_limits<U>::max() - a) / c)\n            throw std::overflow_error(\"\
    jewel yield\");\n        return a + b * c;\n    };\n    U red = 0, blue = 1;\n\
    \    for (unsigned level = 1; level < n; ++level) {\n        blue = addmul(red,\
    \ y, blue);\n        red = addmul(red, x, blue);\n    }\n    return {red, blue};\n\
    }\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoColorJewelDescent.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TwoColorJewelDescent.hpp.html\n\
    #include <cstdint>\n#include <limits>\n#include <stdexcept>\n\nnamespace eez::daily\
    \ {\nstruct JewelDescentCounts {\n    std::uint64_t red, blue;\n};\ninline JewelDescentCounts\
    \ two_color_jewel_descent(unsigned n, std::uint32_t x, std::uint32_t y) {\n  \
    \  if (!n || n > 1000000)\n        throw std::out_of_range(\"jewel level\");\n\
    \    using U = std::uint64_t;\n    auto addmul = [](U a, U b, U c) {\n       \
    \ if (c && b > (std::numeric_limits<U>::max() - a) / c)\n            throw std::overflow_error(\"\
    jewel yield\");\n        return a + b * c;\n    };\n    U red = 0, blue = 1;\n\
    \    for (unsigned level = 1; level < n; ++level) {\n        blue = addmul(red,\
    \ y, blue);\n        red = addmul(red, x, blue);\n    }\n    return {red, blue};\n\
    }\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/TwoColorJewelDescent.hpp
  requiredBy:
  - tests/multiset_expansion_20.cpp
  - tests/multiset_expansion_20_samples.cpp
  timestamp: '2026-12-27 17:38:39+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TwoColorJewelDescent.hpp
layout: document
title: "\u8D64\u9752\u306E\u5B9D\u77F3\u3092\u30EC\u30D9\u30EB\u5225\u306E\u56FA\u5B9A\
  \u898F\u5247\u3067\u5C55\u958B\u3057\u3001\u6700\u4F4E\u30EC\u30D9\u30EB\u306E\u9752\
  \u500B\u6570\u3092\u6570\u3048\u308B"
---

レベル $n>1$ の赤1個を、下の赤1個と同レベルの青 $X$ 個にする。青1個は下の赤1個と下の青 $Y$ 個になる。 所定レベルの赤または青を一個から開始したとき得られるレベル1の青の最大個数を返す。

## API

`two_color_jewel_descent(level,x,y)`。$1\le n\le10^6$、$X,Y$ は非負32ビット。開始色別に64ビットで結果を返し、そのいずれかが範囲外なら例外。

~~~cpp
#include "daily/algorithm/TwoColorJewelDescent.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=two_color_jewel_descent(3,2,3); assert(p.red==36 && p.blue==15);
}
~~~

## 正当性と計算量

非負個数で途中終了に利益はない。レベル1から開始する場合の収量は赤0・青1。上レベルの青の収量が $R+YB$、同レベルの赤は $R+X(R+YB)$ となるので、下レベルの二値から順に更新する。

時間 $O(n)$、空間 $O(1)$。
