---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_subset_product_bracketed_root.cpp
    title: tests/daily_subset_product_bracketed_root.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/math/BracketedRoot.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/math/BracketedRoot.hpp
  bundledCode: "#line 2 \"daily/math/BracketedRoot.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/BracketedRoot.hpp.html\n\
    #include <algorithm>\n#include <cmath>\n#include <cstddef>\n#include <numeric>\n\
    #include <optional>\n#include <stdexcept>\n\nnamespace eez::daily {\n\nstruct\
    \ BracketedRoot {\n    long double left,right,best,f_best;\n    std::size_t evaluations;\n\
    \    bool converged;\n};\n\n// Bisection guarantees interval contraction; a Ridder\
    \ step may refine it further.\ntemplate<class Function>\nstd::optional<BracketedRoot>\
    \ bracketed_root(Function&& f,long double left,long double right,\n    long double\
    \ abs_tol=0,long double rel_tol=1e-12L,std::size_t max_iterations=128) {\n   \
    \ if (!std::isfinite(left)||!std::isfinite(right)||left>right||\n        !std::isfinite(abs_tol)||!(abs_tol>=0)||!(rel_tol>=0&&rel_tol<=1))\n\
    \        throw std::invalid_argument(\"invalid root bracket or tolerance\");\n\
    \    std::size_t evaluations=0;\n    auto eval=[&](long double x) -> long double\
    \ {\n        const long double y=f(x);\n        if (!std::isfinite(y)) throw std::domain_error(\"\
    nonfinite root function value\");\n        ++evaluations;\n        return y;\n\
    \    };\n    auto a=left,b=right,fa=eval(a);\n    const auto exact=[&](long double\
    \ x) {\n        return BracketedRoot{x,x,x,0,evaluations,true};\n    };\n    if\
    \ (fa==0) return exact(a);\n    if (a==b) return std::nullopt;\n    auto fb=eval(b);\n\
    \    if (fb==0) return exact(b);\n    if (std::signbit(fa)==std::signbit(fb))\
    \ return std::nullopt;\n    const auto finish=[&](bool converged) {\n        const\
    \ bool choose_left=std::abs(fa)<=std::abs(fb);\n        return BracketedRoot{a,b,choose_left?a:b,choose_left?fa:fb,evaluations,converged};\n\
    \    };\n    const auto update=[&](long double x,long double fx){\n        if\
    \ (std::signbit(fx)==std::signbit(fa)) { a=x;fa=fx; }\n        else { b=x;fb=fx;\
    \ }\n    };\n    const auto done=[&](long double m) {\n        if (m==a||m==b)\
    \ return true;\n        const auto scale=std::max(std::abs(a),std::abs(b));\n\
    \        return std::midpoint(-a,b)<=abs_tol/2+rel_tol/2*scale;\n    };\n    for\
    \ (std::size_t k=0;k<max_iterations;++k) {\n        const auto m=std::midpoint(a,b);\n\
    \        if (done(m)) return finish(true);\n        const auto fm=eval(m);\n \
    \       if (fm==0) return exact(m);\n        const auto old_a=a,old_b=b,old_fa=fa,old_fb=fb;\n\
    \        update(m,fm);\n        const auto scale=std::max({std::abs(old_fa),std::abs(old_fb),std::abs(fm)});\n\
    \        const auto x=old_fa/scale,y=old_fb/scale,z=fm/scale;\n        const auto\
    \ d=std::sqrt(z*z-x*y);\n        if (!(d>0)) continue;\n        const auto fraction=std::abs(z/d);\n\
    \        const auto toward_right=std::signbit(old_fa)==std::signbit(fm);\n   \
    \     const auto r=std::lerp(m,toward_right?old_b:old_a,fraction);\n        if\
    \ (!(a<r&&r<b)) continue;\n        const auto fr=eval(r);\n        if (fr==0)\
    \ return exact(r);\n        update(r,fr);\n    }\n    return finish(done(std::midpoint(a,b)));\n\
    }\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/BracketedRoot.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/math/BracketedRoot.hpp.html\n#include\
    \ <algorithm>\n#include <cmath>\n#include <cstddef>\n#include <numeric>\n#include\
    \ <optional>\n#include <stdexcept>\n\nnamespace eez::daily {\n\nstruct BracketedRoot\
    \ {\n    long double left,right,best,f_best;\n    std::size_t evaluations;\n \
    \   bool converged;\n};\n\n// Bisection guarantees interval contraction; a Ridder\
    \ step may refine it further.\ntemplate<class Function>\nstd::optional<BracketedRoot>\
    \ bracketed_root(Function&& f,long double left,long double right,\n    long double\
    \ abs_tol=0,long double rel_tol=1e-12L,std::size_t max_iterations=128) {\n   \
    \ if (!std::isfinite(left)||!std::isfinite(right)||left>right||\n        !std::isfinite(abs_tol)||!(abs_tol>=0)||!(rel_tol>=0&&rel_tol<=1))\n\
    \        throw std::invalid_argument(\"invalid root bracket or tolerance\");\n\
    \    std::size_t evaluations=0;\n    auto eval=[&](long double x) -> long double\
    \ {\n        const long double y=f(x);\n        if (!std::isfinite(y)) throw std::domain_error(\"\
    nonfinite root function value\");\n        ++evaluations;\n        return y;\n\
    \    };\n    auto a=left,b=right,fa=eval(a);\n    const auto exact=[&](long double\
    \ x) {\n        return BracketedRoot{x,x,x,0,evaluations,true};\n    };\n    if\
    \ (fa==0) return exact(a);\n    if (a==b) return std::nullopt;\n    auto fb=eval(b);\n\
    \    if (fb==0) return exact(b);\n    if (std::signbit(fa)==std::signbit(fb))\
    \ return std::nullopt;\n    const auto finish=[&](bool converged) {\n        const\
    \ bool choose_left=std::abs(fa)<=std::abs(fb);\n        return BracketedRoot{a,b,choose_left?a:b,choose_left?fa:fb,evaluations,converged};\n\
    \    };\n    const auto update=[&](long double x,long double fx){\n        if\
    \ (std::signbit(fx)==std::signbit(fa)) { a=x;fa=fx; }\n        else { b=x;fb=fx;\
    \ }\n    };\n    const auto done=[&](long double m) {\n        if (m==a||m==b)\
    \ return true;\n        const auto scale=std::max(std::abs(a),std::abs(b));\n\
    \        return std::midpoint(-a,b)<=abs_tol/2+rel_tol/2*scale;\n    };\n    for\
    \ (std::size_t k=0;k<max_iterations;++k) {\n        const auto m=std::midpoint(a,b);\n\
    \        if (done(m)) return finish(true);\n        const auto fm=eval(m);\n \
    \       if (fm==0) return exact(m);\n        const auto old_a=a,old_b=b,old_fa=fa,old_fb=fb;\n\
    \        update(m,fm);\n        const auto scale=std::max({std::abs(old_fa),std::abs(old_fb),std::abs(fm)});\n\
    \        const auto x=old_fa/scale,y=old_fb/scale,z=fm/scale;\n        const auto\
    \ d=std::sqrt(z*z-x*y);\n        if (!(d>0)) continue;\n        const auto fraction=std::abs(z/d);\n\
    \        const auto toward_right=std::signbit(old_fa)==std::signbit(fm);\n   \
    \     const auto r=std::lerp(m,toward_right?old_b:old_a,fraction);\n        if\
    \ (!(a<r&&r<b)) continue;\n        const auto fr=eval(r);\n        if (fr==0)\
    \ return exact(r);\n        update(r,fr);\n    }\n    return finish(done(std::midpoint(a,b)));\n\
    }\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/math/BracketedRoot.hpp
  requiredBy:
  - tests/daily_subset_product_bracketed_root.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/math/BracketedRoot.hpp
layout: document
title: "\u7B26\u53F7\u5909\u5316\u533A\u9593\u304B\u3089\u5B9F\u6839\u3092\u6C42\u3081\
  \u308B"
---

## 問題

連続な実数値関数と両端で符号の異なる区間が与えられたとき、少なくとも一つの実根を含む狭い区間を求める。

## API

`bracketed_root(f, left, right, abs_tol=0, rel_tol=1e-12L, max_iterations=128)`:
有限な端点を昇順で渡す。端点で評価した値が0ならその一点の区間を返す。どちらも0でなく同符号なら `std::nullopt`。両端が同じときは評価は1回のみ。
関数は区間内で連続であり、すべての評価値は有限とする。非有限値の評価があれば `std::domain_error`。連続性は検査しない。
絶対許容誤差は有限かつ非負、相対許容誤差は $[0,1]$。端点・許容値が不正なら `std::invalid_argument`。上限0なら端点だけを評価し、初期の区間幅・中点による収束判定は行う。

結果の `left,right` は符号の異なる閉区間、または計算上0に達した一点。`best` は残った端点のうち絶対残差が小さい方（同値なら左）、`f_best` は符号付きの評価値、`evaluations` は評価回数。`converged` は次を満たすとき真。

- 計算上ゼロの標本を得た。
- 区間幅が $$\mathrm{abs\_tol}+\mathrm{rel\_tol}\max(\lvert a\rvert,\lvert b\rvert)$$ 以下になった。
- 浮動小数点の中点が端点と同じになった。

上限で打ち切った場合も最終区間を返すが converged は偽になりうる。
区間幅による停止は残差の小ささを保証しない。偶数重根など符号変化で検出できない根の探索ではない。

## 計算量

反復上限を $I$ とすると、関数評価は最大 $2+2I$ 回、追加空間は $O(1)$。
停止条件に達していなければ、各反復でまず二分する。その後、Ridder 補間の候補が新しい区間の内部にあるときだけ、さらに評価して縮める。

## 使用例

~~~cpp
#include "daily/math/BracketedRoot.hpp"
#include <cassert>
#include <cmath>
int main() {
    auto r=eez::daily::bracketed_root([](long double x){return x*x-2;},0,2);
    assert(r&&r->converged&&std::abs(r->best-std::sqrt(2.L))<1e-10L);
}
~~~
