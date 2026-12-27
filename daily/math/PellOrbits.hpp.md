---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/pell_orbits.cpp
    title: tests/pell_orbits.cpp
  - icon: ':warning:'
    path: verify/custom/pell_orbits.cpp
    title: verify/custom/pell_orbits.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/math/PellOrbits.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/math/PellOrbits.hpp
  bundledCode: "#line 2 \"daily/math/PellOrbits.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/PellOrbits.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <optional>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\n// The order Z[sqrt(D)], not necessarily the maximal quadratic order.\n\
    template<class Int>\nclass PellOrbits {\npublic:\n    struct Pair { Int x,y; };\n\
    private:\n    using U=std::uint64_t;\n    U d_;\n    Pair epsilon_{1,0};\n   \
    \ std::optional<Pair> negative_;\n\n    static U sqrt_word(U d){\n        U l=0,r=U(1)<<32;\n\
    \        while(r-l>1){\n            const U m=l+(r-l)/2;\n            if(m<=d/m)l=m;else\
    \ r=m;\n        }\n        return l;\n    }\n    static Int sqrt_int(const Int&\
    \ z){\n        if(z<=1)return z;\n        std::size_t l=0,r=1;\n        while((z>>r)!=0){\n\
    \            if(r>std::numeric_limits<std::size_t>::max()/2)\n               \
    \ throw std::length_error(\"Pell square-root bit length\");\n            r*=2;\n\
    \        }\n        while(r-l>1){\n            const auto m=l+(r-l)/2;\n     \
    \       if((z>>m)==0)r=m;else l=m;\n        }\n        Int s=Int(1)<<(r/2+r%2);\n\
    \        for(;;){\n            Int t=(s+z/s)/2;\n            if(t>=s)return s;\n\
    \            s=std::move(t);\n        }\n    }\n    static int cmp_zero(const\
    \ Int& a){return (a>0)-(a<0);}\n\npublic:\n    explicit PellOrbits(U d,std::size_t\
    \ period_budget=100'000,std::size_t unit_bits=65'536):d_(d) {\n        const U\
    \ a0=sqrt_word(d);\n        if(a0*a0==d)throw std::invalid_argument(\"Pell radicand\
    \ must be positive and nonsquare\");\n        if(!unit_bits || !period_budget)throw\
    \ std::length_error(\"Pell unit budget exhausted\");\n        const Int limit=Int(1)<<unit_bits;\n\
    \        U m=0,den=1,a=a0;\n        Pair p{0,1},q{1,0};\n        for(std::size_t\
    \ i=0;i<period_budget;++i){\n            Pair next{a*q.x+p.x,a*q.y+p.y};\n   \
    \         if(next.x>=limit || next.y>=limit)throw std::length_error(\"Pell unit\
    \ bit budget exceeded\");\n            p=std::move(q);q=std::move(next);\n   \
    \         // m' is at most floor(sqrt(D)); widen the transient product.\n    \
    \        m=U(__uint128_t(den)*a-m);\n            den=(d_-m*m)/den;\n         \
    \   a=(a0+m)/den;\n            if(a==2*a0){\n                if((i&1)==0){\n \
    \                   epsilon_=multiply(q,q);\n                    if(epsilon_.x>=limit\
    \ || epsilon_.y>=limit)\n                        throw std::length_error(\"Pell\
    \ unit bit budget exceeded\");\n                    negative_=std::move(q);\n\
    \                }else epsilon_=std::move(q);\n                return;\n     \
    \       }\n        }\n        throw std::length_error(\"Pell continued fraction\
    \ period budget exceeded\");\n    }\n\n    U radicand() const {return d_;}\n \
    \   const Pair& positive_unit() const {return epsilon_;}\n    const std::optional<Pair>&\
    \ negative_unit() const {return negative_;}\n    Pair conjugate(const Pair& a)\
    \ const {return {a.x,-a.y};}\n    Pair multiply(const Pair& a,const Pair& b) const\
    \ {\n        return {a.x*b.x+(a.y*b.y)*d_,a.x*b.y+a.y*b.x};\n    }\n    Int norm(const\
    \ Pair& a) const {return a.x*a.x-(a.y*a.y)*d_;}\n    int sign(const Pair& a) const\
    \ {\n        const int x=cmp_zero(a.x),y=cmp_zero(a.y);\n        if(!x)return\
    \ y;\n        if(!y || x==y)return x;\n        return x*cmp_zero(norm(a));\n \
    \   }\n\n    // One positive embedding per orbit under multiplication by epsilon^k,\
    \ k in Z.\n    std::vector<Pair> representatives(const Int& n,U trial_budget)\
    \ const {\n        if(n==0)return {{0,0}};\n        const Int q=n<0?-n:n;\n  \
    \      if(!trial_budget)throw std::length_error(\"Pell orbit trial budget exceeded\"\
    );\n        const Int cap=(trial_budget-1)/2+1, radius2=2*q*epsilon_.x;\n    \
    \    if(radius2>=cap*cap*d_)throw std::length_error(\"Pell orbit trial budget\
    \ exceeded\");\n        const Int limit=sqrt_int(radius2/d_);\n        const Pair\
    \ upper=multiply(epsilon_,epsilon_);\n        const auto in_band=[&](const Pair&\
    \ a){\n            if(sign(a)<=0)return false;\n            const Pair z=multiply(epsilon_,multiply(a,a));\n\
    \            return sign({z.x-q,z.y})>=0 && sign({z.x-q*upper.x,z.y-q*upper.y})<0;\n\
    \        };\n        std::vector<Pair> out;\n        for(Int y=-limit;y<=limit;++y){\n\
    \            const Int square=n+(y*y)*d_;\n            if(square<0)continue;\n\
    \            const Int x=sqrt_int(square);\n            if(x*x!=square)continue;\n\
    \            if(in_band({x,y}))out.push_back({x,y});\n            if(x!=0 && in_band({-x,y}))out.push_back({-x,y});\n\
    \        }\n        return out;\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/PellOrbits.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/math/PellOrbits.hpp.html\n#include\
    \ <cstddef>\n#include <cstdint>\n#include <limits>\n#include <optional>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\
    \n// The order Z[sqrt(D)], not necessarily the maximal quadratic order.\ntemplate<class\
    \ Int>\nclass PellOrbits {\npublic:\n    struct Pair { Int x,y; };\nprivate:\n\
    \    using U=std::uint64_t;\n    U d_;\n    Pair epsilon_{1,0};\n    std::optional<Pair>\
    \ negative_;\n\n    static U sqrt_word(U d){\n        U l=0,r=U(1)<<32;\n    \
    \    while(r-l>1){\n            const U m=l+(r-l)/2;\n            if(m<=d/m)l=m;else\
    \ r=m;\n        }\n        return l;\n    }\n    static Int sqrt_int(const Int&\
    \ z){\n        if(z<=1)return z;\n        std::size_t l=0,r=1;\n        while((z>>r)!=0){\n\
    \            if(r>std::numeric_limits<std::size_t>::max()/2)\n               \
    \ throw std::length_error(\"Pell square-root bit length\");\n            r*=2;\n\
    \        }\n        while(r-l>1){\n            const auto m=l+(r-l)/2;\n     \
    \       if((z>>m)==0)r=m;else l=m;\n        }\n        Int s=Int(1)<<(r/2+r%2);\n\
    \        for(;;){\n            Int t=(s+z/s)/2;\n            if(t>=s)return s;\n\
    \            s=std::move(t);\n        }\n    }\n    static int cmp_zero(const\
    \ Int& a){return (a>0)-(a<0);}\n\npublic:\n    explicit PellOrbits(U d,std::size_t\
    \ period_budget=100'000,std::size_t unit_bits=65'536):d_(d) {\n        const U\
    \ a0=sqrt_word(d);\n        if(a0*a0==d)throw std::invalid_argument(\"Pell radicand\
    \ must be positive and nonsquare\");\n        if(!unit_bits || !period_budget)throw\
    \ std::length_error(\"Pell unit budget exhausted\");\n        const Int limit=Int(1)<<unit_bits;\n\
    \        U m=0,den=1,a=a0;\n        Pair p{0,1},q{1,0};\n        for(std::size_t\
    \ i=0;i<period_budget;++i){\n            Pair next{a*q.x+p.x,a*q.y+p.y};\n   \
    \         if(next.x>=limit || next.y>=limit)throw std::length_error(\"Pell unit\
    \ bit budget exceeded\");\n            p=std::move(q);q=std::move(next);\n   \
    \         // m' is at most floor(sqrt(D)); widen the transient product.\n    \
    \        m=U(__uint128_t(den)*a-m);\n            den=(d_-m*m)/den;\n         \
    \   a=(a0+m)/den;\n            if(a==2*a0){\n                if((i&1)==0){\n \
    \                   epsilon_=multiply(q,q);\n                    if(epsilon_.x>=limit\
    \ || epsilon_.y>=limit)\n                        throw std::length_error(\"Pell\
    \ unit bit budget exceeded\");\n                    negative_=std::move(q);\n\
    \                }else epsilon_=std::move(q);\n                return;\n     \
    \       }\n        }\n        throw std::length_error(\"Pell continued fraction\
    \ period budget exceeded\");\n    }\n\n    U radicand() const {return d_;}\n \
    \   const Pair& positive_unit() const {return epsilon_;}\n    const std::optional<Pair>&\
    \ negative_unit() const {return negative_;}\n    Pair conjugate(const Pair& a)\
    \ const {return {a.x,-a.y};}\n    Pair multiply(const Pair& a,const Pair& b) const\
    \ {\n        return {a.x*b.x+(a.y*b.y)*d_,a.x*b.y+a.y*b.x};\n    }\n    Int norm(const\
    \ Pair& a) const {return a.x*a.x-(a.y*a.y)*d_;}\n    int sign(const Pair& a) const\
    \ {\n        const int x=cmp_zero(a.x),y=cmp_zero(a.y);\n        if(!x)return\
    \ y;\n        if(!y || x==y)return x;\n        return x*cmp_zero(norm(a));\n \
    \   }\n\n    // One positive embedding per orbit under multiplication by epsilon^k,\
    \ k in Z.\n    std::vector<Pair> representatives(const Int& n,U trial_budget)\
    \ const {\n        if(n==0)return {{0,0}};\n        const Int q=n<0?-n:n;\n  \
    \      if(!trial_budget)throw std::length_error(\"Pell orbit trial budget exceeded\"\
    );\n        const Int cap=(trial_budget-1)/2+1, radius2=2*q*epsilon_.x;\n    \
    \    if(radius2>=cap*cap*d_)throw std::length_error(\"Pell orbit trial budget\
    \ exceeded\");\n        const Int limit=sqrt_int(radius2/d_);\n        const Pair\
    \ upper=multiply(epsilon_,epsilon_);\n        const auto in_band=[&](const Pair&\
    \ a){\n            if(sign(a)<=0)return false;\n            const Pair z=multiply(epsilon_,multiply(a,a));\n\
    \            return sign({z.x-q,z.y})>=0 && sign({z.x-q*upper.x,z.y-q*upper.y})<0;\n\
    \        };\n        std::vector<Pair> out;\n        for(Int y=-limit;y<=limit;++y){\n\
    \            const Int square=n+(y*y)*d_;\n            if(square<0)continue;\n\
    \            const Int x=sqrt_int(square);\n            if(x*x!=square)continue;\n\
    \            if(in_band({x,y}))out.push_back({x,y});\n            if(x!=0 && in_band({-x,y}))out.push_back({-x,y});\n\
    \        }\n        return out;\n    }\n};\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/math/PellOrbits.hpp
  requiredBy:
  - tests/pell_orbits.cpp
  - verify/custom/pell_orbits.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/math/PellOrbits.hpp
layout: document
title: "Pell \u65B9\u7A0B\u5F0F\u306E\u5358\u6570\u3068\u8ECC\u9053"
---

## 問題

平方数でない正整数 $D$ と整数 $N$ に対して、$x^2-Dy^2=N$ の整数解を基本単数で移り合う軌道に分け、各軌道の代表元を求める。
二次整環 $\mathbb Z[\sqrt D]$ を扱い、半整数係数を含む整数環全体の単数は求めない。

## API

- `PellOrbits<Int>(D, period_budget=100000, unit_bits=65536)`：
  D は符号なし64ビット、正の非平方数です。$D=0$ や平方数なら `std::invalid_argument`。連分数で基本単数を求めます。
  周期や単数のビット長が予算を超えるか、どちらかの予算が0なら `std::length_error`。
  Int は十分な精度の符号付き整数型（例: `boost::multiprecision::cpp_int`）。
- `Pair{x,y}` は x+y√D。 `norm(a)`、`sign(a)`、`multiply(a,b)`、
  `conjugate(a)` が使えます。`positive_unit()` は最小の 1 より大きいノルム+1単数、
  `negative_unit()` はノルム−1で 1 より大きい最小単数（存在しなければ `nullopt`）。
- `representatives(N,trial_budget)`：基本単数 ε の整数乗で移り合う各軌道から、
  正の実埋め込みの代表を1つ返します。負の解は符号を反転して得られます。
  $N=0$ なら試行上限 $0$ でも $(0,0)$ のみ返す。$N\ne0$ なら候補の $y$ の範囲が試行上限を超える場合に `std::length_error`。
  代表なしの空配列と、試行上限超過は異なります。

非零の代表 $\alpha>0$ は $|N|\le\varepsilon\alpha^2<|N|\varepsilon^2$ に入るように選ぶ。
候補範囲内の整数 y を走査するため、N や基本単数が大きい場合にも高速とは限りません。
計算は整数平方根と符号比較だけで行い、浮動小数点は使いません。

## 計算量

√D の連分数の周期を P とすると構築は O(P) 段です。
`representatives` は候補の y が T 個なら O(T) 回の整数平方根と O(T) 回の四則演算・比較を行います。
各演算の費用は整数のビット長に依存します。

```cpp
#include <cassert>
#include <boost/multiprecision/cpp_int.hpp>
#include "daily/math/PellOrbits.hpp"
int main() {
    using Z=boost::multiprecision::cpp_int;
    const eez::daily::PellOrbits<Z> pell(2);
    assert(pell.positive_unit().x==3 && pell.negative_unit()->x==1);
    const auto roots=pell.representatives(-1,10);
    assert(roots.size()==1 && pell.norm(roots[0])==-1);
}
```
