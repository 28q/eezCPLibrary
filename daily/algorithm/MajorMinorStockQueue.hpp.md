---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_33.cpp
    title: tests/multiset_expansion_33.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_33_samples.cpp
    title: tests/multiset_expansion_33_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MajorMinorStockQueue.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MajorMinorStockQueue.hpp
  bundledCode: "#line 2 \"daily/algorithm/MajorMinorStockQueue.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/MajorMinorStockQueue.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <stdexcept>\n\nnamespace eez::daily\
    \ {\ninline bool major_minor_stock_queue(std::uint64_t a, std::uint64_t b, std::uint64_t\
    \ major,\n                                    std::uint64_t minor) {\n    if (std::max({a,\
    \ b, major, minor}) > 1000000000000000000ULL)\n        throw std::out_of_range(\"\
    stock\");\n    return minor <= std::min(a, b) && major + minor <= a + b;\n}\n\
    } // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MajorMinorStockQueue.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MajorMinorStockQueue.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <stdexcept>\n\nnamespace eez::daily\
    \ {\ninline bool major_minor_stock_queue(std::uint64_t a, std::uint64_t b, std::uint64_t\
    \ major,\n                                    std::uint64_t minor) {\n    if (std::max({a,\
    \ b, major, minor}) > 1000000000000000000ULL)\n        throw std::out_of_range(\"\
    stock\");\n    return minor <= std::min(a, b) && major + minor <= a + b;\n}\n\
    } // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/MajorMinorStockQueue.hpp
  requiredBy:
  - tests/multiset_expansion_33_samples.cpp
  - tests/multiset_expansion_33.cpp
  timestamp: '2026-12-28 18:01:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MajorMinorStockQueue.hpp
layout: document
title: "\u591A\u3044\u5074\u30FB\u5C11\u306A\u3044\u5074\u306E\u5728\u5EAB\u3092\u4E00\
  \u3064\u53D6\u308B\u4E8C\u7A2E\u985E\u306E\u5BA2\u3092\u5168\u54E1\u53D7\u3051\u5165\
  \u308C\u3089\u308C\u308B\u304B\u5224\u5B9A\u3059\u308B"
---

二種類の在庫があり、各客は現在の多数側か少数側のどちらか決まった側から一つ取る。同数時には両タイプが異なる側を選ぶ。 客を並べ替えて全員に渡せるかを返す。

## API

`major_minor_stock_queue(a,b,major,minor)`。各数 $10^{18}$ 以下。

~~~cpp
#include "daily/algorithm/MajorMinorStockQueue.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(major_minor_stock_queue(1,4,4,1));
}
~~~

## 正当性と計算量

少数側を取るたび、二在庫の小さい方は必ず1減る。多数側を取っても小さい方は増えない。従って少数側の人数は初期の少ない在庫以下である必要がある。その全員を先に通し、多数側を後にすれば残り条件は総数だけ。

時間・空間 $O(1)$。
