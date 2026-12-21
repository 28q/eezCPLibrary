---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_fraction_free_smooth_chebyshev.cpp
    title: tests/daily_fraction_free_smooth_chebyshev.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/math/ChebyshevSeries.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/math/ChebyshevSeries.hpp
  bundledCode: "#line 2 \"daily/math/ChebyshevSeries.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/ChebyshevSeries.hpp.html\n\
    #include <cmath>\n#include <cstddef>\n#include <numbers>\n#include <numeric>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\nclass ChebyshevSeries {\n    long double a_,b_,half_;\n    std::vector<long\
    \ double> c_;\n\npublic:\n    // Coefficients of sum_k c[k] T_k(t), with t linearly\
    \ mapped from [a,b] to [-1,1].\n    ChebyshevSeries(long double a,long double\
    \ b,std::vector<long double> coefficients):\n        a_(a),b_(b),half_(std::midpoint(-a,b)),c_(std::move(coefficients))\
    \ {\n        if (!std::isfinite(a)||!std::isfinite(b)||!(a<b)||!(half_>0))\n \
    \           throw std::invalid_argument(\"invalid Chebyshev interval\");\n   \
    \     for (const auto c:c_)\n            if (!std::isfinite(c)) throw std::invalid_argument(\"\
    invalid Chebyshev coefficient\");\n    }\n\n    const auto& coefficients() const\
    \ noexcept { return c_; }\n\n    template<class F>\n    static ChebyshevSeries\
    \ interpolate(long double a,long double b,std::size_t n,F&& f) {\n        ChebyshevSeries\
    \ out(a,b,{});\n        if (!n) throw std::invalid_argument(\"need Chebyshev nodes\"\
    );\n        out.c_.resize(n);\n        for (std::size_t j=0;j<n;++j) {\n     \
    \       const auto theta=std::numbers::pi_v<long double>*(static_cast<long double>(j)+0.5L)/n;\n\
    \            const auto t=std::cos(theta);\n            const auto v=f(std::lerp(a,b,(1+t)/2));\n\
    \            if (!std::isfinite(v)) throw std::invalid_argument(\"invalid Chebyshev\
    \ sample\");\n            out.c_[0]+=v/n;\n            // Sample tracks cos(k\
    \ theta) by the Chebyshev recurrence.\n            long double prev=1,curr=t;\n\
    \            for (std::size_t k=1;k<n;++k) {\n                out.c_[k]+=(v/n)*2*curr;\n\
    \                const auto next=2*t*curr-prev;\n                prev=curr;\n\
    \                curr=next;\n            }\n        }\n        for (const auto\
    \ c:out.c_)\n            if (!std::isfinite(c)) throw std::overflow_error(\"Chebyshev\
    \ coefficient overflow\");\n        return out;\n    }\n\n    long double evaluate(long\
    \ double x) const {\n        if (!(x>=a_&&x<=b_)) throw std::out_of_range(\"Chebyshev\
    \ evaluation outside interval\");\n        if (c_.empty()) return 0;\n       \
    \ const auto t=x==a_?-1.L:x==b_?1.L:(x-std::midpoint(a_,b_))/half_;\n        long\
    \ double next=0,next2=0;\n        for (std::size_t i=c_.size();i-->1;) {\n   \
    \         const auto value=c_[i]+2*t*next-next2;\n            next2=next;\n  \
    \          next=value;\n        }\n        return c_[0]+t*next-next2;\n    }\n\
    \n    ChebyshevSeries derivative() const {\n        if (c_.size()<=1) return {a_,b_,{}};\n\
    \        std::vector<long double> d(c_.size()-1);\n        long double next=0,next2=0;\n\
    \        for (std::size_t k=c_.size();k-->1;) {\n            d[k-1]=next2+2*static_cast<long\
    \ double>(k)*c_[k];\n            next2=next;\n            next=d[k-1];\n     \
    \   }\n        d[0]*=0.5L;\n        for (auto& v:d) v/=half_;\n        return\
    \ {a_,b_,std::move(d)};\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/ChebyshevSeries.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/math/ChebyshevSeries.hpp.html\n#include\
    \ <cmath>\n#include <cstddef>\n#include <numbers>\n#include <numeric>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\
    \nclass ChebyshevSeries {\n    long double a_,b_,half_;\n    std::vector<long\
    \ double> c_;\n\npublic:\n    // Coefficients of sum_k c[k] T_k(t), with t linearly\
    \ mapped from [a,b] to [-1,1].\n    ChebyshevSeries(long double a,long double\
    \ b,std::vector<long double> coefficients):\n        a_(a),b_(b),half_(std::midpoint(-a,b)),c_(std::move(coefficients))\
    \ {\n        if (!std::isfinite(a)||!std::isfinite(b)||!(a<b)||!(half_>0))\n \
    \           throw std::invalid_argument(\"invalid Chebyshev interval\");\n   \
    \     for (const auto c:c_)\n            if (!std::isfinite(c)) throw std::invalid_argument(\"\
    invalid Chebyshev coefficient\");\n    }\n\n    const auto& coefficients() const\
    \ noexcept { return c_; }\n\n    template<class F>\n    static ChebyshevSeries\
    \ interpolate(long double a,long double b,std::size_t n,F&& f) {\n        ChebyshevSeries\
    \ out(a,b,{});\n        if (!n) throw std::invalid_argument(\"need Chebyshev nodes\"\
    );\n        out.c_.resize(n);\n        for (std::size_t j=0;j<n;++j) {\n     \
    \       const auto theta=std::numbers::pi_v<long double>*(static_cast<long double>(j)+0.5L)/n;\n\
    \            const auto t=std::cos(theta);\n            const auto v=f(std::lerp(a,b,(1+t)/2));\n\
    \            if (!std::isfinite(v)) throw std::invalid_argument(\"invalid Chebyshev\
    \ sample\");\n            out.c_[0]+=v/n;\n            // Sample tracks cos(k\
    \ theta) by the Chebyshev recurrence.\n            long double prev=1,curr=t;\n\
    \            for (std::size_t k=1;k<n;++k) {\n                out.c_[k]+=(v/n)*2*curr;\n\
    \                const auto next=2*t*curr-prev;\n                prev=curr;\n\
    \                curr=next;\n            }\n        }\n        for (const auto\
    \ c:out.c_)\n            if (!std::isfinite(c)) throw std::overflow_error(\"Chebyshev\
    \ coefficient overflow\");\n        return out;\n    }\n\n    long double evaluate(long\
    \ double x) const {\n        if (!(x>=a_&&x<=b_)) throw std::out_of_range(\"Chebyshev\
    \ evaluation outside interval\");\n        if (c_.empty()) return 0;\n       \
    \ const auto t=x==a_?-1.L:x==b_?1.L:(x-std::midpoint(a_,b_))/half_;\n        long\
    \ double next=0,next2=0;\n        for (std::size_t i=c_.size();i-->1;) {\n   \
    \         const auto value=c_[i]+2*t*next-next2;\n            next2=next;\n  \
    \          next=value;\n        }\n        return c_[0]+t*next-next2;\n    }\n\
    \n    ChebyshevSeries derivative() const {\n        if (c_.size()<=1) return {a_,b_,{}};\n\
    \        std::vector<long double> d(c_.size()-1);\n        long double next=0,next2=0;\n\
    \        for (std::size_t k=c_.size();k-->1;) {\n            d[k-1]=next2+2*static_cast<long\
    \ double>(k)*c_[k];\n            next2=next;\n            next=d[k-1];\n     \
    \   }\n        d[0]*=0.5L;\n        for (auto& v:d) v/=half_;\n        return\
    \ {a_,b_,std::move(d)};\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/math/ChebyshevSeries.hpp
  requiredBy:
  - tests/daily_fraction_free_smooth_chebyshev.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/math/ChebyshevSeries.hpp
layout: document
title: "Chebyshev \u7D1A\u6570\u306E\u88DC\u9593\u30FB\u5FAE\u5206"
---

## 問題

有限区間と実数値関数に対して、指定個数の Chebyshev 節点で補間する多項式の係数・評価値と、その微分を求める。

## API

- `ChebyshevSeries(a,b,coefficients)`: 有限な $a<b$ で $[a,b]$ を $[-1,1]$ に写す。半区間幅が浮動小数点で正とならない場合も不正な区間とする。
  値を $\sum_k c_k T_k(t)$ として保持する。係数が空ならゼロ多項式。
- `interpolate(a,b,N,f)`: $N\ge1$。第一種 Chebyshev 多項式の根を区間に写し、そこを補間する。
- `coefficients()` / `evaluate(x)` / `derivative()`: 係数列への定数参照、区間内の評価値、
  元の座標 $x$ で微分した新しい級数。端点は評価できる。区間外または NaN の評価は `std::out_of_range`。

計算型は `long double`。不正な区間、節点数0、非有限な入力係数・標本値は `std::invalid_argument`。補間後の係数が非有限なら `std::overflow_error`。評価時の中間値や近似誤差の上界は検査・返却しない。
微分は入力関数そのものではなく補間多項式の微分を返す。節点が丸めで重ならない精度の区間を使う（実装は重複を検査しない）。

## 計算量

$N$ 係数の補間 $O(N^2)$ と $N$ 回の関数評価、保存 $O(N)$。
評価と微分係数の構築は各 $O(N)$。
補間は節点上での Chebyshev 基底の離散直交性を使う。

## 使用例

~~~cpp
#include "daily/math/ChebyshevSeries.hpp"
#include <cassert>
#include <cmath>
int main() {
    auto q=eez::daily::ChebyshevSeries::interpolate(0,2,4,[](long double x){return x*x;});
    assert(std::abs(q.derivative().evaluate(1.5L)-3)<1e-12L);
}
~~~
