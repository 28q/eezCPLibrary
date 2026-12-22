---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_rk45_hamming.cpp
    title: tests/daily_rk45_hamming.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/math/AdaptiveRK45.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/math/AdaptiveRK45.hpp
  bundledCode: "#line 2 \"daily/math/AdaptiveRK45.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/AdaptiveRK45.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cmath>\n#include <cstddef>\n\
    #include <limits>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nstruct RK45Options {\n    long\
    \ double initial_step=0.01L,abs_tol=1e-9L,rel_tol=1e-9L;\n    std::size_t max_attempts=100000;\n\
    };\n\nenum class RK45Status { reached_end, attempt_limit, step_underflow, nonfinite\
    \ };\n\nstruct RK45Solution {\n    long double time;\n    std::vector<long double>\
    \ state;\n    std::size_t accepted=0,rejected=0,evaluations=0;\n    RK45Status\
    \ status=RK45Status::reached_end;\n};\n\n// f(t, state, derivative) fills the\
    \ entire derivative span.\ntemplate<class Function>\nRK45Solution adaptive_rk45(Function&&\
    \ f,long double start,long double end,\n                           std::vector<long\
    \ double> state,RK45Options options={}) {\n    using R=long double;\n    using\
    \ V=std::vector<R>;\n    if (!std::isfinite(start)||!std::isfinite(end)||\n  \
    \      !std::isfinite(options.initial_step)||!(options.initial_step>0)||\n   \
    \     !std::isfinite(options.abs_tol)||!(options.abs_tol>0)||\n        !std::isfinite(options.rel_tol)||!(options.rel_tol>=0&&options.rel_tol<=1))\n\
    \        throw std::invalid_argument(\"invalid RK45 options\");\n    const auto\
    \ finite=[](const V& v) {\n        return std::all_of(v.begin(),v.end(),[](R x){return\
    \ std::isfinite(x);});\n    };\n    if (!finite(state)) throw std::invalid_argument(\"\
    invalid RK45 state\");\n    RK45Solution out{start,std::move(state)};\n    if\
    \ (start==end) return out;\n\n    static constexpr std::array<R,7> c{0.L,1.L/5,3.L/10,4.L/5,8.L/9,1.L,1.L};\n\
    \    static constexpr R a[7][7]{\n        {},\n        {1.L/5},\n        {3.L/40,9.L/40},\n\
    \        {44.L/45,-56.L/15,32.L/9},\n        {19372.L/6561,-25360.L/2187,64448.L/6561,-212.L/729},\n\
    \        {9017.L/3168,-355.L/33,46732.L/5247,49.L/176,-5103.L/18656},\n      \
    \  {35.L/384,0.L,500.L/1113,125.L/192,-2187.L/6784,11.L/84}\n    };\n    static\
    \ constexpr std::array<R,7> b4{5179.L/57600,0.L,7571.L/16695,393.L/640,\n    \
    \                                    -92097.L/339200,187.L/2100,1.L/40};\n   \
    \ const auto n=out.state.size();\n    std::array<V,7> k;\n    for (auto& v:k)\
    \ v.resize(n);\n    V stage(n);\n    const R direction=start<end?1.L:-1.L;\n \
    \   R h=options.initial_step;\n    for (std::size_t attempt=0;attempt<options.max_attempts;++attempt)\
    \ {\n        const R t=out.time;\n        const R next=std::abs(end-t)<=h?end:\n\
    \            (direction>0?std::min(end,t+h):std::max(end,t-h));\n        const\
    \ R dt=next-t;\n        if (next==t||!std::isfinite(dt)) {\n            out.status=RK45Status::step_underflow;\n\
    \            return out;\n        }\n        for (std::size_t s=0;s<7;++s) {\n\
    \            for (std::size_t i=0;i<n;++i) {\n                R total=0;\n   \
    \             for (std::size_t j=0;j<s;++j) total+=a[s][j]*k[j][i];\n        \
    \        stage[i]=out.state[i]+dt*total;\n            }\n            if (!finite(stage))\
    \ { out.status=RK45Status::nonfinite; return out; }\n            std::fill(k[s].begin(),k[s].end(),std::numeric_limits<R>::quiet_NaN());\n\
    \            f(std::lerp(t,next,c[s]),std::span<const R>(stage),std::span<R>(k[s]));\n\
    \            ++out.evaluations;\n            if (!finite(k[s])) { out.status=RK45Status::nonfinite;\
    \ return out; }\n        }\n        // The last stage is the fifth-order estimate.\
    \ Form the embedded difference\n        // directly from coefficients rather than\
    \ subtracting two rounded states.\n        R error=0;\n        for (std::size_t\
    \ i=0;i<n;++i) {\n            R diff=0;\n            for (std::size_t j=0;j<7;++j)\
    \ diff+=(a[6][j]-b4[j])*k[j][i];\n            const R scale=std::max(std::abs(out.state[i]),std::abs(stage[i]));\n\
    \            const R tol=options.abs_tol+options.rel_tol*scale;\n            const\
    \ R local=std::abs(dt*diff);\n            if (!std::isfinite(local)) { out.status=RK45Status::nonfinite;\
    \ return out; }\n            error=std::max(error,local/tol);\n        }\n   \
    \     if (error<=1) {\n            out.time=next;\n            out.state.swap(stage);\n\
    \            ++out.accepted;\n            if (next==end) return out;\n       \
    \ } else ++out.rejected;\n        const R factor=error==0?5.L:std::clamp(0.9L*std::pow(error,-0.2L),0.2L,5.L);\n\
    \        h=std::min(std::numeric_limits<R>::max(),std::abs(dt)*factor);\n    }\n\
    \    out.status=RK45Status::attempt_limit;\n    return out;\n}\n\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/AdaptiveRK45.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/math/AdaptiveRK45.hpp.html\n#include\
    \ <algorithm>\n#include <array>\n#include <cmath>\n#include <cstddef>\n#include\
    \ <limits>\n#include <span>\n#include <stdexcept>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::daily {\n\nstruct RK45Options {\n    long double\
    \ initial_step=0.01L,abs_tol=1e-9L,rel_tol=1e-9L;\n    std::size_t max_attempts=100000;\n\
    };\n\nenum class RK45Status { reached_end, attempt_limit, step_underflow, nonfinite\
    \ };\n\nstruct RK45Solution {\n    long double time;\n    std::vector<long double>\
    \ state;\n    std::size_t accepted=0,rejected=0,evaluations=0;\n    RK45Status\
    \ status=RK45Status::reached_end;\n};\n\n// f(t, state, derivative) fills the\
    \ entire derivative span.\ntemplate<class Function>\nRK45Solution adaptive_rk45(Function&&\
    \ f,long double start,long double end,\n                           std::vector<long\
    \ double> state,RK45Options options={}) {\n    using R=long double;\n    using\
    \ V=std::vector<R>;\n    if (!std::isfinite(start)||!std::isfinite(end)||\n  \
    \      !std::isfinite(options.initial_step)||!(options.initial_step>0)||\n   \
    \     !std::isfinite(options.abs_tol)||!(options.abs_tol>0)||\n        !std::isfinite(options.rel_tol)||!(options.rel_tol>=0&&options.rel_tol<=1))\n\
    \        throw std::invalid_argument(\"invalid RK45 options\");\n    const auto\
    \ finite=[](const V& v) {\n        return std::all_of(v.begin(),v.end(),[](R x){return\
    \ std::isfinite(x);});\n    };\n    if (!finite(state)) throw std::invalid_argument(\"\
    invalid RK45 state\");\n    RK45Solution out{start,std::move(state)};\n    if\
    \ (start==end) return out;\n\n    static constexpr std::array<R,7> c{0.L,1.L/5,3.L/10,4.L/5,8.L/9,1.L,1.L};\n\
    \    static constexpr R a[7][7]{\n        {},\n        {1.L/5},\n        {3.L/40,9.L/40},\n\
    \        {44.L/45,-56.L/15,32.L/9},\n        {19372.L/6561,-25360.L/2187,64448.L/6561,-212.L/729},\n\
    \        {9017.L/3168,-355.L/33,46732.L/5247,49.L/176,-5103.L/18656},\n      \
    \  {35.L/384,0.L,500.L/1113,125.L/192,-2187.L/6784,11.L/84}\n    };\n    static\
    \ constexpr std::array<R,7> b4{5179.L/57600,0.L,7571.L/16695,393.L/640,\n    \
    \                                    -92097.L/339200,187.L/2100,1.L/40};\n   \
    \ const auto n=out.state.size();\n    std::array<V,7> k;\n    for (auto& v:k)\
    \ v.resize(n);\n    V stage(n);\n    const R direction=start<end?1.L:-1.L;\n \
    \   R h=options.initial_step;\n    for (std::size_t attempt=0;attempt<options.max_attempts;++attempt)\
    \ {\n        const R t=out.time;\n        const R next=std::abs(end-t)<=h?end:\n\
    \            (direction>0?std::min(end,t+h):std::max(end,t-h));\n        const\
    \ R dt=next-t;\n        if (next==t||!std::isfinite(dt)) {\n            out.status=RK45Status::step_underflow;\n\
    \            return out;\n        }\n        for (std::size_t s=0;s<7;++s) {\n\
    \            for (std::size_t i=0;i<n;++i) {\n                R total=0;\n   \
    \             for (std::size_t j=0;j<s;++j) total+=a[s][j]*k[j][i];\n        \
    \        stage[i]=out.state[i]+dt*total;\n            }\n            if (!finite(stage))\
    \ { out.status=RK45Status::nonfinite; return out; }\n            std::fill(k[s].begin(),k[s].end(),std::numeric_limits<R>::quiet_NaN());\n\
    \            f(std::lerp(t,next,c[s]),std::span<const R>(stage),std::span<R>(k[s]));\n\
    \            ++out.evaluations;\n            if (!finite(k[s])) { out.status=RK45Status::nonfinite;\
    \ return out; }\n        }\n        // The last stage is the fifth-order estimate.\
    \ Form the embedded difference\n        // directly from coefficients rather than\
    \ subtracting two rounded states.\n        R error=0;\n        for (std::size_t\
    \ i=0;i<n;++i) {\n            R diff=0;\n            for (std::size_t j=0;j<7;++j)\
    \ diff+=(a[6][j]-b4[j])*k[j][i];\n            const R scale=std::max(std::abs(out.state[i]),std::abs(stage[i]));\n\
    \            const R tol=options.abs_tol+options.rel_tol*scale;\n            const\
    \ R local=std::abs(dt*diff);\n            if (!std::isfinite(local)) { out.status=RK45Status::nonfinite;\
    \ return out; }\n            error=std::max(error,local/tol);\n        }\n   \
    \     if (error<=1) {\n            out.time=next;\n            out.state.swap(stage);\n\
    \            ++out.accepted;\n            if (next==end) return out;\n       \
    \ } else ++out.rejected;\n        const R factor=error==0?5.L:std::clamp(0.9L*std::pow(error,-0.2L),0.2L,5.L);\n\
    \        h=std::min(std::numeric_limits<R>::max(),std::abs(dt)*factor);\n    }\n\
    \    out.status=RK45Status::attempt_limit;\n    return out;\n}\n\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/math/AdaptiveRK45.hpp
  requiredBy:
  - tests/daily_rk45_hamming.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/math/AdaptiveRK45.hpp
layout: document
title: "\u5E38\u5FAE\u5206\u65B9\u7A0B\u5F0F\u306E\u9069\u5FDC\u523B\u307F\u6570\u5024\
  \u89E3"
---

## 問題

ベクトル値の常微分方程式と初期状態に対して、指定時刻の状態を Dormand–Prince の埋め込み公式で近似する。

## API

`adaptive_rk45(f, start, end, state, options)`:
有限な初期・終了時刻と `std::vector<long double>` の初期状態を値渡しで受け取る。
逆向きの積分も可能。同時刻なら関数を評価せず初期状態を返す。

- `f(t,state,derivative)` は `std::span<const long double>` の状態を受け取り、同じ長さの `std::span<long double>` に微分を全て書き込む。未書き込みの成分も非有限値として扱う。
- `RK45Options` の `initial_step` と `abs_tol` は正かつ有限、`rel_tol` は $[0,1]$。`max_attempts` は受理と棄却の両方を含む上限。0でも指定でき、開始・終了時刻が違えば更新なしで `attempt_limit`。
- RK45Solution の time と state は最後に受理した時刻と状態。evaluations、accepted、rejected も返す。
- `status` は `RK45Status::reached_end`（終了時刻に到達）、`attempt_limit`（試行上限）、`step_underflow`（時刻が進まない、または時刻差が非有限）、`nonfinite`（段階状態・微分・誤差推定が非有限）。途中で異常停止した試行は `accepted`, `rejected` のどちらにも加えず、呼んだ関数評価は `evaluations` に含む。非有限な初期値・不正な設定は `std::invalid_argument`。

各成分の局所誤差推定を $$\mathrm{abs\_tol}+\mathrm{rel\_tol}\max(|y_\mathrm{old}|,|y_\mathrm{new}|)$$
で割り、その最大値で刻みを受理する。大域誤差は保証しない。
滑らかな非剛性の方程式向け。イベント検出や不連続での自動分割はしない。

## 計算量

状態次元を $D$、試行回数を $I$ とすると、関数評価は最大 $7I$ 回。
初期化と各試行の付帯処理はそれぞれ $O(D)$、空間は $O(D)$。コールバック内部の時間・領域は別。

## 使用例

~~~cpp
#include "daily/math/AdaptiveRK45.hpp"
#include <cassert>
#include <cmath>
int main() {
    using namespace eez::daily;
    const auto solution=adaptive_rk45([](long double,std::span<const long double> y,
                                         std::span<long double> dy){dy[0]=y[0];},0,1,{1});
    assert(solution.status==RK45Status::reached_end);
    assert(std::abs(solution.state[0]-std::exp(1.L))<1e-7L);
}
~~~
