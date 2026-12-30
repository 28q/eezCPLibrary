---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_05.cpp
    title: tests/multiset_expansion_05.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/LargestRemainderSeats.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LargestRemainderSeats.hpp
  bundledCode: "#line 2 \"daily/algorithm/LargestRemainderSeats.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/LargestRemainderSeats.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <numeric>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\ninline std::vector<std::uint32_t> largest_remainder_seats(std::span<const\
    \ std::uint32_t> weights,std::uint32_t h){\n    using U=std::uint64_t;std::vector<std::uint32_t>\
    \ seats(weights.size());if(!h)return seats;U total=0;\n    for(auto w:weights){if(w>std::numeric_limits<U>::max()-total)throw\
    \ std::overflow_error(\"population\");total+=w;}\n    if(!total)throw std::invalid_argument(\"\
    no population\");\n    std::vector<U> r(weights.size());std::vector<std::size_t>\
    \ order(weights.size());std::iota(order.begin(),order.end(),std::size_t{0});auto\
    \ left=h;\n    for(std::size_t i=0;i<weights.size();++i){U product=U(weights[i])*h;seats[i]=std::uint32_t(product/total);r[i]=product%total;left-=seats[i];}\n\
    \    std::sort(order.begin(),order.end(),[&](auto i,auto j){return r[i]!=r[j]?r[i]>r[j]:i<j;});\n\
    \    for(std::size_t i=0;i<left;++i)++seats[order[i]];\n    return seats;\n}\n\
    } // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LargestRemainderSeats.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LargestRemainderSeats.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <numeric>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\ninline std::vector<std::uint32_t> largest_remainder_seats(std::span<const\
    \ std::uint32_t> weights,std::uint32_t h){\n    using U=std::uint64_t;std::vector<std::uint32_t>\
    \ seats(weights.size());if(!h)return seats;U total=0;\n    for(auto w:weights){if(w>std::numeric_limits<U>::max()-total)throw\
    \ std::overflow_error(\"population\");total+=w;}\n    if(!total)throw std::invalid_argument(\"\
    no population\");\n    std::vector<U> r(weights.size());std::vector<std::size_t>\
    \ order(weights.size());std::iota(order.begin(),order.end(),std::size_t{0});auto\
    \ left=h;\n    for(std::size_t i=0;i<weights.size();++i){U product=U(weights[i])*h;seats[i]=std::uint32_t(product/total);r[i]=product%total;left-=seats[i];}\n\
    \    std::sort(order.begin(),order.end(),[&](auto i,auto j){return r[i]!=r[j]?r[i]>r[j]:i<j;});\n\
    \    for(std::size_t i=0;i<left;++i)++seats[order[i]];\n    return seats;\n}\n\
    } // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/LargestRemainderSeats.hpp
  requiredBy:
  - tests/multiset_expansion_05.cpp
  timestamp: '2026-12-27 02:49:47+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/LargestRemainderSeats.hpp
layout: document
title: "\u6BD4\u4F8B\u914D\u5206\u3092\u5E8A\u3068\u4F59\u308A\u306E\u964D\u9806\u3067\
  \u6574\u6570\u5316\u3059\u308B\u65B9\u6CD5"
---

非負の人数 $w_i$ と配る枠数 $H$ が与えられる。各群の理想枠数は $Hw_i/\sum w_i$。まず床を配り、残りは小数部分が大きい群から 1 枠ずつ配る。 同じ余りは小さい添字を優先した配分を厳密な整数計算で返す。

## API

`largest_remainder_seats(weights,h)` は各群への非負32ビット枠数。総人数は64ビット以内。総人数 0 でも枠数 0 は全 0、正の枠数は不正。

~~~cpp
#include "daily/algorithm/LargestRemainderSeats.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> w{5,3,2}; auto s=largest_remainder_seats(w,7); assert((s==std::vector<std::uint32_t>{4,2,1}));
}
~~~

## 正当性と計算量

全ての理想枠は分母が同じなので、整数積 $Hw_i$ の商が保証枠、剰余の大小が小数部分の大小に一致する。余る枠数は各小数部分の和であり、正の余りを持つ群の個数以下。浮動小数を使わずに最後まで規定通り配分できる。

時間 $O(N\log N)$、空間 $O(N)$。
