---
data:
  _extendedDependsOn:
  - icon: ':question:'
    path: daily/convolution/ntt998.hpp
    title: "998244353 \u306E\u7573\u307F\u8FBC\u307F\uFF08daily\uFF09"
  - icon: ':x:'
    path: daily/fps/FPS.hpp
    title: "\u5F62\u5F0F\u7684\u51AA\u7D1A\u6570\u306E\u56DB\u5247\u6F14\u7B97\u30FB\
      \u5FAE\u7A4D\u5206\u30FB\u5DE8\u5927\u6307\u6570\u30FB\u591A\u9805\u5F0F\u9664\
      \u7B97"
  - icon: ':x:'
    path: daily/fps/FormalPowerSeries.hpp
    title: "\u5F62\u5F0F\u7684\u51AA\u7D1A\u6570\u306E\u9006\u5143\u30FB\u5BFE\u6570\
      \u30FB\u6307\u6570\u30FB\u51AA\u30FB\u5E73\u65B9\u6839"
  - icon: ':warning:'
    path: daily/fps/PolynomialTools.hpp
    title: "\u591A\u9805\u5F0F\u306E Half-GCD\u30FB\u5408\u540C\u5F0F\u3068 CRT\u30FB\
      \u5270\u4F59\u74B0\u306E\u51AA\u30FB\u6709\u7406\u6BCD\u95A2\u6570\u306E\u9023\
      \u7D9A\u9805\u3068\u7D2F\u4E57\u548C"
  - icon: ':x:'
    path: daily/fps/RationalFunctionCoefficient.hpp
    title: "\u6709\u7406\u6BCD\u95A2\u6570\u306E\u6307\u5B9A\u4FC2\u6570"
  - icon: ':x:'
    path: daily/fps/SparseFormalPowerSeries.hpp
    title: "\u975E\u96F6\u9805\u304C\u5C11\u306A\u3044\u5F62\u5F0F\u7684\u51AA\u7D1A\
      \u6570\u306E\u6F14\u7B97"
  - icon: ':x:'
    path: daily/fps/TaylorShift.hpp
    title: "\u591A\u9805\u5F0F\u306E\u5E73\u884C\u79FB\u52D5"
  - icon: ':question:'
    path: daily/math/Factor64.hpp
    title: "64\u30D3\u30C3\u30C8\u7D20\u6570\u5224\u5B9A\u30FB\u7D20\u56E0\u6570\u5206\
      \u89E3\u30FB\u7D04\u6570\u5217\u6319"
  - icon: ':x:'
    path: daily/math/ModularSquareRoots.hpp
    title: "\u5408\u6210\u6570\u3092\u542B\u3080\u6CD5\u3067\u306E\u5E73\u65B9\u6839"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_factored_partial_fractions.cpp
    title: tests/daily_factored_partial_fractions.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/
    - https://github.com/28q/eezCPLibrary/blob/main/docs/fps/FactoredPartialFractions.md
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/fps/FactoredPartialFractions.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// eez CP Library: https://28q.github.io/eezCPLibrary/\n// Guide: https://github.com/28q/eezCPLibrary/blob/main/docs/fps/FactoredPartialFractions.md\n\
    #pragma once\n#include \"PolynomialTools.hpp\"\n#include <bit>\n\nnamespace eez::daily::fps998\
    \ {\n\n// P / product_i B_i^e_i = polynomial + sum_i sum_{j=1}^{e_i} numerators[i][j-1]/B_i^j.\n\
    // B_i may be nonmonic or nonsquarefree; distinct B_i must be pairwise coprime.\n\
    class FactoredPartialFractionPlan {\npublic:\n    struct Factor { Series base;\
    \ usize order; };\n    struct Expansion { Series polynomial; std::vector<std::vector<Series>>\
    \ numerators; };\n    static constexpr usize max_degree = ntt998::max_size / 4\
    \ - 1;\n\nprivate:\n    struct Leaf {\n        usize order, degree;\n        std::vector<Series>\
    \ powers; // powers[b] = B^(2^b)\n        Series outside_inverse;\n    };\n  \
    \  std::vector<Leaf> leaves_;\n    std::vector<Series> products_{Series{},Series{1}};\n\
    \n    static Series rem(const Series& f,const Series& q) {\n        return f.size()<q.size()\
    \ ? f : f%q;\n    }\n    void build(usize v,usize l,usize r) {\n        if (r-l==1)\
    \ {\n            const auto& a=leaves_[l];\n            Series q{1};\n       \
    \     for (usize k=a.order;k;k&=k-1) q*=a.powers[std::countr_zero(k)];\n     \
    \       products_[v]=std::move(q);\n            return;\n        }\n        const\
    \ usize m=l+(r-l)/2;\n        build(2*v,l,m); build(2*v+1,m,r);\n        products_[v]=products_[2*v]*products_[2*v+1];\n\
    \    }\n    void cofactors(usize v,usize l,usize r,const Series& outside) {\n\
    \        if (r-l==1) {\n            auto inv=inv_mod(outside,products_[v]);\n\
    \            if (!inv) throw std::invalid_argument(\"partial fraction bases not\
    \ coprime\");\n            leaves_[l].outside_inverse=std::move(*inv);\n     \
    \       return;\n        }\n        const usize m=l+(r-l)/2;\n        for (usize\
    \ bit=0;bit<2;++bit) {\n            const usize u=2*v+bit;\n            const\
    \ auto& q=products_[u];\n            const auto t=rem(rem(outside,q)*rem(products_[u^1],q),q);\n\
    \            cofactors(u,bit?m:l,bit?r:m,t);\n        }\n    }\n    // f mod B^len,\
    \ coefficient of B^t goes to the pole order (order-t).\n    static void digits(const\
    \ Leaf& a,Series f,usize lo,usize len,std::vector<Series>& out) {\n        if\
    \ (f.empty()) return;\n        if (len==1 || f.size()<=a.degree) { out[a.order-1-lo]=std::move(f);\
    \ return; }\n        const usize h=std::bit_floor(len-1);\n        const auto&\
    \ q=a.powers[std::countr_zero(h)];\n        if (f.size()<q.size()) { digits(a,std::move(f),lo,h,out);\
    \ return; }\n        auto [high,low]=f.divmod(q);\n        digits(a,std::move(low),lo,h,out);\n\
    \        digits(a,std::move(high),lo+h,len-h,out);\n    }\n    void split(usize\
    \ v,usize l,usize r,const Series& f,Expansion& out) const {\n        if (r-l==1)\
    \ {\n            const auto& a=leaves_[l];\n            out.numerators[l].resize(a.order);\n\
    \            digits(a,rem(f*a.outside_inverse,products_[v]),0,a.order,out.numerators[l]);\n\
    \            return;\n        }\n        const usize m=l+(r-l)/2;\n        split(2*v,l,m,rem(f,products_[2*v]),out);\n\
    \        split(2*v+1,m,r,rem(f,products_[2*v+1]),out);\n    }\n\npublic:\n   \
    \ explicit FactoredPartialFractionPlan(std::span<const Factor> factors) {\n  \
    \      if (factors.size()>max_degree) throw std::length_error(\"partial fraction\
    \ factor count\");\n        usize total=0;\n        for (const auto& b:factors)\
    \ {\n            Series q=b.base;\n            q.trim();\n            if (q.size()<2\
    \ || !b.order) throw std::invalid_argument(\"invalid polynomial power\");\n  \
    \          const usize d=q.size()-1;\n            if (b.order>(max_degree-total)/d)\
    \ throw std::length_error(\"partial fraction degree\");\n            total+=d*b.order;\n\
    \            Leaf a{b.order,d,{std::move(q)},{}};\n            for (usize k=1;k<=b.order/2;k*=2)\
    \ {\n                auto t=a.powers.back()*a.powers.back();\n               \
    \ a.powers.push_back(std::move(t));\n            }\n            leaves_.push_back(std::move(a));\n\
    \        }\n        if (leaves_.empty()) return;\n        products_.resize(4*leaves_.size());\n\
    \        build(1,0,leaves_.size());\n        cofactors(1,0,leaves_.size(),Series{1});\n\
    \    }\n    const Series& denominator() const { return products_[1]; }\n    Expansion\
    \ decompose(Series p) const {\n        p.trim();\n        if (p.size()>max_degree+1)\
    \ throw std::length_error(\"partial fraction numerator degree\");\n        if\
    \ (leaves_.empty()) return {std::move(p),{}};\n        auto [poly,f]=p.divmod(denominator());\n\
    \        Expansion out{std::move(poly),std::vector<std::vector<Series>>(leaves_.size())};\n\
    \        split(1,0,leaves_.size(),f,out);\n        return out;\n    }\n};\n\n\
    } // namespace eez::daily::fps998\n"
  dependsOn:
  - daily/fps/PolynomialTools.hpp
  - daily/fps/FPS.hpp
  - daily/convolution/ntt998.hpp
  - daily/math/ModularSquareRoots.hpp
  - daily/math/Factor64.hpp
  - daily/fps/FormalPowerSeries.hpp
  - daily/fps/SparseFormalPowerSeries.hpp
  - daily/fps/TaylorShift.hpp
  - daily/fps/RationalFunctionCoefficient.hpp
  isVerificationFile: false
  path: daily/fps/FactoredPartialFractions.hpp
  requiredBy:
  - tests/daily_factored_partial_fractions.cpp
  timestamp: '2026-12-21 17:25:21+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/fps/FactoredPartialFractions.hpp
layout: document
title: "\u591A\u9805\u5F0F\u3079\u304D\u306E\u90E8\u5206\u5206\u6570\u5206\u89E3"
---

## 問題

互いに素な多項式 $B_i$、正の整数 $e_i$、分子 $P$ に対し、$P/\prod_i B_i^{e_i}$ の多項式部分 $H$ と部分分数の分子 $C_{i,j}$ を求める。

$$\frac{P}{\prod_i B_i^{e_i}}
  =H+\sum_i\sum_{j=1}^{e_i}\frac{C_{i,j}}{B_i^j},
  \qquad \deg C_{i,j}<\deg B_i.$$

係数体は $\mathbb F_{998244353}$。分母因子は入力で与える。一次式・モニック・既約に限らず、ひとつの因子の中に重根があってもよい。

## API

- `FactoredPartialFractionPlan(factors)`：各 `Factor{base, order}` に対して、分母積と各因子べきにおける余因子の逆元を前計算する。定数因子、次数ゼロのべき（`order == 0`）、互いに素でない因子対は `invalid_argument`。
- `denominator()`：元のスケーリングのままの分母積を参照で返す。因子が空なら $1$。
- `decompose(p)`：`polynomial` が $H$、`numerators[i][j-1]` が $C_{i,j}$。ゼロ多項式は空の係数列を返す。同一の分母に対し何回でも呼べる。

## 計算量

分母の次数を $D$、因子数を $K$、$N=\max(D,\deg P,2)$ とする。$M(n)$ は長さ $n$ の畳み込み時間。

- 構築：$D\ge2$ で $O(M(D)\log D)$ 時間。保存領域は $K\ge2$ で $O(D\log K)$、単一の因子では $O(D)$。
- 分解：$O(M(N)\log N)$ 時間。各葉で分子を $B_i$ 進展開して、べきごとの分子を取り出す。
- $D,\deg P\le 2^{21}-1$。上限を超える入力は `length_error`。末尾のゼロを落として判定する。

## 使用例

~~~cpp
#include "daily/fps/FactoredPartialFractions.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::fps998;
    using Plan = FactoredPartialFractionPlan;
    std::vector<Plan::Factor> f = { {Series{1,0,1},3}, {Series{0,1},2} };
    Plan plan(f);
    auto r = plan.decompose({0,0,1}); // x² / ((1+x²)³ x²)
    assert(r.polynomial.empty());
    assert(r.numerators[0][2] == Series{1}); // 1/(1+x²)³
    assert(r.numerators[1][0].empty());
}
~~~

[Library Checker の問題案 #505](https://github.com/yosupo06/library-checker-problems/issues/505) に対応する。公開ジャッジ問題ではない。
