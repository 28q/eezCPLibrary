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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ForbiddenGapSubsetCounts.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ForbiddenGapSubsetCounts.hpp
  bundledCode: "#line 2 \"daily/algorithm/ForbiddenGapSubsetCounts.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ForbiddenGapSubsetCounts.hpp.html\n\
    #include <cstdint>\n#include <map>\n#include <optional>\n#include <span>\n#include\
    \ <stdexcept>\n\nnamespace eez::daily {\ninline std::uint64_t forbidden_gap_subset_count(std::span<const\
    \ std::int32_t> a,std::uint32_t k){\n    if(a.size()>63)throw std::length_error(\"\
    exact count up to 63 items\");\n    using U=std::uint64_t;using S=std::int64_t;std::map<S,std::map<S,unsigned>>\
    \ g;for(S x:a){auto r=k?(x%S(k)+k)%k:0;++g[r][x];}\n    U product=1;for(auto const&[r,vals]:g){U\
    \ nt=1,t=0;std::optional<S> prev;for(auto [x,f]:vals){if(!k){product*=f+1;continue;}\n\
    \        auto any=nt+t,allow=prev&&x-*prev==k?nt:any;nt=any;t=allow*((U(1)<<f)-1);prev=x;}if(k)product*=nt+t;}return\
    \ product-1;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ForbiddenGapSubsetCounts.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ForbiddenGapSubsetCounts.hpp.html\n\
    #include <cstdint>\n#include <map>\n#include <optional>\n#include <span>\n#include\
    \ <stdexcept>\n\nnamespace eez::daily {\ninline std::uint64_t forbidden_gap_subset_count(std::span<const\
    \ std::int32_t> a,std::uint32_t k){\n    if(a.size()>63)throw std::length_error(\"\
    exact count up to 63 items\");\n    using U=std::uint64_t;using S=std::int64_t;std::map<S,std::map<S,unsigned>>\
    \ g;for(S x:a){auto r=k?(x%S(k)+k)%k:0;++g[r][x];}\n    U product=1;for(auto const&[r,vals]:g){U\
    \ nt=1,t=0;std::optional<S> prev;for(auto [x,f]:vals){if(!k){product*=f+1;continue;}\n\
    \        auto any=nt+t,allow=prev&&x-*prev==k?nt:any;nt=any;t=allow*((U(1)<<f)-1);prev=x;}if(k)product*=nt+t;}return\
    \ product-1;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ForbiddenGapSubsetCounts.hpp
  requiredBy:
  - tests/multiset_expansion_15_samples.cpp
  - tests/multiset_expansion_15.cpp
  timestamp: '2026-12-27 17:15:56+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ForbiddenGapSubsetCounts.hpp
layout: document
title: "\u5024\u306E\u5DEE\u304C\u3061\u3087\u3046\u3069\u6307\u5B9A\u5024\u306B\u306A\
  \u308B\u4E8C\u54C1\u3092\u542B\u307E\u306A\u3044\u90E8\u5206\u96C6\u5408\u306E\u6570\
  \u3092\u6C42\u3081\u308B"
---

符号付き整数の袋から一部の添字を選ぶ。選ばれた異なる添字の値の絶対差が $K$ と等しくなってはならない。 条件を満たす非空の選択数を正確に返す。

## API

`forbidden_gap_subset_count(a,k)`。32ビット整数を63個まで扱い、$K$ は非負32ビット。添字が違えば別の選択。

~~~cpp
#include "daily/algorithm/ForbiddenGapSubsetCounts.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::int32_t>a{-2,0,2}; assert(forbidden_gap_subset_count(a,2)==4);
}
~~~

## 正当性と計算量

正の $K$ では同じ余りの値を昇順に連ねる。隣接値の差が $K$ の場所だけ同時採用禁止で、各値の重複数 $f$ からの非空選択は $2^f-1$ 通り。直前値の採用・不採用に分けたパスDPを行う。$K=0$ は各値の添字を0本または1本選ぶ。最後に空集合を引く。

時間 $O(N\log N)$、空間 $O(N)$。
