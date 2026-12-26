---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_02.cpp
    title: tests/multiset_expansion_02.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OneDonationMinima.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OneDonationMinima.hpp
  bundledCode: "#line 2 \"daily/algorithm/OneDonationMinima.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/OneDonationMinima.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <limits>\n#include <span>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\ninline std::uint64_t\
    \ maximum_one_donation_minima(std::span<const std::vector<std::uint32_t>> bags){\n\
    \    if(bags.empty())return 0;\n    if(bags.size()>std::numeric_limits<std::uint32_t>::max())throw\
    \ std::length_error(\"too many bags\");\n    std::uint32_t least=UINT32_MAX,second=UINT32_MAX;std::uint64_t\
    \ sum=0;\n    for(const auto& b:bags){\n        if(b.size()<2)throw std::invalid_argument(\"\
    two items required per bag\");\n        std::uint32_t x=UINT32_MAX,y=UINT32_MAX;\n\
    \        for(auto z:b){if(z<x){y=x;x=z;}else if(z<y)y=z;}\n        least=std::min(least,x);second=std::min(second,y);sum+=y;\n\
    \    }\n    return sum-second+least;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OneDonationMinima.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OneDonationMinima.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <limits>\n#include <span>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\ninline std::uint64_t\
    \ maximum_one_donation_minima(std::span<const std::vector<std::uint32_t>> bags){\n\
    \    if(bags.empty())return 0;\n    if(bags.size()>std::numeric_limits<std::uint32_t>::max())throw\
    \ std::length_error(\"too many bags\");\n    std::uint32_t least=UINT32_MAX,second=UINT32_MAX;std::uint64_t\
    \ sum=0;\n    for(const auto& b:bags){\n        if(b.size()<2)throw std::invalid_argument(\"\
    two items required per bag\");\n        std::uint32_t x=UINT32_MAX,y=UINT32_MAX;\n\
    \        for(auto z:b){if(z<x){y=x;x=z;}else if(z<y)y=z;}\n        least=std::min(least,x);second=std::min(second,y);sum+=y;\n\
    \    }\n    return sum-second+least;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/OneDonationMinima.hpp
  requiredBy:
  - tests/multiset_expansion_02.cpp
  timestamp: '2026-12-27 02:22:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/OneDonationMinima.hpp
layout: document
title: "\u5404\u888B\u304B\u3089\u9AD8\u3005\u4E00\u54C1\u3060\u3051\u5BC4\u4ED8\u3057\
  \u3066\u888B\u306E\u6700\u5C0F\u5024\u306E\u548C\u3092\u6700\u5927\u306B\u3059\u308B"
---

各袋に 2 品以上入っている。各袋は元の品のうち高々一つを他の任意の袋へ送れる。受け取る品数は無制限。 操作後の各袋の最小値の総和の最大値を求める。

## API

`maximum_one_donation_minima(bags)` は32ビット値の袋のリストから64ビットの最大値を返す。空なら 0、2 品未満の袋は `invalid_argument`、袋数は32ビット以内。

~~~cpp
#include "daily/algorithm/OneDonationMinima.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::vector<std::uint32_t>> b{ {1,8}, {2,4} };
    assert(maximum_one_donation_minima(b)==9);
}
~~~

## 正当性と計算量

各袋は元の第 2 最小値を超える最小値にはできない。全体の最小値を持つ袋だけはその値が上限なので、総和は第 2 最小値合計からその最小のものを引き全体最小を足した値以下。その袋を受取先として他全袋から最小値を送れば上限に一致する。

全品数 $N$ として時間 $O(N)$、追加空間 $O(1)$。
