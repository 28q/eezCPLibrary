---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/dp/SubsetZeta.hpp
    title: "\u90E8\u5206\u96C6\u5408\u30FB\u4E0A\u4F4D\u96C6\u5408\u306E\u30BC\u30FC\
      \u30BF\u5909\u63DB"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_quadratic_rank_and_symmetric.cpp
    title: tests/daily_quadratic_rank_and_symmetric.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/convolution/SubsetIntersectionHistogram.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/convolution/SubsetIntersectionHistogram.hpp
  bundledCode: "#line 2 \"daily/convolution/SubsetIntersectionHistogram.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/convolution/SubsetIntersectionHistogram.hpp.html\n\
    #line 2 \"daily/dp/SubsetZeta.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/dp/SubsetZeta.hpp.html\n\
    #include <bit>\n#include <cassert>\n#include <cstddef>\n#include <vector>\n\n\
    namespace eez::daily {\n// When superset is false, collect from subsets; otherwise\
    \ collect from supersets.\ntemplate<class T>\nvoid subset_zeta(std::vector<T>&\
    \ a, bool superset = false) {\n    assert(std::has_single_bit(a.size()));\n  \
    \  for (std::size_t bit = 1; bit < a.size(); bit <<= 1)\n        for (std::size_t\
    \ j = 0; j < a.size(); j += bit * 2)\n            for (std::size_t k = j; k <\
    \ j + bit; ++k)\n                if (superset) a[k] += a[k + bit];\n         \
    \       else a[k + bit] += a[k];\n}\n\ntemplate<class T>\nvoid subset_mobius(std::vector<T>&\
    \ a, bool superset = false) {\n    assert(std::has_single_bit(a.size()));\n  \
    \  for (std::size_t bit = 1; bit < a.size(); bit <<= 1)\n        for (std::size_t\
    \ j = 0; j < a.size(); j += bit * 2)\n            for (std::size_t k = j; k <\
    \ j + bit; ++k)\n                if (superset) a[k] -= a[k + bit];\n         \
    \       else a[k + bit] -= a[k];\n}\n} // namespace eez::daily\n#line 4 \"daily/convolution/SubsetIntersectionHistogram.hpp\"\
    \n#include <algorithm>\n#line 7 \"daily/convolution/SubsetIntersectionHistogram.hpp\"\
    \n#include <stdexcept>\n#line 9 \"daily/convolution/SubsetIntersectionHistogram.hpp\"\
    \n\nnamespace eez::daily {\n\n// Histogram by |A intersect B|, or |A union B|\
    \ if by_union is true.\ntemplate<class T>\nstd::vector<T> subset_intersection_histogram(std::vector<T>\
    \ a,std::vector<T> b,bool by_union=false) {\n    if(a.size()!=b.size() || (!a.empty()\
    \ && !std::has_single_bit(a.size())))\n        throw std::invalid_argument(\"\
    invalid subset histogram dimensions\");\n    if(a.empty()) return {};\n    const\
    \ auto d=static_cast<std::size_t>(std::countr_zero(a.size()));\n    subset_zeta(a,!by_union);\n\
    \    subset_zeta(b,!by_union);\n    std::vector<T> moments(d+1,T{0}),choose(d+1,T{0});\n\
    \    for(std::size_t i=0;i<a.size();++i) {\n        const auto rank=static_cast<std::size_t>(std::popcount(i));\n\
    \        auto& r=moments[by_union?d-rank:rank];\n        r=r+a[i]*b[i];\n    }\n\
    \    choose[0]=T{1};\n    for(std::size_t i=1;i<=d;++i)\n        for(auto j=i;j>0;--j)\
    \ choose[j]=choose[j]+choose[j-1];\n    // moments[j] = sum_{i>=j} C(i,j)*histogram[i].\n\
    \    for(auto i=d;i>0;--i) {\n        for(std::size_t j=0;j<i;++j) moments[j]=moments[j]-choose[j]*moments[i];\n\
    \        for(std::size_t j=1;j<i;++j) choose[j]=choose[j]-choose[j-1];\n    }\n\
    \    if(by_union) std::reverse(moments.begin(),moments.end());\n    return moments;\n\
    }\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/convolution/SubsetIntersectionHistogram.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/convolution/SubsetIntersectionHistogram.hpp.html\n\
    #include \"../dp/SubsetZeta.hpp\"\n#include <algorithm>\n#include <bit>\n#include\
    \ <cstddef>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\
    \n// Histogram by |A intersect B|, or |A union B| if by_union is true.\ntemplate<class\
    \ T>\nstd::vector<T> subset_intersection_histogram(std::vector<T> a,std::vector<T>\
    \ b,bool by_union=false) {\n    if(a.size()!=b.size() || (!a.empty() && !std::has_single_bit(a.size())))\n\
    \        throw std::invalid_argument(\"invalid subset histogram dimensions\");\n\
    \    if(a.empty()) return {};\n    const auto d=static_cast<std::size_t>(std::countr_zero(a.size()));\n\
    \    subset_zeta(a,!by_union);\n    subset_zeta(b,!by_union);\n    std::vector<T>\
    \ moments(d+1,T{0}),choose(d+1,T{0});\n    for(std::size_t i=0;i<a.size();++i)\
    \ {\n        const auto rank=static_cast<std::size_t>(std::popcount(i));\n   \
    \     auto& r=moments[by_union?d-rank:rank];\n        r=r+a[i]*b[i];\n    }\n\
    \    choose[0]=T{1};\n    for(std::size_t i=1;i<=d;++i)\n        for(auto j=i;j>0;--j)\
    \ choose[j]=choose[j]+choose[j-1];\n    // moments[j] = sum_{i>=j} C(i,j)*histogram[i].\n\
    \    for(auto i=d;i>0;--i) {\n        for(std::size_t j=0;j<i;++j) moments[j]=moments[j]-choose[j]*moments[i];\n\
    \        for(std::size_t j=1;j<i;++j) choose[j]=choose[j]-choose[j-1];\n    }\n\
    \    if(by_union) std::reverse(moments.begin(),moments.end());\n    return moments;\n\
    }\n}  // namespace eez::daily\n"
  dependsOn:
  - daily/dp/SubsetZeta.hpp
  isVerificationFile: false
  path: daily/convolution/SubsetIntersectionHistogram.hpp
  requiredBy:
  - tests/daily_quadratic_rank_and_symmetric.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/convolution/SubsetIntersectionHistogram.hpp
layout: document
title: "\u96C6\u5408\u5BFE\u306E\u5171\u901A\u90E8\u5206\u307E\u305F\u306F\u548C\u96C6\
  \u5408\u30B5\u30A4\u30BA\u306E\u5206\u5E03"
---

## 問題

すべての部分集合に対する二つの重み列が与えられる。共通部分または和集合のサイズごとに、集合対の重み積を足し合わせる。

## API

`subset_intersection_histogram(a,b[,by_union])`

ビット幅 \(d\) に対し双方の係数列の長さは \(2^d\)。項の積は必ず `a[A]*b[B]` の順。
`by_union` が真なら和集合、既定は共通部分。添字が求めるサイズで、返る長さは \(d+1\)。両入力が空なら空。長さが異なる場合や、非空で長さが2の冪でなければ `std::invalid_argument`。
長さ1は $d=0$ で、空集合どうしの重み積1項を返す。
入力の配列は値渡しで、元の配列は変更しない。環の加減乗算だけを使い、逆元・除算は不要。個々のマスクの AND/OR 畳み込みが必要なら、サイズだけを返す本 API は使えない。

## 計算量

時間 \(O(d2^d)\)、領域 \(O(2^d)\)。\(d=0\) は定数時間。

## 使用例

~~~cpp
#include "daily/convolution/SubsetIntersectionHistogram.hpp"
#include <cassert>
#include <vector>
int main() {
    const std::vector<long long> a(4,1);
    const auto h=eez::daily::subset_intersection_histogram(a,a);
    assert(h==std::vector<long long>({9,6,1}));
}
~~~
