---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_10.cpp
    title: tests/multiset_expansion_10.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_10_samples.cpp
    title: tests/multiset_expansion_10_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/StickTriangleProfiles.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StickTriangleProfiles.hpp
  bundledCode: "#line 2 \"daily/algorithm/StickTriangleProfiles.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/StickTriangleProfiles.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <map>\n#include <numeric>\n#include <optional>\n#include\
    \ <set>\n#include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct StickAngleCounts{std::uint64_t acute=0,right=0,obtuse=0,invalid=0;};\n\
    inline StickAngleCounts stick_triangle_profiles(std::span<const std::uint32_t>\
    \ lengths){\n    using U=std::uint64_t;if(lengths.size()>3000000)throw std::length_error(\"\
    output domain\");std::vector<std::uint32_t> a(lengths.begin(),lengths.end());std::sort(a.begin(),a.end());if(!a.empty()&&a.front()==0)throw\
    \ std::invalid_argument(\"positive sides\");\n    auto n=a.size();auto sq=[](U\
    \ v){return v*v;};StickAngleCounts out;\n    for(std::size_t i=0;i<n;++i){std::size_t\
    \ right=0,obtuse=0,invalid=0;\n        for(std::size_t j=i+1;j<n;++j){auto gap=[&](std::size_t\
    \ k){return sq(a[k])-sq(a[j]);};right=std::max(right,j+1);while(right<n&&gap(right)<sq(a[i]))++right;\n\
    \            obtuse=std::max(obtuse,right);while(obtuse<n&&gap(obtuse)==sq(a[i]))++obtuse;\n\
    \            invalid=std::max(invalid,obtuse);while(invalid<n&&a[invalid]<U(a[i])+a[j])++invalid;\n\
    \            out.acute+=right-j-1;out.right+=obtuse-right;out.obtuse+=invalid-obtuse;out.invalid+=n-invalid;}}\n\
    \    return out;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StickTriangleProfiles.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/StickTriangleProfiles.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <map>\n#include <numeric>\n#include <optional>\n#include\
    \ <set>\n#include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct StickAngleCounts{std::uint64_t acute=0,right=0,obtuse=0,invalid=0;};\n\
    inline StickAngleCounts stick_triangle_profiles(std::span<const std::uint32_t>\
    \ lengths){\n    using U=std::uint64_t;if(lengths.size()>3000000)throw std::length_error(\"\
    output domain\");std::vector<std::uint32_t> a(lengths.begin(),lengths.end());std::sort(a.begin(),a.end());if(!a.empty()&&a.front()==0)throw\
    \ std::invalid_argument(\"positive sides\");\n    auto n=a.size();auto sq=[](U\
    \ v){return v*v;};StickAngleCounts out;\n    for(std::size_t i=0;i<n;++i){std::size_t\
    \ right=0,obtuse=0,invalid=0;\n        for(std::size_t j=i+1;j<n;++j){auto gap=[&](std::size_t\
    \ k){return sq(a[k])-sq(a[j]);};right=std::max(right,j+1);while(right<n&&gap(right)<sq(a[i]))++right;\n\
    \            obtuse=std::max(obtuse,right);while(obtuse<n&&gap(obtuse)==sq(a[i]))++obtuse;\n\
    \            invalid=std::max(invalid,obtuse);while(invalid<n&&a[invalid]<U(a[i])+a[j])++invalid;\n\
    \            out.acute+=right-j-1;out.right+=obtuse-right;out.obtuse+=invalid-obtuse;out.invalid+=n-invalid;}}\n\
    \    return out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/StickTriangleProfiles.hpp
  requiredBy:
  - tests/multiset_expansion_10.cpp
  - tests/multiset_expansion_10_samples.cpp
  timestamp: '2026-12-27 03:17:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/StickTriangleProfiles.hpp
layout: document
title: "\u8FBA\u9577\u3092\u4E09\u672C\u9078\u3093\u3067\u3067\u304D\u308B\u4E09\u89D2\
  \u5F62\u3092\u89D2\u5EA6\u5225\u306B\u6570\u3048\u308B"
---

正整数の棒から異なる添字三本を選んで三角形の三辺に使う。同じ長さの棒も区別する。 鋭角・直角・鈍角三角形と、成立しない三つ組の個数を返す。

## API

`stick_triangle_profiles(lengths)` は4区分の64ビット個数を返す。辺は正32ビット、棒は300万本以下（計算は二乗時間）。点座標3点の角度分類とは異なる。

~~~cpp
#include "daily/algorithm/StickTriangleProfiles.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>a{2,3,4,5}; auto c=stick_triangle_profiles(a); assert(c.right==1 && c.invalid==1 && c.obtuse==2);
}
~~~

## 正当性と計算量

辺を $a\le b\le c$ の順に扱う。$c\ge a+b$ では三角形が成立しない。残りは $c^2-b^2$ と $a^2$ の大小で鋭・直・鈍に分かれる。$a$ 固定で $b$ を増やすと各境界の $c$ の添字が右へしか進まないので、3本のポインタで線形に走査する。二乗和を直接足さないため最大32ビット辺でも桁あふれしない。

時間 $O(N^2)$、空間 $O(N)$。
