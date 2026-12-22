---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_lp_and_euclid.cpp
    title: tests/daily_lp_and_euclid.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/math/EisensteinEuclid.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/math/EisensteinEuclid.hpp
  bundledCode: "#line 2 \"daily/math/EisensteinEuclid.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/EisensteinEuclid.hpp.html\n\
    #include <stdexcept>\n#include <utility>\n\nnamespace eez::daily {\n// omega satisfies\
    \ omega^2 + omega + 1 = 0. Z must hold all exact intermediates.\ntemplate<class\
    \ Z>\nstruct EisensteinInteger {\n    Z a{},b{};\n    friend bool operator==(const\
    \ EisensteinInteger&,const EisensteinInteger&)=default;\n    friend EisensteinInteger\
    \ operator+(const EisensteinInteger& x,const EisensteinInteger& y) {\n       \
    \ return {x.a+y.a,x.b+y.b};\n    }\n    friend EisensteinInteger operator-(const\
    \ EisensteinInteger& x,const EisensteinInteger& y) {\n        return {x.a-y.a,x.b-y.b};\n\
    \    }\n    friend EisensteinInteger operator*(const EisensteinInteger& x,const\
    \ EisensteinInteger& y) {\n        return {x.a*y.a-x.b*y.b,x.a*y.b+x.b*y.a-x.b*y.b};\n\
    \    }\n    EisensteinInteger conjugate() const { return {a-b,-b}; }\n    Z norm()\
    \ const { return a*a-a*b+b*b; }\n};\n\ntemplate<class Z>\nstd::pair<EisensteinInteger<Z>,EisensteinInteger<Z>>\
    \ eisenstein_divmod(\n    const EisensteinInteger<Z>& x,const EisensteinInteger<Z>&\
    \ y) {\n    using E=EisensteinInteger<Z>;\n    const Z den=y.norm();\n    if(den==Z{0})\
    \ throw std::domain_error(\"Eisenstein division by zero\");\n    const auto xy=x*y.conjugate();\n\
    \    const auto floor=[&](const Z& u) {\n        Z q=u/den;\n        if(u%den<Z{0})\
    \ q=q-Z{1};\n        return q;\n    };\n    const auto a=floor(xy.a),b=floor(xy.b);\n\
    \    E q{a,b},r=x-q*y;\n    Z best=r.norm();\n    for(int i=0;i<=1;++i) for(int\
    \ j=0;j<=1;++j) if(i||j) {\n        const E s{a+Z{i},b+Z{j}};\n        const auto\
    \ t=x-s*y;\n        const Z norm=t.norm();\n        if(norm<best) { q=s;r=t;best=norm;\
    \ }\n    }\n    return {q,r};\n}\n\ntemplate<class Z>\nstruct EisensteinBezout\
    \ { EisensteinInteger<Z> gcd,u,v; };\n\ntemplate<class Z>\nEisensteinBezout<Z>\
    \ eisenstein_extended_gcd(EisensteinInteger<Z> x,EisensteinInteger<Z> y) {\n \
    \   using E=EisensteinInteger<Z>;\n    const E zero{},one{Z{1},Z{0}},unit{Z{1},Z{1}};\n\
    \    E u=one,v=zero,s=zero,t=one;\n    while(y!=zero) {\n        auto [q,r]=eisenstein_divmod(x,y);\n\
    \        if(r==zero) { x=y;u=s;v=t;break; }\n        x=y;y=r;\n        const auto\
    \ next_u=u-q*s,next_v=v-q*t;\n        u=s;s=next_u;v=t;t=next_v;\n    }\n    E\
    \ factor=one,best=x,rot=one;\n    for(int i=1;i<6;++i) {\n        rot=rot*unit;\n\
    \        const E candidate=rot*x;\n        if(candidate.a>best.a || (candidate.a==best.a\
    \ && candidate.b>best.b)) {\n            factor=rot;best=candidate;\n        }\n\
    \    }\n    return {best,u*factor,v*factor};\n}\n\ntemplate<class Z>\nEisensteinInteger<Z>\
    \ eisenstein_gcd(EisensteinInteger<Z> x,EisensteinInteger<Z> y) {\n    return\
    \ eisenstein_extended_gcd(x,y).gcd;\n}\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/EisensteinEuclid.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/math/EisensteinEuclid.hpp.html\n#include\
    \ <stdexcept>\n#include <utility>\n\nnamespace eez::daily {\n// omega satisfies\
    \ omega^2 + omega + 1 = 0. Z must hold all exact intermediates.\ntemplate<class\
    \ Z>\nstruct EisensteinInteger {\n    Z a{},b{};\n    friend bool operator==(const\
    \ EisensteinInteger&,const EisensteinInteger&)=default;\n    friend EisensteinInteger\
    \ operator+(const EisensteinInteger& x,const EisensteinInteger& y) {\n       \
    \ return {x.a+y.a,x.b+y.b};\n    }\n    friend EisensteinInteger operator-(const\
    \ EisensteinInteger& x,const EisensteinInteger& y) {\n        return {x.a-y.a,x.b-y.b};\n\
    \    }\n    friend EisensteinInteger operator*(const EisensteinInteger& x,const\
    \ EisensteinInteger& y) {\n        return {x.a*y.a-x.b*y.b,x.a*y.b+x.b*y.a-x.b*y.b};\n\
    \    }\n    EisensteinInteger conjugate() const { return {a-b,-b}; }\n    Z norm()\
    \ const { return a*a-a*b+b*b; }\n};\n\ntemplate<class Z>\nstd::pair<EisensteinInteger<Z>,EisensteinInteger<Z>>\
    \ eisenstein_divmod(\n    const EisensteinInteger<Z>& x,const EisensteinInteger<Z>&\
    \ y) {\n    using E=EisensteinInteger<Z>;\n    const Z den=y.norm();\n    if(den==Z{0})\
    \ throw std::domain_error(\"Eisenstein division by zero\");\n    const auto xy=x*y.conjugate();\n\
    \    const auto floor=[&](const Z& u) {\n        Z q=u/den;\n        if(u%den<Z{0})\
    \ q=q-Z{1};\n        return q;\n    };\n    const auto a=floor(xy.a),b=floor(xy.b);\n\
    \    E q{a,b},r=x-q*y;\n    Z best=r.norm();\n    for(int i=0;i<=1;++i) for(int\
    \ j=0;j<=1;++j) if(i||j) {\n        const E s{a+Z{i},b+Z{j}};\n        const auto\
    \ t=x-s*y;\n        const Z norm=t.norm();\n        if(norm<best) { q=s;r=t;best=norm;\
    \ }\n    }\n    return {q,r};\n}\n\ntemplate<class Z>\nstruct EisensteinBezout\
    \ { EisensteinInteger<Z> gcd,u,v; };\n\ntemplate<class Z>\nEisensteinBezout<Z>\
    \ eisenstein_extended_gcd(EisensteinInteger<Z> x,EisensteinInteger<Z> y) {\n \
    \   using E=EisensteinInteger<Z>;\n    const E zero{},one{Z{1},Z{0}},unit{Z{1},Z{1}};\n\
    \    E u=one,v=zero,s=zero,t=one;\n    while(y!=zero) {\n        auto [q,r]=eisenstein_divmod(x,y);\n\
    \        if(r==zero) { x=y;u=s;v=t;break; }\n        x=y;y=r;\n        const auto\
    \ next_u=u-q*s,next_v=v-q*t;\n        u=s;s=next_u;v=t;t=next_v;\n    }\n    E\
    \ factor=one,best=x,rot=one;\n    for(int i=1;i<6;++i) {\n        rot=rot*unit;\n\
    \        const E candidate=rot*x;\n        if(candidate.a>best.a || (candidate.a==best.a\
    \ && candidate.b>best.b)) {\n            factor=rot;best=candidate;\n        }\n\
    \    }\n    return {best,u*factor,v*factor};\n}\n\ntemplate<class Z>\nEisensteinInteger<Z>\
    \ eisenstein_gcd(EisensteinInteger<Z> x,EisensteinInteger<Z> y) {\n    return\
    \ eisenstein_extended_gcd(x,y).gcd;\n}\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/math/EisensteinEuclid.hpp
  requiredBy:
  - tests/daily_lp_and_euclid.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/math/EisensteinEuclid.hpp
layout: document
title: "Eisenstein \u6574\u6570\u306E Euclid \u4E92\u9664\u6CD5"
---

## 問題

二つの Eisenstein 整数 $$a+b\omega$$ が与えられる。余り付き除算、最大公約数、Bézout 係数を求める。

## API

`EisensteinInteger<Z>, eisenstein_divmod, eisenstein_gcd, eisenstein_extended_gcd`

$$\omega^2+\omega+1=0$$。`EisensteinInteger<Z>{a,b}` は $$a+b\omega$$ を表す。`norm()` は $$a^2-ab+b^2$$、`conjugate()` の座標は $$(a-b,-b)$$。
`eisenstein_divmod(x,y)` は $$x=qy+r$$ を満たす $$(q,r)$$ を返す。$$x/y$$ の2座標の床・天井の組を調べ、ノルムが最小の余りを選ぶ。同点でも一組だけ返す。$$y=0$$ は `std::domain_error`。
拡張版は $$g=xu+yv$$ を満たす `gcd,u,v`。最大公約数は6個の単元倍のうち座標対が辞書順最大のものに統一する。両入力が0なら最大公約数も0。`eisenstein_gcd` は内部で拡張版を呼び出すため、係数が不要でも中間値の条件は同じ。
$$Q$$ は入力ノルムの最大値。型 Z は負数と正確な整数算術をサポートし、ノルム、積、Bézout 係数などすべての中間値を収める必要がある。固定幅型でのあふれは検査しない。

## 計算量

両座標を最も近い整数に丸めた候補だけでも $$N(r)\le3N(y)/4$$ となるため、最良候補のノルムも同じ上界を満たす。余り付き除算は定数回、互除法は $$Q\ge2$$ で $$O(\log Q)$$ 回の整数算術。追加領域は定数個の整数（多倍長型のビット計算量は別）。

## 使用例

~~~cpp
#include "daily/math/EisensteinEuclid.hpp"
#include <cassert>
#include <cmath>
#include <vector>
int main() {
    using E=eez::daily::EisensteinInteger<long long>;
    const E a{4,2},b{2,1};
    const auto g=eez::daily::eisenstein_extended_gcd(a,b);
    assert(g.gcd==a*g.u+b*g.v && g.gcd.norm()==3);
}
~~~
