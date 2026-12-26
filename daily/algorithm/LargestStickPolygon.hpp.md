---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_03.cpp
    title: tests/multiset_expansion_03.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/LargestStickPolygon.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LargestStickPolygon.hpp
  bundledCode: "#line 2 \"daily/algorithm/LargestStickPolygon.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/LargestStickPolygon.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <limits>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::optional<std::uint64_t> max_polygon_perimeter(std::span<const\
    \ std::uint32_t> sticks){\n    std::vector<std::uint32_t> a(sticks.begin(),sticks.end());std::sort(a.begin(),a.end());\n\
    \    std::uint64_t sum=0;for(auto v:a){if(!v)throw std::invalid_argument(\"zero\
    \ side\");if(v>std::numeric_limits<std::uint64_t>::max()-sum)throw std::overflow_error(\"\
    perimeter\");sum+=v;}\n    while(a.size()>=3){if(a.back()<sum-a.back())return\
    \ sum;sum-=a.back();a.pop_back();}\n    return std::nullopt;\n}\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LargestStickPolygon.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LargestStickPolygon.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <limits>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::optional<std::uint64_t> max_polygon_perimeter(std::span<const\
    \ std::uint32_t> sticks){\n    std::vector<std::uint32_t> a(sticks.begin(),sticks.end());std::sort(a.begin(),a.end());\n\
    \    std::uint64_t sum=0;for(auto v:a){if(!v)throw std::invalid_argument(\"zero\
    \ side\");if(v>std::numeric_limits<std::uint64_t>::max()-sum)throw std::overflow_error(\"\
    perimeter\");sum+=v;}\n    while(a.size()>=3){if(a.back()<sum-a.back())return\
    \ sum;sum-=a.back();a.pop_back();}\n    return std::nullopt;\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/LargestStickPolygon.hpp
  requiredBy:
  - tests/multiset_expansion_03.cpp
  timestamp: '2026-12-27 02:22:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/LargestStickPolygon.hpp
layout: document
title: "\u6B8B\u3059\u68D2\u3067\u975E\u9000\u5316\u591A\u89D2\u5F62\u306E\u5468\u9577\
  \u3092\u6700\u5927\u5316\u3059\u308B"
---

正の長さの棒の袋から 3 本以上を選び、すべての棒を辺として面積が正の単純多角形を作る。 最大周長または不可能を求める。

## API

`max_polygon_perimeter(sticks)` は64ビットの周長か `nullopt`。長さ 0 は不正、全入力長の和は64ビット以内とする。

~~~cpp
#include "daily/algorithm/LargestStickPolygon.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> a{1,12,1,2,5,50,3}; assert(max_polygon_perimeter(a)==12);
}
~~~

## 正当性と計算量

正の辺長で非退化多角形が作れる必要十分条件は、最長辺が他の辺の和より厳密に小さいこと。全棒で失敗すれば最長辺を含むどんな部分集合でも失敗する。最大辺を除く操作を繰り返し、最初に条件を満たした残り全体が最大周長。

時間 $O(N\log N)$、空間 $O(N)$。
