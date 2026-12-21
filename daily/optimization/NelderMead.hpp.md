---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_nelder_mead.cpp
    title: tests/daily_nelder_mead.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/optimization/NelderMead.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/NelderMead.hpp
  bundledCode: "#line 2 \"daily/optimization/NelderMead.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/optimization/NelderMead.hpp.html\n\
    #include <algorithm>\n#include <cmath>\n#include <concepts>\n#include <cstddef>\n\
    #include <limits>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\ntemplate<std::floating_point Real>\n\
    struct NelderMeadResult {\n    std::vector<Real> point;\n    Real value;\n   \
    \ std::size_t iterations,evaluations;\n    bool converged;\n};\n\n// Local derivative-free\
    \ minimization. The user provides all n+1 simplex vertices.\ntemplate<std::floating_point\
    \ Real,class Function>\nNelderMeadResult<Real> nelder_mead(std::vector<std::vector<Real>>\
    \ simplex,Function objective,\n    Real x_tolerance,Real f_tolerance,std::size_t\
    \ max_iterations) {\n    struct Vertex { std::vector<Real> x; Real f; };\n   \
    \ if (simplex.size()<2||!(x_tolerance>=0)||!(f_tolerance>=0)||\n        !std::isfinite(x_tolerance)||!std::isfinite(f_tolerance))\n\
    \        throw std::invalid_argument(\"Nelder-Mead parameters\");\n    const auto\
    \ n=simplex.size()-1;\n    const Real inf=std::numeric_limits<Real>::infinity();\n\
    \    auto finite=[](Real x) { return std::isfinite(x); };\n    for (const auto&\
    \ x:simplex)\n        if (x.size()!=n||!std::all_of(x.begin(),x.end(),finite))\n\
    \            throw std::invalid_argument(\"Nelder-Mead simplex dimensions or coordinates\"\
    );\n    std::size_t evaluations=0;\n    auto evaluate=[&](const std::vector<Real>&\
    \ x) -> Real {\n        if (!std::all_of(x.begin(),x.end(),finite)) return inf;\n\
    \        ++evaluations;\n        const Real f=objective(std::span<const Real>(x));\n\
    \        return finite(f)?f:inf;\n    };\n    std::vector<Vertex> vertices;\n\
    \    vertices.reserve(n+1);\n    for (auto& x:simplex) {\n        const Real f=evaluate(x);\n\
    \        if (!finite(f)) throw std::invalid_argument(\"Nelder-Mead initial objective\
    \ is not finite\");\n        vertices.push_back({std::move(x),f});\n    }\n  \
    \  auto trial=[&](const std::vector<Real>& a,const std::vector<Real>& b,Real weight)\
    \ {\n        std::vector<Real> x(n);\n        for (std::size_t j=0;j<n;++j) x[j]=std::lerp(a[j],b[j],weight);\n\
    \        const Real f=evaluate(x);\n        return Vertex{std::move(x),f};\n \
    \   };\n    std::vector<Real> center(n);\n    for (std::size_t iteration=0;;++iteration)\
    \ {\n        std::sort(vertices.begin(),vertices.end(),[](const auto& a,const\
    \ auto& b){return a.f<b.f;});\n        const auto& best=vertices.front();\n  \
    \      auto& worst=vertices.back();\n        bool converged=worst.f-best.f<=f_tolerance;\n\
    \        if (converged)\n            for (std::size_t i=1;i<=n&&converged;++i)\n\
    \                for (std::size_t j=0;j<n;++j)\n                    if (std::abs(vertices[i].x[j]-best.x[j])>x_tolerance)\
    \ { converged=false; break; }\n        if (converged||iteration==max_iterations)\n\
    \            return {best.x,best.f,iteration,evaluations,converged};\n       \
    \ center=best.x;\n        for (std::size_t i=1;i<n;++i)\n            for (std::size_t\
    \ j=0;j<n;++j)\n                center[j]=std::lerp(center[j],vertices[i].x[j],Real{1}/static_cast<Real>(i+1));\n\
    \        auto reflected=trial(center,worst.x,Real{-1});\n        if (reflected.f<best.f)\
    \ {\n            auto expanded=trial(center,worst.x,Real{-2});\n            worst=expanded.f<reflected.f?std::move(expanded):std::move(reflected);\n\
    \        } else if (reflected.f<vertices[n-1].f) {\n            worst=std::move(reflected);\n\
    \        } else {\n            const bool outside=reflected.f<worst.f;\n     \
    \       auto contracted=trial(center,worst.x,outside?Real{-0.5}:Real{0.5});\n\
    \            if ((outside&&contracted.f<=reflected.f)||(!outside&&contracted.f<worst.f))\n\
    \                worst=std::move(contracted);\n            else\n            \
    \    for (std::size_t i=1;i<=n;++i) vertices[i]=trial(best.x,vertices[i].x,Real{0.5});\n\
    \        }\n    }\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/NelderMead.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/optimization/NelderMead.hpp.html\n\
    #include <algorithm>\n#include <cmath>\n#include <concepts>\n#include <cstddef>\n\
    #include <limits>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\ntemplate<std::floating_point Real>\n\
    struct NelderMeadResult {\n    std::vector<Real> point;\n    Real value;\n   \
    \ std::size_t iterations,evaluations;\n    bool converged;\n};\n\n// Local derivative-free\
    \ minimization. The user provides all n+1 simplex vertices.\ntemplate<std::floating_point\
    \ Real,class Function>\nNelderMeadResult<Real> nelder_mead(std::vector<std::vector<Real>>\
    \ simplex,Function objective,\n    Real x_tolerance,Real f_tolerance,std::size_t\
    \ max_iterations) {\n    struct Vertex { std::vector<Real> x; Real f; };\n   \
    \ if (simplex.size()<2||!(x_tolerance>=0)||!(f_tolerance>=0)||\n        !std::isfinite(x_tolerance)||!std::isfinite(f_tolerance))\n\
    \        throw std::invalid_argument(\"Nelder-Mead parameters\");\n    const auto\
    \ n=simplex.size()-1;\n    const Real inf=std::numeric_limits<Real>::infinity();\n\
    \    auto finite=[](Real x) { return std::isfinite(x); };\n    for (const auto&\
    \ x:simplex)\n        if (x.size()!=n||!std::all_of(x.begin(),x.end(),finite))\n\
    \            throw std::invalid_argument(\"Nelder-Mead simplex dimensions or coordinates\"\
    );\n    std::size_t evaluations=0;\n    auto evaluate=[&](const std::vector<Real>&\
    \ x) -> Real {\n        if (!std::all_of(x.begin(),x.end(),finite)) return inf;\n\
    \        ++evaluations;\n        const Real f=objective(std::span<const Real>(x));\n\
    \        return finite(f)?f:inf;\n    };\n    std::vector<Vertex> vertices;\n\
    \    vertices.reserve(n+1);\n    for (auto& x:simplex) {\n        const Real f=evaluate(x);\n\
    \        if (!finite(f)) throw std::invalid_argument(\"Nelder-Mead initial objective\
    \ is not finite\");\n        vertices.push_back({std::move(x),f});\n    }\n  \
    \  auto trial=[&](const std::vector<Real>& a,const std::vector<Real>& b,Real weight)\
    \ {\n        std::vector<Real> x(n);\n        for (std::size_t j=0;j<n;++j) x[j]=std::lerp(a[j],b[j],weight);\n\
    \        const Real f=evaluate(x);\n        return Vertex{std::move(x),f};\n \
    \   };\n    std::vector<Real> center(n);\n    for (std::size_t iteration=0;;++iteration)\
    \ {\n        std::sort(vertices.begin(),vertices.end(),[](const auto& a,const\
    \ auto& b){return a.f<b.f;});\n        const auto& best=vertices.front();\n  \
    \      auto& worst=vertices.back();\n        bool converged=worst.f-best.f<=f_tolerance;\n\
    \        if (converged)\n            for (std::size_t i=1;i<=n&&converged;++i)\n\
    \                for (std::size_t j=0;j<n;++j)\n                    if (std::abs(vertices[i].x[j]-best.x[j])>x_tolerance)\
    \ { converged=false; break; }\n        if (converged||iteration==max_iterations)\n\
    \            return {best.x,best.f,iteration,evaluations,converged};\n       \
    \ center=best.x;\n        for (std::size_t i=1;i<n;++i)\n            for (std::size_t\
    \ j=0;j<n;++j)\n                center[j]=std::lerp(center[j],vertices[i].x[j],Real{1}/static_cast<Real>(i+1));\n\
    \        auto reflected=trial(center,worst.x,Real{-1});\n        if (reflected.f<best.f)\
    \ {\n            auto expanded=trial(center,worst.x,Real{-2});\n            worst=expanded.f<reflected.f?std::move(expanded):std::move(reflected);\n\
    \        } else if (reflected.f<vertices[n-1].f) {\n            worst=std::move(reflected);\n\
    \        } else {\n            const bool outside=reflected.f<worst.f;\n     \
    \       auto contracted=trial(center,worst.x,outside?Real{-0.5}:Real{0.5});\n\
    \            if ((outside&&contracted.f<=reflected.f)||(!outside&&contracted.f<worst.f))\n\
    \                worst=std::move(contracted);\n            else\n            \
    \    for (std::size_t i=1;i<=n;++i) vertices[i]=trial(best.x,vertices[i].x,Real{0.5});\n\
    \        }\n    }\n}\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/optimization/NelderMead.hpp
  requiredBy:
  - tests/daily_nelder_mead.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/optimization/NelderMead.hpp
layout: document
title: "Nelder\u2013Mead \u6CD5"
---

## 問題

実数空間の目的関数 \(f:\mathbb R^N\to\mathbb R\) と、
初期単体をなす \(N+1\) 個の点が与えられる。
微分を使わず、目的値が小さい点を近似的に求める。

反射・拡大・収縮・縮小で単体を動かす局所探索であり、
大域最適性も停留点への収束も保証しない。

## API

- `nelder_mead(simplex,f,x_tol,f_tol,iterations)`:
  `simplex` は \((N+1)\times N\) の `vector<vector<Real>>`、
  \(N\ge1\)。初期点はアフィン独立になるように選ぶ（検査しない）。
  `f(span<const Real>)` は同じ点に同じ値を返す関数とする。
- 戻り値の `point, value` は最終単体の最良点と目的値。
  `iterations, evaluations` は実行した単体更新数と関数呼び出し数。
- 最良点から単体の全頂点までの \(L^\infty\) 距離が `x_tol` 以下、
  かつ最悪点と最良点の目的値の差が `f_tol` 以下なら `converged=true`。
  それ以外では更新予算を使い切って止まる。許容誤差は有限・非負。
- 初期点とその目的値はすべて有限とする。不正な入力は `std::invalid_argument`。
  探索中の非有限な点は目的関数を呼ばず、非有限な目的値と同様に \(+\infty\) 扱い。

## 計算量

目的関数の1回の評価時間を \(C_f\)、更新回数を \(I\) とすると、
最悪時間 \(O((I+1)(N^2+NC_f))\)、空間 \(O(N^2)\)。

## 使用例

~~~cpp
#include "daily/optimization/NelderMead.hpp"
#include <cassert>
#include <span>

int main() {
    auto f=[](std::span<const double> x) {
        const auto a=x[0]-3, b=x[1]+2;
        return a*a + 2*b*b;
    };
    auto r=eez::daily::nelder_mead<double>({ {0,0},{1,0},{0,1}},f,1e-8,1e-10,500);
    assert(r.converged && r.value < 1e-12);
}
~~~
