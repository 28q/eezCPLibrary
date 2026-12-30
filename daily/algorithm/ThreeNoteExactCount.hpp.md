---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/math/ExtendedGcd.hpp
    title: "\u62E1\u5F35\u30E6\u30FC\u30AF\u30EA\u30C3\u30C9\u4E92\u9664\u6CD5\u3068\
      \u9006\u5143"
  - icon: ':warning:'
    path: daily/math/LinearDiophantineBox.hpp
    title: "\u9577\u65B9\u5F62\u5185\u306E\u4E00\u6B21\u4E0D\u5B9A\u65B9\u7A0B\u5F0F"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_06.cpp
    title: tests/multiset_expansion_06.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ThreeNoteExactCount.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThreeNoteExactCount.hpp
  bundledCode: "#line 2 \"daily/algorithm/ThreeNoteExactCount.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ThreeNoteExactCount.hpp.html\n\
    #line 2 \"daily/math/LinearDiophantineBox.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/LinearDiophantineBox.hpp.html\n\
    #line 2 \"daily/math/ExtendedGcd.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/ExtendedGcd.hpp.html\n\
    \n#include <cstdint>\n#include <limits>\n#include <optional>\n#include <stdexcept>\n\
    \nnamespace eez::daily {\n\nstruct Bezout64 { std::int64_t gcd, x, y; };\n\ninline\
    \ Bezout64 extended_gcd(std::int64_t a, std::int64_t b) {\n    using I = std::int64_t;\n\
    \    constexpr I min = std::numeric_limits<I>::min();\n    if (a == min || b ==\
    \ min) throw std::invalid_argument(\"INT64_MIN in extended_gcd\");\n    I r =\
    \ a < 0 ? -a : a, s = b < 0 ? -b : b;\n    I x = 1, u = 0, y = 0, v = 1;\n   \
    \ while (s) {\n        const I q = r / s, rem = r % s;\n        const I nx = x\
    \ - q * u, ny = y - q * v;\n        r = s; s = rem;\n        x = u; u = nx;\n\
    \        y = v; v = ny;\n    }\n    return {r, a < 0 ? -x : x, b < 0 ? -y : y};\n\
    }\n\ninline std::optional<std::int64_t> modular_inverse(std::int64_t a, std::int64_t\
    \ m) {\n    if (m <= 0) throw std::invalid_argument(\"nonpositive modulus\");\n\
    \    a %= m;\n    if (a < 0) a += m;\n    const auto [g, x, y] = extended_gcd(a,\
    \ m);\n    if (g != 1) return std::nullopt;\n    return x < 0 ? x + m : x;\n}\n\
    \n}  // namespace eez::daily\n#line 4 \"daily/math/LinearDiophantineBox.hpp\"\n\
    #include <algorithm>\n#line 8 \"daily/math/LinearDiophantineBox.hpp\"\n#include\
    \ <utility>\n\nnamespace eez::daily {\n\nclass LinearDiophantineBox {\n    using\
    \ I=std::int64_t;\n    using U=std::uint64_t;\n    U count_=0, height_=0;\n  \
    \  I x_=0,y_=0,sx_=0,sy_=0;\n    static I floor_div(I x,I d) { return x/d-(x%d<0);\
    \ }\n    static I ceil_div(I x,I d) { return x/d+(x%d>0); }\n    static I mod(I\
    \ x,I m) { const I r=x%m; return r<0?r+m:r; }\npublic:\n    // a,b and the box\
    \ endpoints must all be in [-10^9,10^9].\n    LinearDiophantineBox(I a,I b,I c,I\
    \ lx,I rx,I ly,I ry) {\n        constexpr I limit=1'000'000'000, max_rhs=2*limit*limit;\n\
    \        const auto inside=[](I z){return -limit<=z&&z<=limit;};\n        if(!inside(a)||!inside(b)||!inside(lx)||!inside(rx)||!inside(ly)||!inside(ry))\n\
    \            throw std::invalid_argument(\"LinearDiophantineBox exceeds the 1e9\
    \ coordinate bound\");\n        if(lx>rx||ly>ry||c<-max_rhs||c>max_rhs) return;\n\
    \        if(!a&&!b){\n            if(c) return;\n            x_=lx;y_=ly;\n  \
    \          height_=U(ry-ly+1);\n            count_=U(rx-lx+1)*height_;\n     \
    \       return;\n        }\n        if(!b){\n            if(c%a||c/a<lx||c/a>rx)return;\n\
    \            x_=c/a;y_=ly;sy_=1;count_=U(ry-ly+1);\n            return;\n    \
    \    }\n        const auto e=extended_gcd(a,b);\n        if(c%e.gcd) return;\n\
    \        sx_=(b<0 ? -b : b)/e.gcd;\n        sy_=b<0 ? a/e.gcd : -a/e.gcd;\n  \
    \      const I x0=(mod(e.x,sx_)*mod(c/e.gcd,sx_))%sx_;\n        const I y0=(c-a*x0)/b;\n\
    \        I low=ceil_div(lx-x0,sx_),high=floor_div(rx-x0,sx_);\n        if(sy_>0){\n\
    \            low=std::max(low,ceil_div(ly-y0,sy_));\n            high=std::min(high,floor_div(ry-y0,sy_));\n\
    \        }else if(sy_<0){\n            low=std::max(low,ceil_div(y0-ry,-sy_));\n\
    \            high=std::min(high,floor_div(y0-ly,-sy_));\n        }else if(y0<ly||y0>ry)return;\n\
    \        if(low>high) return;\n        x_=x0+sx_*low;y_=y0+sy_*low;\n        count_=U(high-low+1);\n\
    \    }\n    U count() const { return count_; }\n    std::optional<std::pair<I,I>>\
    \ kth(U k) const {\n        if(k>=count_) return std::nullopt;\n        if(height_)\
    \ return std::pair{x_+I(k/height_),y_+I(k%height_)};\n        return std::pair{x_+I(k)*sx_,y_+I(k)*sy_};\n\
    \    }\n};\n\n} // namespace eez::daily\n#line 5 \"daily/algorithm/ThreeNoteExactCount.hpp\"\
    \n#include <array>\n#line 9 \"daily/algorithm/ThreeNoteExactCount.hpp\"\n\nnamespace\
    \ eez::daily {\nstruct ThreeNoteResult{std::uint64_t count;std::optional<std::array<std::uint32_t,3>>\
    \ example;};\ninline ThreeNoteResult three_note_count(const std::array<std::uint32_t,3>&\
    \ denominations,std::uint32_t notes,std::uint64_t amount){\n    using U=std::uint64_t;std::array<unsigned,3>\
    \ p{0,1,2};std::sort(p.begin(),p.end(),[&](auto i,auto j){return denominations[i]<denominations[j];});\n\
    \    const auto a=denominations[p[0]],b=denominations[p[1]],c=denominations[p[2]];\n\
    \    if(!a||a==b||b==c||c>1000000000U||notes>1000000000U)throw std::invalid_argument(\"\
    note bounds or equal denominations\");\n    U lower=U(a)*notes;if(amount<lower\
    \ || amount>U(c)*notes)return {0,std::nullopt};\n    LinearDiophantineBox box(b-a,c-a,std::int64_t(amount-lower),0,notes,0,notes);\n\
    \    U lo=0,hi=box.count();while(lo<hi){auto m=lo+(hi-lo)/2;auto [x,y]=*box.kth(m);if(x+y<=notes)lo=m+1;else\
    \ hi=m;}\n    if(!lo)return {0,std::nullopt};\n    auto [x,y]=*box.kth(0);std::array<std::uint32_t,3>\
    \ witness{};witness[p[0]]=std::uint32_t(notes-x-y);witness[p[1]]=std::uint32_t(x);witness[p[2]]=std::uint32_t(y);return\
    \ {lo,witness};\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThreeNoteExactCount.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ThreeNoteExactCount.hpp.html\n\
    #include \"../math/LinearDiophantineBox.hpp\"\n#include <algorithm>\n#include\
    \ <array>\n#include <cstdint>\n#include <optional>\n#include <stdexcept>\n\nnamespace\
    \ eez::daily {\nstruct ThreeNoteResult{std::uint64_t count;std::optional<std::array<std::uint32_t,3>>\
    \ example;};\ninline ThreeNoteResult three_note_count(const std::array<std::uint32_t,3>&\
    \ denominations,std::uint32_t notes,std::uint64_t amount){\n    using U=std::uint64_t;std::array<unsigned,3>\
    \ p{0,1,2};std::sort(p.begin(),p.end(),[&](auto i,auto j){return denominations[i]<denominations[j];});\n\
    \    const auto a=denominations[p[0]],b=denominations[p[1]],c=denominations[p[2]];\n\
    \    if(!a||a==b||b==c||c>1000000000U||notes>1000000000U)throw std::invalid_argument(\"\
    note bounds or equal denominations\");\n    U lower=U(a)*notes;if(amount<lower\
    \ || amount>U(c)*notes)return {0,std::nullopt};\n    LinearDiophantineBox box(b-a,c-a,std::int64_t(amount-lower),0,notes,0,notes);\n\
    \    U lo=0,hi=box.count();while(lo<hi){auto m=lo+(hi-lo)/2;auto [x,y]=*box.kth(m);if(x+y<=notes)lo=m+1;else\
    \ hi=m;}\n    if(!lo)return {0,std::nullopt};\n    auto [x,y]=*box.kth(0);std::array<std::uint32_t,3>\
    \ witness{};witness[p[0]]=std::uint32_t(notes-x-y);witness[p[1]]=std::uint32_t(x);witness[p[2]]=std::uint32_t(y);return\
    \ {lo,witness};\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/math/LinearDiophantineBox.hpp
  - daily/math/ExtendedGcd.hpp
  isVerificationFile: false
  path: daily/algorithm/ThreeNoteExactCount.hpp
  requiredBy:
  - tests/multiset_expansion_06.cpp
  timestamp: '2026-12-27 02:49:47+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ThreeNoteExactCount.hpp
layout: document
title: "\u4E09\u7A2E\u985E\u306E\u6574\u6570\u4FC2\u6570\u306E\u975E\u8CA0\u6574\u6570\
  \u89E3\uFF08\u5909\u6570\u306E\u7DCF\u548C\u3082\u6307\u5B9A\uFF09"
---

互いに異なる三つの正の額面がある。使う紙幣の合計枚数と支払う総額の両方が指定される。 すべての非負枚数解の個数と、可能なら一つの内訳を求める。

## API

`three_note_count(denominations,notes,amount)`。入力順の内訳を `example`、組数を `count` に返す。額面と枚数は $10^9$ 以下、金額は非負64ビット。汎用の長方形内整数解APIを使い、第三の非負制約を別途処理する。

~~~cpp
#include "daily/algorithm/ThreeNoteExactCount.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=three_note_count({10000,5000,1000},9,45000); assert(p.count==2 && p.example);
}
~~~

## 正当性と計算量

小・中・大の額面を $a<b<c$、中・大の枚数を $x,y$ とおくと $(b-a)x+(c-a)y=amount-aN$。既存の LinearDiophantineBox で $0\le x,y\le N$ の解を $x$ 昇順に並べる。次解へ移ると $x+y$ は $(c-b)/\gcd(b-a,c-a)>0$ 増える。したがって三枚目も非負という条件 $x+y\le N$ を満たす解は接頭辞で、末端を二分探索すればよい。

最大額面 $V$、総枚数 $N$ として時間 $O(\log(V+2)+\log(N+2))$、空間 $O(1)$。
