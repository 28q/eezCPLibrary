---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/math/ExtendedGcd.hpp
    title: "\u62E1\u5F35\u30E6\u30FC\u30AF\u30EA\u30C3\u30C9\u4E92\u9664\u6CD5\u3068\
      \u9006\u5143"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: daily/algorithm/ThreeNoteExactCount.hpp
    title: "\u4E09\u7A2E\u985E\u306E\u6574\u6570\u4FC2\u6570\u306E\u975E\u8CA0\u6574\
      \u6570\u89E3\uFF08\u5909\u6570\u306E\u7DCF\u548C\u3082\u6307\u5B9A\uFF09"
  - icon: ':warning:'
    path: tests/daily_series_and_factorization.cpp
    title: tests/daily_series_and_factorization.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_06.cpp
    title: tests/multiset_expansion_06.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/math/LinearDiophantineBox.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/math/LinearDiophantineBox.hpp
  bundledCode: "#line 2 \"daily/math/LinearDiophantineBox.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/LinearDiophantineBox.hpp.html\n\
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
    \    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/LinearDiophantineBox.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/math/LinearDiophantineBox.hpp.html\n\
    #include \"ExtendedGcd.hpp\"\n#include <algorithm>\n#include <cstdint>\n#include\
    \ <optional>\n#include <stdexcept>\n#include <utility>\n\nnamespace eez::daily\
    \ {\n\nclass LinearDiophantineBox {\n    using I=std::int64_t;\n    using U=std::uint64_t;\n\
    \    U count_=0, height_=0;\n    I x_=0,y_=0,sx_=0,sy_=0;\n    static I floor_div(I\
    \ x,I d) { return x/d-(x%d<0); }\n    static I ceil_div(I x,I d) { return x/d+(x%d>0);\
    \ }\n    static I mod(I x,I m) { const I r=x%m; return r<0?r+m:r; }\npublic:\n\
    \    // a,b and the box endpoints must all be in [-10^9,10^9].\n    LinearDiophantineBox(I\
    \ a,I b,I c,I lx,I rx,I ly,I ry) {\n        constexpr I limit=1'000'000'000, max_rhs=2*limit*limit;\n\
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
    \    }\n};\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/math/ExtendedGcd.hpp
  isVerificationFile: false
  path: daily/math/LinearDiophantineBox.hpp
  requiredBy:
  - daily/algorithm/ThreeNoteExactCount.hpp
  - tests/multiset_expansion_06.cpp
  - tests/daily_series_and_factorization.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/math/LinearDiophantineBox.hpp
layout: document
title: "\u9577\u65B9\u5F62\u5185\u306E\u4E00\u6B21\u4E0D\u5B9A\u65B9\u7A0B\u5F0F"
---

整数の閉長方形と一次方程式 $ax+by=c$ に対して、範囲内の格子点解の個数と辞書順の $k$ 番目を求める。

## API

- `LinearDiophantineBox(a,b,c,lx,rx,ly,ry)`：$l_x\le x\le r_x$、$l_y\le y\le r_y$ を使う。閉区間。端点が逆順の軸がある場合は解なしとして扱う。
- `count()`：全解の個数（`std::uint64_t`）。`kth(k)`：0始まりで $x$、次に $y$ の昇順の座標対。範囲外なら `std::nullopt`。
- $$\lvert a\rvert,\lvert b\rvert$$ と長方形の全端点は $$10^9$$ 以下。$$c$$ は符号付き64ビット全域。係数・端点の上限違反は `std::invalid_argument`。$$a=b=0$$ なら $$c=0$$ のときに長方形の全格子点、それ以外は解なし。$$b=0$$ で $$a\ne0$$ なら、解があれば $$x$$ は固定で $$y$$ が増える。

## 計算量

$$U=2+\max(\lvert a\rvert,\lvert b\rvert)$$ として、構築は $$O(\log U)$$、呼び出しは $$O(1)$$、追加領域は $$O(1)$$。拡張ユークリッド互除法の解から1変数の整数区間を切り出す。

~~~cpp
#include "daily/math/LinearDiophantineBox.hpp"
#include <cassert>
int main() {
    eez::daily::LinearDiophantineBox s(2,3,12,0,10,0,10);
    assert(s.count()==3 && s.kth(1)->first==3 && s.kth(1)->second==2);
}
~~~
