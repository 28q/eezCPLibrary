---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_11.cpp
    title: tests/multiset_expansion_11.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_11_samples.cpp
    title: tests/multiset_expansion_11_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TolerantApartmentMatches.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TolerantApartmentMatches.hpp
  bundledCode: "#line 2 \"daily/algorithm/TolerantApartmentMatches.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TolerantApartmentMatches.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <map>\n#include <numeric>\n#include <optional>\n#include\
    \ <set>\n#include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\ninline std::vector<std::pair<std::size_t,std::size_t>>\
    \ tolerant_apartment_matches(std::span<const std::int64_t> wanted,std::span<const\
    \ std::int64_t> offered,std::uint64_t d){\n    using U=std::uint64_t;auto sorted=[](auto\
    \ list){std::vector<std::pair<std::int64_t,std::size_t>> s;for(std::size_t i=0;i<list.size();++i)s.emplace_back(list[i],i);std::sort(s.begin(),s.end());return\
    \ s;};\n    auto a=sorted(wanted),b=sorted(offered);std::size_t i=0,j=0;std::vector<std::pair<std::size_t,std::size_t>>\
    \ out;\n    while(i<a.size()&&j<b.size()){auto x=a[i].first,y=b[j].first;if(x<y&&U(y)-U(x)>d)++i;else\
    \ if(y<x&&U(x)-U(y)>d)++j;else{out.emplace_back(a[i].second,b[j].second);++i;++j;}}return\
    \ out;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TolerantApartmentMatches.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TolerantApartmentMatches.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <map>\n#include <numeric>\n#include <optional>\n#include\
    \ <set>\n#include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\ninline std::vector<std::pair<std::size_t,std::size_t>>\
    \ tolerant_apartment_matches(std::span<const std::int64_t> wanted,std::span<const\
    \ std::int64_t> offered,std::uint64_t d){\n    using U=std::uint64_t;auto sorted=[](auto\
    \ list){std::vector<std::pair<std::int64_t,std::size_t>> s;for(std::size_t i=0;i<list.size();++i)s.emplace_back(list[i],i);std::sort(s.begin(),s.end());return\
    \ s;};\n    auto a=sorted(wanted),b=sorted(offered);std::size_t i=0,j=0;std::vector<std::pair<std::size_t,std::size_t>>\
    \ out;\n    while(i<a.size()&&j<b.size()){auto x=a[i].first,y=b[j].first;if(x<y&&U(y)-U(x)>d)++i;else\
    \ if(y<x&&U(x)-U(y)>d)++j;else{out.emplace_back(a[i].second,b[j].second);++i;++j;}}return\
    \ out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/TolerantApartmentMatches.hpp
  requiredBy:
  - tests/multiset_expansion_11.cpp
  - tests/multiset_expansion_11_samples.cpp
  timestamp: '2026-12-27 03:17:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TolerantApartmentMatches.hpp
layout: document
title: "\u5E0C\u671B\u9762\u7A4D\u3068\u306E\u8A31\u5BB9\u5DEE\u3092\u5B88\u3063\u3066\
  \u90E8\u5C4B\u3092\u3067\u304D\u308B\u3060\u3051\u591A\u304F\u5272\u308A\u5F53\u3066\
  \u308B"
---

希望値を持つ人と、実値を持つ部屋がある。差の絶対値が $D$ 以下の人と部屋を一対一に対応させられる。 対応数最大の割当を元の添字対で求める。

## API

`tolerant_apartment_matches(wanted,offered,d)`。値は符号付き64ビット、許容差は非負64ビット。返値の順は希望の昇順。同値も異なる添字。

~~~cpp
#include "daily/algorithm/TolerantApartmentMatches.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::int64_t>a{60,45,80,60},b{30,60,75}; assert(tolerant_apartment_matches(a,b,5).size()==2);
}
~~~

## 正当性と計算量

残っている最小希望と最小部屋を比較する。部屋が小さすぎれば他の希望にも届かない。希望が小さすぎれば他の部屋にも届かない。許容範囲内ならこの二つを組にしてよい。別々に組まれていた二組を交換しても、残り二つの差は許容範囲に収まる。

希望数 $N$・部屋数 $M$ に対し時間 $O(N\log(N+2)+M\log(M+2))$、空間 $O(N+M)$。
