---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_quadrature_hermite_obstacles.cpp
    title: tests/daily_quadrature_hermite_obstacles.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/math/GaussLegendreQuadrature.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/math/GaussLegendreQuadrature.hpp
  bundledCode: "#line 2 \"daily/math/GaussLegendreQuadrature.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/GaussLegendreQuadrature.hpp.html\n\
    #include <cmath>\n#include <cstddef>\n#include <limits>\n#include <numbers>\n\
    #include <numeric>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nclass GaussLegendreQuadrature {\n    std::vector<std::pair<long\
    \ double,long double>> points_;\n\npublic:\n    // Ordered (node, weight) pairs\
    \ for the interval [-1,1].\n    explicit GaussLegendreQuadrature(std::size_t order)\
    \ {\n        if (order==0 || order>512) throw std::invalid_argument(\"quadrature\
    \ order\");\n        points_.resize(order);\n        auto eval=[&](long double\
    \ x) {\n            long double prev=1, curr=x;\n            for (std::size_t\
    \ k=2;k<=order;++k) {\n                const auto next=((2*k-1)*x*curr-(k-1)*prev)/k;\n\
    \                prev=curr;\n                curr=next;\n            }\n     \
    \       return std::pair{curr,order*(prev-x*curr)/(1-x*x)};\n        };\n    \
    \    for (std::size_t i=0;i<(order+1)/2;++i) {\n            const bool center=i==order-1-i;\n\
    \            auto x=center?0.L:std::cos(std::numbers::pi_v<long double>*(i+0.75L)/(order+0.5L));\n\
    \            if (!center) {\n                bool stable=false;\n            \
    \    for (int iter=0;iter<64;++iter) {\n                    const auto [p,dp]=eval(x);\n\
    \                    const auto d=p/dp;\n                    x-=d;\n         \
    \           if (std::abs(d)<=4*std::numeric_limits<long double>::epsilon()) {\n\
    \                        stable=true;\n                        break;\n      \
    \              }\n                }\n                if (!stable || !(x>0 && x<1))\
    \ throw std::runtime_error(\"quadrature root\");\n            }\n            const\
    \ auto d=eval(x).second;\n            const auto w=2/((1-x*x)*d*d);\n        \
    \    points_[i]={-x,w};\n            points_[order-1-i]={x,w};\n        }\n  \
    \  }\n\n    const auto& points() const noexcept { return points_; }\n\n    template<class\
    \ Function>\n    long double integrate(long double a,long double b,Function&&\
    \ f) const {\n        if (!std::isfinite(a) || !std::isfinite(b)) throw std::invalid_argument(\"\
    quadrature interval\");\n        if (a==b) return 0;\n        const auto half=std::midpoint(-a,b);\n\
    \        long double sum=0, correction=0;\n        for (const auto& [x,w]:points_)\
    \ {\n            // lerp avoids forming b-a and keeps the transformed node between\
    \ a and b.\n            const auto term=w*f(std::lerp(a,b,(x+1)/2))-correction;\n\
    \            const auto next=sum+term;\n            correction=(next-sum)-term;\n\
    \            sum=next;\n        }\n        return half*sum;\n    }\n};\n\n} //\
    \ namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/GaussLegendreQuadrature.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/math/GaussLegendreQuadrature.hpp.html\n\
    #include <cmath>\n#include <cstddef>\n#include <limits>\n#include <numbers>\n\
    #include <numeric>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nclass GaussLegendreQuadrature {\n    std::vector<std::pair<long\
    \ double,long double>> points_;\n\npublic:\n    // Ordered (node, weight) pairs\
    \ for the interval [-1,1].\n    explicit GaussLegendreQuadrature(std::size_t order)\
    \ {\n        if (order==0 || order>512) throw std::invalid_argument(\"quadrature\
    \ order\");\n        points_.resize(order);\n        auto eval=[&](long double\
    \ x) {\n            long double prev=1, curr=x;\n            for (std::size_t\
    \ k=2;k<=order;++k) {\n                const auto next=((2*k-1)*x*curr-(k-1)*prev)/k;\n\
    \                prev=curr;\n                curr=next;\n            }\n     \
    \       return std::pair{curr,order*(prev-x*curr)/(1-x*x)};\n        };\n    \
    \    for (std::size_t i=0;i<(order+1)/2;++i) {\n            const bool center=i==order-1-i;\n\
    \            auto x=center?0.L:std::cos(std::numbers::pi_v<long double>*(i+0.75L)/(order+0.5L));\n\
    \            if (!center) {\n                bool stable=false;\n            \
    \    for (int iter=0;iter<64;++iter) {\n                    const auto [p,dp]=eval(x);\n\
    \                    const auto d=p/dp;\n                    x-=d;\n         \
    \           if (std::abs(d)<=4*std::numeric_limits<long double>::epsilon()) {\n\
    \                        stable=true;\n                        break;\n      \
    \              }\n                }\n                if (!stable || !(x>0 && x<1))\
    \ throw std::runtime_error(\"quadrature root\");\n            }\n            const\
    \ auto d=eval(x).second;\n            const auto w=2/((1-x*x)*d*d);\n        \
    \    points_[i]={-x,w};\n            points_[order-1-i]={x,w};\n        }\n  \
    \  }\n\n    const auto& points() const noexcept { return points_; }\n\n    template<class\
    \ Function>\n    long double integrate(long double a,long double b,Function&&\
    \ f) const {\n        if (!std::isfinite(a) || !std::isfinite(b)) throw std::invalid_argument(\"\
    quadrature interval\");\n        if (a==b) return 0;\n        const auto half=std::midpoint(-a,b);\n\
    \        long double sum=0, correction=0;\n        for (const auto& [x,w]:points_)\
    \ {\n            // lerp avoids forming b-a and keeps the transformed node between\
    \ a and b.\n            const auto term=w*f(std::lerp(a,b,(x+1)/2))-correction;\n\
    \            const auto next=sum+term;\n            correction=(next-sum)-term;\n\
    \            sum=next;\n        }\n        return half*sum;\n    }\n};\n\n} //\
    \ namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/math/GaussLegendreQuadrature.hpp
  requiredBy:
  - tests/daily_quadrature_hermite_obstacles.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/math/GaussLegendreQuadrature.hpp
layout: document
title: "Gauss\u2013Legendre \u6C42\u7A4D"
---

## 問題

区間と実数値関数が与えられたとき、指定された点数の Gauss–Legendre 則で定積分を近似する。

## API

- `GaussLegendreQuadrature(Q)`: $1\le Q\le512$。
  範囲外は `std::invalid_argument`。正側の根が64反復以内に収束しないか範囲外なら `std::runtime_error`。
- `points()`: $[-1,1]$ 上の `(節点,重み)` の組を節点の昇順で保持した配列への定数参照を返す。
- `integrate(a,b,f)`: 有限の `long double` の端点を受け取る（非有限値は `std::invalid_argument`）。逆順の端点は向きを反転した符号付き積分で、コールバックの評価順も降順になる。
  端点が等しい場合は関数を呼ばずゼロを返す。

理論上は次数 $2Q-1$ 以下の多項式を正確に積分できるが、この実装は浮動小数点近似。
関数値と途中の和は有限とする。端点以外の非有限値は実装で個別に拒否しない。不連続点・特異点・振動に対する自動分割や誤差保証はない。

## 計算量

前計算 $O(Q^2)$、保存領域 $O(Q)$、端点が異なる積分一回につき関数評価 $Q$ 回と $O(Q)$ の重み付き加算。
漸化式と Newton 反復で Legendre 多項式の根を求め、対称な節点と重みを再利用する。

## 使用例

~~~cpp
#include "daily/math/GaussLegendreQuadrature.hpp"
#include <cassert>
#include <cmath>
int main() {
    const eez::daily::GaussLegendreQuadrature rule(4);
    const auto integral=rule.integrate(0,1,[](long double x){return x*x*x*x;});
    assert(std::abs(integral-0.2L)<1e-12L);
}
~~~
