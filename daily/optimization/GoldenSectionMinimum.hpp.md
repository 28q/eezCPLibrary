---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_golden_section_minimum.cpp
    title: tests/daily_golden_section_minimum.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/optimization/GoldenSectionMinimum.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/GoldenSectionMinimum.hpp
  bundledCode: "#line 2 \"daily/optimization/GoldenSectionMinimum.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/optimization/GoldenSectionMinimum.hpp.html\n\
    #include <algorithm>\n#include <cmath>\n#include <cstddef>\n#include <numeric>\n\
    #include <stdexcept>\n\nnamespace eez::daily {\n\nenum class GoldenMinimumStatus\
    \ { tolerance, resolution, budget };\n\nstruct GoldenSectionMinimum {\n    long\
    \ double left,right,best,f_best;\n    std::size_t evaluations;\n    GoldenMinimumStatus\
    \ status;\n};\n\n// Minimize a continuous function strictly monotone on each side\
    \ of its (possibly flat) minimum.\ntemplate<class Function>\nGoldenSectionMinimum\
    \ golden_section_minimum(Function&& f,long double left,long double right,\n  \
    \      long double abs_tol=1e-12L,long double rel_tol=1e-12L,std::size_t max_steps=256)\
    \ {\n    using R=long double;\n    if (!std::isfinite(left)||!std::isfinite(right)||left>right||\n\
    \        !std::isfinite(abs_tol)||!(abs_tol>=0)||!(rel_tol>=0&&rel_tol<=1))\n\
    \        throw std::invalid_argument(\"invalid minimization interval or tolerance\"\
    );\n\n    std::size_t calls=0;\n    const auto eval=[&](R x) {\n        const\
    \ R y=f(x);\n        if (!std::isfinite(y)) throw std::domain_error(\"nonfinite\
    \ minimization value\");\n        ++calls;\n        return y;\n    };\n    R a=left,b=right,fa=eval(a),fb=(a==b?fa:eval(b));\n\
    \    R c=a,d=b,fc=fa,fd=fb;\n    const auto done=[&]{\n        const R scale=std::max(std::abs(a),std::abs(b));\n\
    \        return a==b||std::midpoint(-a,b)<=abs_tol/2+rel_tol/2*scale;\n    };\n\
    \    const auto finish=[&](GoldenMinimumStatus stop) {\n        R x=a,y=fa;\n\
    \        const auto use=[&](R u,R v) {\n            if (a<=u&&u<=b&&(v<y||(v==y&&u<x)))\
    \ { x=u;y=v; }\n        };\n        use(b,fb);use(c,fc);use(d,fd);\n        return\
    \ GoldenSectionMinimum{a,b,x,y,calls,stop};\n    };\n    if (done()) return finish(GoldenMinimumStatus::tolerance);\n\
    \    if (!max_steps) return finish(GoldenMinimumStatus::budget);\n    constexpr\
    \ R G=0.618033988749894848204586834365638L;\n    c=std::lerp(a,b,1-G);\n    d=std::lerp(a,b,G);\n\
    \    if (!(a<c&&c<d&&d<b)) {\n        c=a;d=b;\n        const R m=std::midpoint(a,b);\n\
    \        if (a<m&&m<b) { c=m;fc=eval(c); }\n        return finish(GoldenMinimumStatus::resolution);\n\
    \    }\n    fc=eval(c);fd=eval(d);\n\n    for (std::size_t step=0;step<max_steps;++step)\
    \ {\n        if (fc<=fd) {\n            b=d;fb=fd;d=c;fd=fc;\n            if (done())\
    \ return finish(GoldenMinimumStatus::tolerance);\n            if (step+1==max_steps)\
    \ break;\n            const R next=std::lerp(a,b,1-G);\n            if (!(a<next&&next<d))\
    \ return finish(GoldenMinimumStatus::resolution);\n            c=next;fc=eval(c);\n\
    \        } else {\n            a=c;fa=fc;c=d;fc=fd;\n            if (done()) return\
    \ finish(GoldenMinimumStatus::tolerance);\n            if (step+1==max_steps)\
    \ break;\n            const R next=std::lerp(a,b,G);\n            if (!(c<next&&next<b))\
    \ return finish(GoldenMinimumStatus::resolution);\n            d=next;fd=eval(d);\n\
    \        }\n    }\n    return finish(GoldenMinimumStatus::budget);\n}\n\n} //\
    \ namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/GoldenSectionMinimum.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/optimization/GoldenSectionMinimum.hpp.html\n\
    #include <algorithm>\n#include <cmath>\n#include <cstddef>\n#include <numeric>\n\
    #include <stdexcept>\n\nnamespace eez::daily {\n\nenum class GoldenMinimumStatus\
    \ { tolerance, resolution, budget };\n\nstruct GoldenSectionMinimum {\n    long\
    \ double left,right,best,f_best;\n    std::size_t evaluations;\n    GoldenMinimumStatus\
    \ status;\n};\n\n// Minimize a continuous function strictly monotone on each side\
    \ of its (possibly flat) minimum.\ntemplate<class Function>\nGoldenSectionMinimum\
    \ golden_section_minimum(Function&& f,long double left,long double right,\n  \
    \      long double abs_tol=1e-12L,long double rel_tol=1e-12L,std::size_t max_steps=256)\
    \ {\n    using R=long double;\n    if (!std::isfinite(left)||!std::isfinite(right)||left>right||\n\
    \        !std::isfinite(abs_tol)||!(abs_tol>=0)||!(rel_tol>=0&&rel_tol<=1))\n\
    \        throw std::invalid_argument(\"invalid minimization interval or tolerance\"\
    );\n\n    std::size_t calls=0;\n    const auto eval=[&](R x) {\n        const\
    \ R y=f(x);\n        if (!std::isfinite(y)) throw std::domain_error(\"nonfinite\
    \ minimization value\");\n        ++calls;\n        return y;\n    };\n    R a=left,b=right,fa=eval(a),fb=(a==b?fa:eval(b));\n\
    \    R c=a,d=b,fc=fa,fd=fb;\n    const auto done=[&]{\n        const R scale=std::max(std::abs(a),std::abs(b));\n\
    \        return a==b||std::midpoint(-a,b)<=abs_tol/2+rel_tol/2*scale;\n    };\n\
    \    const auto finish=[&](GoldenMinimumStatus stop) {\n        R x=a,y=fa;\n\
    \        const auto use=[&](R u,R v) {\n            if (a<=u&&u<=b&&(v<y||(v==y&&u<x)))\
    \ { x=u;y=v; }\n        };\n        use(b,fb);use(c,fc);use(d,fd);\n        return\
    \ GoldenSectionMinimum{a,b,x,y,calls,stop};\n    };\n    if (done()) return finish(GoldenMinimumStatus::tolerance);\n\
    \    if (!max_steps) return finish(GoldenMinimumStatus::budget);\n    constexpr\
    \ R G=0.618033988749894848204586834365638L;\n    c=std::lerp(a,b,1-G);\n    d=std::lerp(a,b,G);\n\
    \    if (!(a<c&&c<d&&d<b)) {\n        c=a;d=b;\n        const R m=std::midpoint(a,b);\n\
    \        if (a<m&&m<b) { c=m;fc=eval(c); }\n        return finish(GoldenMinimumStatus::resolution);\n\
    \    }\n    fc=eval(c);fd=eval(d);\n\n    for (std::size_t step=0;step<max_steps;++step)\
    \ {\n        if (fc<=fd) {\n            b=d;fb=fd;d=c;fd=fc;\n            if (done())\
    \ return finish(GoldenMinimumStatus::tolerance);\n            if (step+1==max_steps)\
    \ break;\n            const R next=std::lerp(a,b,1-G);\n            if (!(a<next&&next<d))\
    \ return finish(GoldenMinimumStatus::resolution);\n            c=next;fc=eval(c);\n\
    \        } else {\n            a=c;fa=fc;c=d;fc=fd;\n            if (done()) return\
    \ finish(GoldenMinimumStatus::tolerance);\n            if (step+1==max_steps)\
    \ break;\n            const R next=std::lerp(a,b,G);\n            if (!(c<next&&next<b))\
    \ return finish(GoldenMinimumStatus::resolution);\n            d=next;fd=eval(d);\n\
    \        }\n    }\n    return finish(GoldenMinimumStatus::budget);\n}\n\n} //\
    \ namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/optimization/GoldenSectionMinimum.hpp
  requiredBy:
  - tests/daily_golden_section_minimum.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/optimization/GoldenSectionMinimum.hpp
layout: document
title: "\u9EC4\u91D1\u5206\u5272\u63A2\u7D22\u306B\u3088\u308B\u9023\u7D9A\u6700\u5C0F\
  \u5316"
---

## 問題

有限な閉区間上に最小値を一つの点または一つの連続区間で取る単峰関数が与えられる。
導関数を使わず、最小点を少なくとも一つ含む小さな区間と、評価した最良点を求める。

## API

`golden_section_minimum(f,left,right,abs_tol=1e-12L,rel_tol=1e-12L,max_steps=256)`:
端点・関数値は有限な long double。端点は昇順、絶対許容誤差は非負、
相対許容誤差は \\([0,1]\\)。関数は最小値を取る区間の左で狭義単調減少、
右で狭義単調増加とする。より高い値の平坦部や複数の局所最小を持つ一般の関数には使えない。

- left, right: 結果の探索区間。best, f_best: 区間内で評価済みの最良点とその値。
- evaluations: 関数評価数。
- status: tolerance は区間幅が $$\mathrm{abs\_tol}+\mathrm{rel\_tol}\max(\lvert a\rvert,\lvert b\rvert)$$ 以下、
  resolution は丸めにより必要な内点を分離できない、budget は反復上限で終了。
- 不正な端点・許容誤差は std::invalid_argument、非有限な関数値は std::domain_error。

端点も評価するため、端点が最小の場合も扱える。両端が同じなら評価1回で `tolerance`、
異なる端点で `max_steps=0` なら端点2個を評価し、幅がすでに許容内なら `tolerance`、それ以外は `budget`。
区間の判定は関数の比較が前提の単調性と整合することに依存する。
区間幅の停止条件は、関数値の最適値との差に対する誤差保証ではない。

## 計算量

区間縮小を $I$ 回行うとき、評価数は高々 $I+4$、関数評価を除く時間は $O(I)$（縮小0回は定数）、追加空間は $O(1)$。
黄金比により一方の内点と評価値を次回に再利用するので、通常は一反復につき新しい関数評価は一回。

## 使用例

~~~cpp
#include "daily/optimization/GoldenSectionMinimum.hpp"
#include <cassert>
#include <cmath>
int main() {
    const auto r=eez::daily::golden_section_minimum([](long double x) {
        const auto d=x-2;
        return d*d;
    },-5,7);
    assert(r.left<=2&&2<=r.right&&std::abs(r.best-2)<1e-9L);
}
~~~
