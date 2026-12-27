---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_15.cpp
    title: tests/multiset_expansion_15.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_15_samples.cpp
    title: tests/multiset_expansion_15_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/NonmultipleScoreSelection.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NonmultipleScoreSelection.hpp
  bundledCode: "#line 2 \"daily/algorithm/NonmultipleScoreSelection.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/NonmultipleScoreSelection.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n\nnamespace eez::daily {\nstruct NonmultipleScore{std::uint64_t\
    \ sum;std::optional<std::size_t> discarded;};\ninline std::optional<NonmultipleScore>\
    \ nonmultiple_score_selection(std::span<const std::uint32_t>a,std::uint32_t d){\n\
    \    if(!d)throw std::invalid_argument(\"positive divisor\");\n    if(a.size()>std::numeric_limits<std::uint32_t>::max())throw\
    \ std::length_error(\"bag size\");\n    std::uint64_t sum=0;std::optional<std::size_t>\
    \ id;for(std::size_t i=0;i<a.size();++i){sum+=a[i];if(a[i]%d&&(!id||a[i]<a[*id]))id=i;}\n\
    \    if(sum%d)return NonmultipleScore{sum,std::nullopt};\n    if(!id)return std::nullopt;\n\
    \    return NonmultipleScore{sum-a[*id],id};\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NonmultipleScoreSelection.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/NonmultipleScoreSelection.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n\nnamespace eez::daily {\nstruct NonmultipleScore{std::uint64_t\
    \ sum;std::optional<std::size_t> discarded;};\ninline std::optional<NonmultipleScore>\
    \ nonmultiple_score_selection(std::span<const std::uint32_t>a,std::uint32_t d){\n\
    \    if(!d)throw std::invalid_argument(\"positive divisor\");\n    if(a.size()>std::numeric_limits<std::uint32_t>::max())throw\
    \ std::length_error(\"bag size\");\n    std::uint64_t sum=0;std::optional<std::size_t>\
    \ id;for(std::size_t i=0;i<a.size();++i){sum+=a[i];if(a[i]%d&&(!id||a[i]<a[*id]))id=i;}\n\
    \    if(sum%d)return NonmultipleScore{sum,std::nullopt};\n    if(!id)return std::nullopt;\n\
    \    return NonmultipleScore{sum-a[*id],id};\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/NonmultipleScoreSelection.hpp
  requiredBy:
  - tests/multiset_expansion_15.cpp
  - tests/multiset_expansion_15_samples.cpp
  timestamp: '2026-12-27 17:15:56+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/NonmultipleScoreSelection.hpp
layout: document
title: "\u5408\u8A08\u304C\u6307\u5B9A\u306E\u6B63\u6574\u6570\u306E\u500D\u6570\u3067\
  \u306A\u3044\u3088\u3046\u306B\u5F97\u70B9\u3092\u9078\u3093\u3067\u6700\u5927\u5316\
  \u3059\u308B"
---

各得点は非負整数で、使わない得点を任意に捨てられる。合計が正整数 $d$ の倍数ではないことを要求する。 可能なら最大得点と、捨てた添字（高々一個）を返す。

## API

`nonmultiple_score_selection(values,d)`。両方32ビット、要素数32ビット以下。解なしは `nullopt`。

~~~cpp
#include "daily/algorithm/NonmultipleScoreSelection.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>a{10,3,7}; auto z=nonmultiple_score_selection(a,10); assert(z && z->sum==17 && z->discarded==1);
}
~~~

## 正当性と計算量

全得点の和が条件を満たすなら全部使う。和が $d$ の倍数なら、捨てる側に少なくとも一個は $d$ の非倍数が必要。その中の最小の得点だけ捨てれば条件を満たし、損失も最小になる。

時間 $O(N)$、空間 $O(1)$。
