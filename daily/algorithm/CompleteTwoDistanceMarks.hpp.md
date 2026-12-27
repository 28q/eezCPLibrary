---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_12.cpp
    title: tests/multiset_expansion_12.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_12_samples.cpp
    title: tests/multiset_expansion_12_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CompleteTwoDistanceMarks.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CompleteTwoDistanceMarks.hpp
  bundledCode: "#line 2 \"daily/algorithm/CompleteTwoDistanceMarks.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/CompleteTwoDistanceMarks.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <map>\n#include <numeric>\n#include <optional>\n#include\
    \ <set>\n#include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\ninline std::vector<std::uint32_t> complete_two_distance_marks(std::span<const\
    \ std::uint32_t> marks,std::uint32_t l,std::uint32_t dx,std::uint32_t dy){\n \
    \   using U=std::uint64_t;if(!dx||!dy||dx>l||dy>l)throw std::invalid_argument(\"\
    distances in 1..length\");std::set<std::uint32_t> old(marks.begin(),marks.end());\n\
    \    if(!old.contains(0)||!old.contains(l)||*old.rbegin()>l)throw std::invalid_argument(\"\
    both endpoints in bounded marks\");\n    auto partner=[&](std::uint32_t p,std::uint32_t\
    \ d){return (p>=d&&old.contains(p-d))||(U(p)+d<=l&&old.contains(p+d));};bool x=false,y=false;for(auto\
    \ p:old){x|=partner(p,dx);y|=partner(p,dy);}\n    if(x&&y)return {};\n    if(!x&&y)return\
    \ {dx};\n    if(x&&!y)return {dy};\n    for(auto p:old){if(p>=dx&&partner(p-dx,dy))return\
    \ {p-dx};if(U(p)+dx<=l&&partner(p+dx,dy))return {p+dx};}\n    return {dx,dy};\n\
    }\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CompleteTwoDistanceMarks.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CompleteTwoDistanceMarks.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <map>\n#include <numeric>\n#include <optional>\n#include\
    \ <set>\n#include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\ninline std::vector<std::uint32_t> complete_two_distance_marks(std::span<const\
    \ std::uint32_t> marks,std::uint32_t l,std::uint32_t dx,std::uint32_t dy){\n \
    \   using U=std::uint64_t;if(!dx||!dy||dx>l||dy>l)throw std::invalid_argument(\"\
    distances in 1..length\");std::set<std::uint32_t> old(marks.begin(),marks.end());\n\
    \    if(!old.contains(0)||!old.contains(l)||*old.rbegin()>l)throw std::invalid_argument(\"\
    both endpoints in bounded marks\");\n    auto partner=[&](std::uint32_t p,std::uint32_t\
    \ d){return (p>=d&&old.contains(p-d))||(U(p)+d<=l&&old.contains(p+d));};bool x=false,y=false;for(auto\
    \ p:old){x|=partner(p,dx);y|=partner(p,dy);}\n    if(x&&y)return {};\n    if(!x&&y)return\
    \ {dx};\n    if(x&&!y)return {dy};\n    for(auto p:old){if(p>=dx&&partner(p-dx,dy))return\
    \ {p-dx};if(U(p)+dx<=l&&partner(p+dx,dy))return {p+dx};}\n    return {dx,dy};\n\
    }\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/CompleteTwoDistanceMarks.hpp
  requiredBy:
  - tests/multiset_expansion_12_samples.cpp
  - tests/multiset_expansion_12.cpp
  timestamp: '2026-12-27 03:17:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CompleteTwoDistanceMarks.hpp
layout: document
title: "\u5B9A\u898F\u306B\u4E8C\u7A2E\u985E\u306E\u6E2C\u308C\u308B\u8DDD\u96E2\u3092\
  \u6700\u5C11\u306E\u5370\u3067\u8FFD\u52A0\u3059\u308B"
---

整数定規 $[0,L]$ に両端を含む印がある。二つの指定距離それぞれについて、その距離だけ離れた印の対が存在するように印を足す。 追加印が最少となる位置の列を返す。

## API

`complete_two_distance_marks(marks,l,dx,dy)`。両距離は1..L、元の印は0..Lで両端必須、重複可。空の解は既に両距離が測れることを示す。

~~~cpp
#include "daily/algorithm/CompleteTwoDistanceMarks.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>a{0,10}; auto r=complete_two_distance_marks(a,10,3,7); assert(r.size()==1 && (r[0]==3 || r[0]==7));
}
~~~

## 正当性と計算量

一距離 $d$ だけ足りないなら、両端の0が既存なので位置 $d$ に印を足せば足りる。両方足りず一個の新しい印で達成するには、それぞれの対に同じ新規印が属する必要がある。そこで既存値の $\pm d_x$ を列挙して $d_y$ の相手があるか調べる。見つからなければ $d_x,d_y$ 二印が最適。

相異なる印数 $D$ に対して時間 $O(N\log(D+2))$、空間 $O(D)$。
