---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: daily/geometry/ConvexSurdLatticeIndex.hpp
    title: "\u4E8C\u6B21\u4F53\uFF08\u6709\u7406\u6570\u30FB\u4E8C\u6B21\u7121\u7406\
      \u6570\uFF09\u5EA7\u6A19\u306E\u51F8\u591A\u89D2\u5F62\u5185\u683C\u5B50\u70B9\
      \u6570\u30FB\u5EA7\u6A19\u548C\u30FB\u9806\u4F4D"
  - icon: ':warning:'
    path: tests/convex_surd_lattice_index.cpp
    title: tests/convex_surd_lattice_index.cpp
  - icon: ':warning:'
    path: tests/quadratic_surd_floor_moments.cpp
    title: tests/quadratic_surd_floor_moments.cpp
  - icon: ':warning:'
    path: verify/custom/convex_surd_lattice_index.cpp
    title: verify/custom/convex_surd_lattice_index.cpp
  - icon: ':warning:'
    path: verify/custom/quadratic_surd_floor_moments.cpp
    title: verify/custom/quadratic_surd_floor_moments.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/math/QuadraticSurdFloorMoments.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/math/QuadraticSurdFloorMoments.hpp
  bundledCode: "#line 2 \"daily/math/QuadraticSurdFloorMoments.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/QuadraticSurdFloorMoments.hpp.html\n\
    // Exact non-modular floor moments over Q(sqrt(D)) with caller-chosen integer\
    \ storage.\n\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n#include\
    \ <stdexcept>\n#include <utility>\n\nnamespace eez::daily {\n\ntemplate<class\
    \ Int>\nclass QuadraticSurdFloorMoments {\npublic:\n    struct Surd { Int a,b,c;\
    \ };\n    struct Result { Int sum,index_weighted,binomial,squares; };\n\n    explicit\
    \ QuadraticSurdFloorMoments(Int radicand) : d_(std::move(radicand)), root_(0)\
    \ {\n        if (d_<0) throw std::invalid_argument(\"negative quadratic radicand\"\
    );\n        root_=isqrt(d_);\n        rational_=root_*root_==d_;\n    }\n\n  \
    \  [[nodiscard]] Int floor(const Surd& x) const { return floor_normal(input(x));\
    \ }\n\n    [[nodiscard]] Result moments(std::uint64_t n,const Surd& alpha,const\
    \ Surd& beta) const {\n        const Surd a=input(alpha), b=input(beta);\n   \
    \     const Three t=recurse(n,a,b);\n        return {t.sum,t.weighted,t.binomial,2*t.binomial+t.sum};\n\
    \    }\n\nprivate:\n    struct Three { Int sum,weighted,binomial; };\n    Int\
    \ d_,root_;\n    bool rational_;\n\n    static Int gcd(Int a,Int b) {\n      \
    \  if (a<0) a=-a;\n        if (b<0) b=-b;\n        while (b!=0) {\n          \
    \  Int r=a%b;\n            a=std::move(b);\n            b=std::move(r);\n    \
    \    }\n        return a;\n    }\n\n    static Int isqrt(const Int& x) {\n   \
    \     if (x<2) return x;\n        // Locate the bit length with logarithmically\
    \ many exact shifts.\n        std::size_t lo=0,hi=1;\n        while ((x>>hi)!=0)\
    \ {\n            if (hi>std::numeric_limits<std::size_t>::max()/2)\n         \
    \       throw std::length_error(\"quadratic integer bit length\");\n         \
    \   hi*=2;\n        }\n        while (hi-lo>1) {\n            const auto m=lo+(hi-lo)/2;\n\
    \            if ((x>>m)!=0) lo=m;\n            else hi=m;\n        }\n       \
    \ Int r=Int(1)<<((hi/2)+(hi%2));\n        for (;;) {\n            Int s=(r+x/r)/2;\n\
    \            if (s>=r) return r;\n            r=std::move(s);\n        }\n   \
    \ }\n\n    Surd input(Surd x) const {\n        if (x.c<=0) throw std::invalid_argument(\"\
    nonpositive quadratic denominator\");\n        if (rational_) {\n            x.a+=x.b*root_;\n\
    \            x.b=0;\n        }\n        return reduce(std::move(x));\n    }\n\n\
    \    static Surd reduce(Surd x) {\n        if (x.c<0) { x.a=-x.a; x.b=-x.b; x.c=-x.c;\
    \ }\n        const Int div=gcd(gcd(x.a,x.b),x.c);\n        x.a/=div;\n       \
    \ x.b/=div;\n        x.c/=div;\n        return x;\n    }\n\n    Int floor_normal(const\
    \ Surd& x) const {\n        Int a=x.a;\n        if (x.b!=0) {\n            const\
    \ Int rad=x.b*x.b*d_, r=isqrt(rad);\n            if (x.b>0) a+=r;\n          \
    \  else {\n                a-=r;\n                if (r*r!=rad) --a;\n       \
    \     }\n        }\n        Int q=a/x.c;\n        if (a%x.c<0) --q;\n        return\
    \ q;\n    }\n\n    Surd inverse(const Surd& x) const {\n        if (x.b==0) return\
    \ reduce({x.c,0,x.a});\n        return reduce({x.c*x.a,-x.c*x.b,x.a*x.a-d_*x.b*x.b});\n\
    \    }\n\n    Surd product(const Surd& x,const Surd& y) const {\n        return\
    \ reduce({x.a*y.a+d_*x.b*y.b,x.a*y.b+x.b*y.a,x.c*y.c});\n    }\n\n    static Int\
    \ choose2(const Int& x) { return x*(x-1)/2; }\n\n    Three recurse(std::uint64_t\
    \ n,Surd a,Surd b) const {\n        if (!n) return {0,0,0};\n        const Int\
    \ A=floor_normal(a), B=floor_normal(b);\n        a.a-=A*a.c;\n        b.a-=B*b.c;\n\
    \        const Int nn=n, last=n-1;\n        const Int H=floor_normal({a.a*last*b.c+b.a*a.c,a.b*last*b.c+b.b*a.c,a.c*b.c});\n\
    \        const Int n2=choose2(nn);\n        Three y{0,0,0};\n        if (H!=0)\
    \ {\n            // z_j is the negative first index reaching layer H-j.\n    \
    \        const Surd inv=inverse(a);\n            b.a-=H*b.c;\n            const\
    \ Three z=recurse(static_cast<std::uint64_t>(H),inv,product(b,inv));\n       \
    \     y={nn*H+z.sum,H*n2-z.binomial-z.sum,nn*choose2(H)+(H-1)*z.sum-z.weighted};\n\
    \        }\n        if (A==0 && B==0) return y;\n        const Int n3=n2*(nn-2)/3;\n\
    \        return {\n            y.sum+A*n2+B*nn,\n            y.weighted+A*(2*n3+n2)+B*n2,\n\
    \            y.binomial+A*y.weighted+B*y.sum+A*A*n3+(choose2(A)+A*B)*n2+nn*choose2(B)\n\
    \        };\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/QuadraticSurdFloorMoments.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/math/QuadraticSurdFloorMoments.hpp.html\n\
    // Exact non-modular floor moments over Q(sqrt(D)) with caller-chosen integer\
    \ storage.\n\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n#include\
    \ <stdexcept>\n#include <utility>\n\nnamespace eez::daily {\n\ntemplate<class\
    \ Int>\nclass QuadraticSurdFloorMoments {\npublic:\n    struct Surd { Int a,b,c;\
    \ };\n    struct Result { Int sum,index_weighted,binomial,squares; };\n\n    explicit\
    \ QuadraticSurdFloorMoments(Int radicand) : d_(std::move(radicand)), root_(0)\
    \ {\n        if (d_<0) throw std::invalid_argument(\"negative quadratic radicand\"\
    );\n        root_=isqrt(d_);\n        rational_=root_*root_==d_;\n    }\n\n  \
    \  [[nodiscard]] Int floor(const Surd& x) const { return floor_normal(input(x));\
    \ }\n\n    [[nodiscard]] Result moments(std::uint64_t n,const Surd& alpha,const\
    \ Surd& beta) const {\n        const Surd a=input(alpha), b=input(beta);\n   \
    \     const Three t=recurse(n,a,b);\n        return {t.sum,t.weighted,t.binomial,2*t.binomial+t.sum};\n\
    \    }\n\nprivate:\n    struct Three { Int sum,weighted,binomial; };\n    Int\
    \ d_,root_;\n    bool rational_;\n\n    static Int gcd(Int a,Int b) {\n      \
    \  if (a<0) a=-a;\n        if (b<0) b=-b;\n        while (b!=0) {\n          \
    \  Int r=a%b;\n            a=std::move(b);\n            b=std::move(r);\n    \
    \    }\n        return a;\n    }\n\n    static Int isqrt(const Int& x) {\n   \
    \     if (x<2) return x;\n        // Locate the bit length with logarithmically\
    \ many exact shifts.\n        std::size_t lo=0,hi=1;\n        while ((x>>hi)!=0)\
    \ {\n            if (hi>std::numeric_limits<std::size_t>::max()/2)\n         \
    \       throw std::length_error(\"quadratic integer bit length\");\n         \
    \   hi*=2;\n        }\n        while (hi-lo>1) {\n            const auto m=lo+(hi-lo)/2;\n\
    \            if ((x>>m)!=0) lo=m;\n            else hi=m;\n        }\n       \
    \ Int r=Int(1)<<((hi/2)+(hi%2));\n        for (;;) {\n            Int s=(r+x/r)/2;\n\
    \            if (s>=r) return r;\n            r=std::move(s);\n        }\n   \
    \ }\n\n    Surd input(Surd x) const {\n        if (x.c<=0) throw std::invalid_argument(\"\
    nonpositive quadratic denominator\");\n        if (rational_) {\n            x.a+=x.b*root_;\n\
    \            x.b=0;\n        }\n        return reduce(std::move(x));\n    }\n\n\
    \    static Surd reduce(Surd x) {\n        if (x.c<0) { x.a=-x.a; x.b=-x.b; x.c=-x.c;\
    \ }\n        const Int div=gcd(gcd(x.a,x.b),x.c);\n        x.a/=div;\n       \
    \ x.b/=div;\n        x.c/=div;\n        return x;\n    }\n\n    Int floor_normal(const\
    \ Surd& x) const {\n        Int a=x.a;\n        if (x.b!=0) {\n            const\
    \ Int rad=x.b*x.b*d_, r=isqrt(rad);\n            if (x.b>0) a+=r;\n          \
    \  else {\n                a-=r;\n                if (r*r!=rad) --a;\n       \
    \     }\n        }\n        Int q=a/x.c;\n        if (a%x.c<0) --q;\n        return\
    \ q;\n    }\n\n    Surd inverse(const Surd& x) const {\n        if (x.b==0) return\
    \ reduce({x.c,0,x.a});\n        return reduce({x.c*x.a,-x.c*x.b,x.a*x.a-d_*x.b*x.b});\n\
    \    }\n\n    Surd product(const Surd& x,const Surd& y) const {\n        return\
    \ reduce({x.a*y.a+d_*x.b*y.b,x.a*y.b+x.b*y.a,x.c*y.c});\n    }\n\n    static Int\
    \ choose2(const Int& x) { return x*(x-1)/2; }\n\n    Three recurse(std::uint64_t\
    \ n,Surd a,Surd b) const {\n        if (!n) return {0,0,0};\n        const Int\
    \ A=floor_normal(a), B=floor_normal(b);\n        a.a-=A*a.c;\n        b.a-=B*b.c;\n\
    \        const Int nn=n, last=n-1;\n        const Int H=floor_normal({a.a*last*b.c+b.a*a.c,a.b*last*b.c+b.b*a.c,a.c*b.c});\n\
    \        const Int n2=choose2(nn);\n        Three y{0,0,0};\n        if (H!=0)\
    \ {\n            // z_j is the negative first index reaching layer H-j.\n    \
    \        const Surd inv=inverse(a);\n            b.a-=H*b.c;\n            const\
    \ Three z=recurse(static_cast<std::uint64_t>(H),inv,product(b,inv));\n       \
    \     y={nn*H+z.sum,H*n2-z.binomial-z.sum,nn*choose2(H)+(H-1)*z.sum-z.weighted};\n\
    \        }\n        if (A==0 && B==0) return y;\n        const Int n3=n2*(nn-2)/3;\n\
    \        return {\n            y.sum+A*n2+B*nn,\n            y.weighted+A*(2*n3+n2)+B*n2,\n\
    \            y.binomial+A*y.weighted+B*y.sum+A*A*n3+(choose2(A)+A*B)*n2+nn*choose2(B)\n\
    \        };\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/math/QuadraticSurdFloorMoments.hpp
  requiredBy:
  - tests/convex_surd_lattice_index.cpp
  - tests/quadratic_surd_floor_moments.cpp
  - verify/custom/convex_surd_lattice_index.cpp
  - verify/custom/quadratic_surd_floor_moments.cpp
  - daily/geometry/ConvexSurdLatticeIndex.hpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/math/QuadraticSurdFloorMoments.hpp
layout: document
title: "\u4E8C\u6B21\u7121\u7406\u6570\u306E\u5E8A\u95A2\u6570\u30E2\u30FC\u30E1\u30F3\
  \u30C8"
---

## 問題

同じ非負整数 $D$ を使う数 $(a+b\sqrt D)/c$ が与えられる。その床、またはその形の係数 $\alpha,\beta$ で定めた列 $y_i=\lfloor\alpha i+\beta\rfloor$（$0\le i<n$）の一次・二次モーメントを厳密に求める。

## API

- `QuadraticSurdFloorMoments<Int>(D)`：D を固定します。負の $D$ は `std::invalid_argument`。
  `Int` は符号付きの厳密整数型で、乗除・剰余・比較・シフトと
  64ビット整数との変換が必要です。中間値も収まる型を選んでください。
  型の既定値はありません。`boost::multiprecision::cpp_int` を利用できます。
- `Surd{a,b,c}` は `(a+b√D)/c`。分母 c は正に限り、0や負値は `std::invalid_argument`。
  分子の係数は負でも構いません。
- `floor(x)`：負の無限大方向へ丸めた整数。浮動小数点は使いません。
- `moments(n,alpha,beta)`：n は符号なし64ビット。結果は
  `sum`=Σy_i、`index_weighted`=Σi y_i、
  `binomial`=Σy_i(y_i−1)/2、`squares`=Σy_i²。
  $n=0$ なら全成分が0。ただし $\alpha,\beta$ の分母は空の列でも検査する。剰余ではなく厳密値を返す。

D が完全平方数なら有理数に直します。そうでなければ整数平方根で大小を扱います。
床列の整数部分を分離し、各等高線に最初に達する添字の床列へ変換します。
非終端の二段ごとに列長が半分以下になるため、再帰段数は O(log n)。
各段に多倍長の四則演算・最大公約数・整数平方根が必要で、
ビット計算量は中間整数のサイズに依存します。

```cpp
#include <cassert>
#include <boost/multiprecision/cpp_int.hpp>
#include "daily/math/QuadraticSurdFloorMoments.hpp"

int main() {
    using Z = boost::multiprecision::cpp_int;
    const eez::daily::QuadraticSurdFloorMoments<Z> plan(2);
    const auto r = plan.moments(5, {0,1,1}, {0,0,1}); // 0, 1, 2, 4, 5
    assert(r.sum == 12 && r.index_weighted == 37);
    assert(r.binomial == 17 && r.squares == 46);
    assert(plan.floor({0,-1,1}) == -2);
}
```
