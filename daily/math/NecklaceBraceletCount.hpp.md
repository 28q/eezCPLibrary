---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_banded_and_counting.cpp
    title: tests/daily_banded_and_counting.cpp
  - icon: ':warning:'
    path: tests/daily_weighted_cycle_orbits.cpp
    title: tests/daily_weighted_cycle_orbits.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/math/NecklaceBraceletCount.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/math/NecklaceBraceletCount.hpp
  bundledCode: "#line 2 \"daily/math/NecklaceBraceletCount.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/NecklaceBraceletCount.hpp.html\n\
    #include <cstdint>\n#include <limits>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\ntemplate<class C>\nstruct NecklaceBraceletCounts\
    \ {\n    C rotation_orbits, dihedral_orbits;\n};\n\n// Divide must divide the\
    \ exact Burnside numerator by the supplied group order.\n// For modular counts,\
    \ use an invertible group order or retain a multiple of it in the modulus.\ntemplate<class\
    \ C,class Divide>\nNecklaceBraceletCounts<C> necklace_bracelet_count(std::uint64_t\
    \ n,C colors,Divide divide) {\n    using U=std::uint64_t;\n    if(!n) return {C{1},C{1}};\n\
    \    if(n>std::numeric_limits<U>::max()/2) throw std::length_error(\"dihedral\
    \ order overflows\");\n    const auto power=[&colors](U e){\n        C a=colors,r{1};\n\
    \        while(e) {\n            if(e&1) r=r*a;\n            e>>=1;\n        \
    \    if(e) a=a*a;\n        }\n        return r;\n    };\n    std::vector<std::pair<U,U>>\
    \ div{{1,1}}; // divisor and its totient\n    const auto add_prime=[&div](U p,U&\
    \ rem) {\n        const auto base=div.size();\n        U q=1,phi=1;\n        do\
    \ {\n            rem/=p;\n            phi*=q==1?p-1:p;\n            q*=p;\n  \
    \          for(std::size_t i=0;i<base;++i)\n                div.push_back({div[i].first*q,div[i].second*phi});\n\
    \        } while(rem%p==0);\n    };\n    auto rem=n;\n    if(rem%2==0) add_prime(2,rem);\n\
    \    for(U p=3;p<=rem/p;p+=2) if(rem%p==0) add_prime(p,rem);\n    if(rem>1) add_prime(rem,rem);\n\
    \    C rot{0};\n    for(const auto& [d,phi]:div) rot=rot+static_cast<C>(phi)*power(n/d);\n\
    \    C refl = n%2 ? static_cast<C>(n)*power(n/2+1)\n                  : static_cast<C>(n/2)*(power(n/2)+power(n/2+1));\n\
    \    return {divide(rot,n),divide(rot+refl,2*n)};\n}\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/NecklaceBraceletCount.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/math/NecklaceBraceletCount.hpp.html\n\
    #include <cstdint>\n#include <limits>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\ntemplate<class C>\nstruct NecklaceBraceletCounts\
    \ {\n    C rotation_orbits, dihedral_orbits;\n};\n\n// Divide must divide the\
    \ exact Burnside numerator by the supplied group order.\n// For modular counts,\
    \ use an invertible group order or retain a multiple of it in the modulus.\ntemplate<class\
    \ C,class Divide>\nNecklaceBraceletCounts<C> necklace_bracelet_count(std::uint64_t\
    \ n,C colors,Divide divide) {\n    using U=std::uint64_t;\n    if(!n) return {C{1},C{1}};\n\
    \    if(n>std::numeric_limits<U>::max()/2) throw std::length_error(\"dihedral\
    \ order overflows\");\n    const auto power=[&colors](U e){\n        C a=colors,r{1};\n\
    \        while(e) {\n            if(e&1) r=r*a;\n            e>>=1;\n        \
    \    if(e) a=a*a;\n        }\n        return r;\n    };\n    std::vector<std::pair<U,U>>\
    \ div{{1,1}}; // divisor and its totient\n    const auto add_prime=[&div](U p,U&\
    \ rem) {\n        const auto base=div.size();\n        U q=1,phi=1;\n        do\
    \ {\n            rem/=p;\n            phi*=q==1?p-1:p;\n            q*=p;\n  \
    \          for(std::size_t i=0;i<base;++i)\n                div.push_back({div[i].first*q,div[i].second*phi});\n\
    \        } while(rem%p==0);\n    };\n    auto rem=n;\n    if(rem%2==0) add_prime(2,rem);\n\
    \    for(U p=3;p<=rem/p;p+=2) if(rem%p==0) add_prime(p,rem);\n    if(rem>1) add_prime(rem,rem);\n\
    \    C rot{0};\n    for(const auto& [d,phi]:div) rot=rot+static_cast<C>(phi)*power(n/d);\n\
    \    C refl = n%2 ? static_cast<C>(n)*power(n/2+1)\n                  : static_cast<C>(n/2)*(power(n/2)+power(n/2+1));\n\
    \    return {divide(rot,n),divide(rot+refl,2*n)};\n}\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/math/NecklaceBraceletCount.hpp
  requiredBy:
  - tests/daily_weighted_cycle_orbits.cpp
  - tests/daily_banded_and_counting.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/math/NecklaceBraceletCount.hpp
layout: document
title: "\u56DE\u8EE2\u30FB\u53CD\u8EE2\u3092\u540C\u4E00\u8996\u3057\u305F\u74B0\u72B6\
  \u5F69\u8272\u6570"
---

## 問題

長さ \(n\) の円環と \(c\) 色が与えられる。回転だけ、または回転と反転を同一視した彩色の個数を求める。

## API

`necklace_bracelet_count(n,colors,divide)`

戻り値 `rotation_orbits` と `dihedral_orbits` はそれぞれ回転、回転と反転の同値類数。
$n$ は `uint64_t`。$n=0$ の結果はいずれも1で、`divide` は呼ばない。$2n$ が `uint64_t` に収まらなければ `std::length_error`。
`divide(sum,order)` には、順に Burnside の**分子・分母**を渡す。分母は回転で $n$、回転・反転で $2n$。整数型では正確な除算を使い、中間積や和をオーバーフローさせない。
法 $m$ で分母が可逆なら逆元を掛ける。可逆でない場合、法 $m$ の剰余だけから商は一般には求まらない。
たとえば分子を $2nm$ を法として保持すれば、その非負剰余を分母で整数除算した値から最終結果を法 $m$ で求められる。\(\tau(n)\) は約数の個数。

## 計算量

$n\ge2$ で時間 $O(\sqrt n+\tau(n)\log n)$、領域 $O(\tau(n))$。$n=1$ は定数。

## 使用例

~~~cpp
#include "daily/math/NecklaceBraceletCount.hpp"
#include <cassert>
int main() {
    const auto b=eez::daily::necklace_bracelet_count(6,2ULL,[](auto a,auto d) { return a/d; });
    assert(b.rotation_orbits==14 && b.dihedral_orbits==13);
}
~~~
