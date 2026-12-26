---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_01.cpp
    title: tests/multiset_expansion_01.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MaxMexInsertGrowth.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MaxMexInsertGrowth.hpp
  bundledCode: "#line 2 \"daily/algorithm/MaxMexInsertGrowth.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/MaxMexInsertGrowth.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <span>\n#include <vector>\n\
    \nnamespace eez::daily {\ninline std::uint64_t max_mex_cardinality(std::span<const\
    \ std::uint32_t> values,std::uint32_t steps) {\n    std::vector<std::uint32_t>\
    \ a(values.begin(),values.end());\n    std::sort(a.begin(),a.end());\n    a.erase(std::unique(a.begin(),a.end()),a.end());\n\
    \    const std::uint64_t count=a.size();\n    if (!steps) return count;\n    if\
    \ (a.empty() || count==std::uint64_t(a.back())+1) return count+steps;\n    std::uint64_t\
    \ mex=0;\n    for(auto x:a){if(x!=mex) break; ++mex;}\n    const auto candidate=std::uint32_t((std::uint64_t(a.back())+mex+1)/2);\n\
    \    return count+!std::binary_search(a.begin(),a.end(),candidate);\n}\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MaxMexInsertGrowth.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MaxMexInsertGrowth.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <span>\n#include <vector>\n\
    \nnamespace eez::daily {\ninline std::uint64_t max_mex_cardinality(std::span<const\
    \ std::uint32_t> values,std::uint32_t steps) {\n    std::vector<std::uint32_t>\
    \ a(values.begin(),values.end());\n    std::sort(a.begin(),a.end());\n    a.erase(std::unique(a.begin(),a.end()),a.end());\n\
    \    const std::uint64_t count=a.size();\n    if (!steps) return count;\n    if\
    \ (a.empty() || count==std::uint64_t(a.back())+1) return count+steps;\n    std::uint64_t\
    \ mex=0;\n    for(auto x:a){if(x!=mex) break; ++mex;}\n    const auto candidate=std::uint32_t((std::uint64_t(a.back())+mex+1)/2);\n\
    \    return count+!std::binary_search(a.begin(),a.end(),candidate);\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/MaxMexInsertGrowth.hpp
  requiredBy:
  - tests/multiset_expansion_01.cpp
  timestamp: '2026-12-27 02:01:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MaxMexInsertGrowth.hpp
layout: document
title: "\u6700\u5927\u5024\u3068 MEX \u306E\u5E73\u5747\u3092\u5207\u308A\u4E0A\u3052\
  \u3066\u96C6\u5408\u306B\u52A0\u3048\u308B"
---

非負整数の袋で毎手、最大値と MEX の平均を切り上げた数を追加する。空袋の最初の追加値は 0 とする。 指定手数後に含まれる値の種類数を求める。

## API

`max_mex_cardinality(values, steps)`。入力重複は無視してよい。値・手数は非負32ビット、返り値は64ビット整数。

~~~cpp
#include "daily/algorithm/MaxMexInsertGrowth.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> a{0,1,5,5};
    assert(max_mex_cardinality(a,20)==4);
}
~~~

## 正当性と計算量

袋が $0$ から最大値までをすべて含むなら、毎回直後の値を追加して伸び続ける。それ以外なら追加値は MEX より大きく（MEX と最大値が異なる）、最大値以下。最初の手でどちらも変化しないため、2 手目以降は同じ値を追加する。

値の個数 $N$ に対して時間 $O(N\log N)$、追加空間 $O(N)$。
