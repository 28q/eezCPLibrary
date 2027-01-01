---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/euler_product.cpp
    title: tests/euler_product.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-other/yosupo-partition-function.test.cpp
    title: verify/verify-yosupo-other/yosupo-partition-function.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-other/yosupo-sharp-p-subset-sum.test.cpp
    title: verify/verify-yosupo-other/yosupo-sharp-p-subset-sum.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/fps/EulerProduct.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/fps/EulerProduct.hpp
  bundledCode: "#line 2 \"fast/fps/EulerProduct.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/fps/EulerProduct.hpp.html\n\
    #include <algorithm>\n#include <climits>\n#include <cstddef>\n#include <cstdint>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::fast\
    \ {\n\n// Capped Euler products G=product_i (1+z+...+z^cap)^multiplicity,\n//\
    \ z=x^weight, in an exact field with n! nonzero, modulo x^(n+1).\n// Conv computes\
    \ a full linear convolution of nonempty vectors.\ntemplate<class F,class Conv>\n\
    class EulerProduct {\npublic:\n    struct Factor { int weight; std::uint64_t cap;\
    \ F multiplicity; };\n    struct Response { F multiplicity, usage; };\n\nprivate:\n\
    \    using V=std::vector<F>;\n    int n_;\n    std::vector<Factor> factors_;\n\
    \    Conv conv_;\n    V inv_, g_;\n\n    static V inverses(int n) {\n        if\
    \ (n<0) throw std::invalid_argument(\"EulerProduct negative degree\");\n     \
    \   if (n>INT_MAX/4) throw std::length_error(\"EulerProduct degree\");\n     \
    \   V a(n+1,F(1));\n        for (int i=1;i<=n;++i) a[i]=a[i-1]*F(i);\n       \
    \ if (a[n]==F(0)) throw std::domain_error(\"EulerProduct characteristic\");\n\
    \        F x=a[n].inv();\n        for (int i=n;i>0;--i) {\n            a[i]=a[i-1]*x;\n\
    \            x=x*F(i);\n        }\n        return a;\n    }\n    static V product(const\
    \ V& a,const V& b,const Conv& conv) {\n        V c=conv(a,b);\n        if (c.size()!=a.size()+b.size()-1)\n\
    \            throw std::invalid_argument(\"EulerProduct convolution length\");\n\
    \        return c;\n    }\n    // Extend g*h=1 mod x^k to precision s<=2k.\n \
    \   static void extend(const V& g,V& h,int s,const Conv& conv) {\n        int\
    \ k=int(h.size());\n        V r=product(V(g.begin(),g.begin()+s),h,conv);\n  \
    \      V t=product(V(r.begin()+k,r.begin()+s),h,conv);\n        for (int i=0;i<s-k;++i)\
    \ h.push_back(F(0)-t[i]);\n    }\n    // Return 0 for a cutoff outside the truncation,\
    \ without overflowing cap+1.\n    int cutoff(const Factor& f) const {\n      \
    \  if (f.cap>=std::uint64_t(n_/f.weight)) return 0;\n        return f.weight*(int(f.cap)+1);\n\
    \    }\n    void build() {\n        V logd(n_+1,F(0));\n        for (const auto&\
    \ f : factors_) {\n            if (f.weight<=0) throw std::invalid_argument(\"\
    EulerProduct weight\");\n            if (f.weight>n_) continue;\n            int\
    \ b=cutoff(f);\n            logd[f.weight]=logd[f.weight]+f.multiplicity;\n  \
    \          if (b) logd[b]=logd[b]-f.multiplicity;\n        }\n        // Turn\
    \ unbounded exponents into x G'/G by a divisor sum.\n        for (int d=n_;d>0;--d)\
    \ {\n            F z=F(d)*logd[d];\n            logd[d]=z;\n            for (int\
    \ i=d+d;i<=n_;i+=d) logd[i]=logd[i]+z;\n        }\n        g_.assign(1,F(1));\n\
    \        V inverse(1,F(1));\n        for (int k=1;k<=n_;) {\n            int s=std::min(2*k,n_+1);\n\
    \            // Residual H*g-x*g' vanishes below k. Above k, g is\n          \
    \  // truncated, so the residual is exactly the tail of H*g.\n            V r=product(V(logd.begin(),logd.begin()+s),g_,conv_);\n\
    \            V delta=product(V(r.begin()+k,r.begin()+s),inverse,conv_);\n    \
    \        delta.resize(s-k,F(0));\n            for (int i=k;i<s;++i) delta[i-k]=delta[i-k]*inv_[i];\n\
    \            V tail=product(delta,g_,conv_);\n            g_.insert(g_.end(),tail.begin(),tail.begin()+(s-k));\n\
    \            if (s<=n_) extend(g_,inverse,s,conv_);\n            k=s;\n      \
    \  }\n    }\n\npublic:\n    EulerProduct(int n,std::vector<Factor> factors,Conv\
    \ conv)\n        : n_(n), factors_(std::move(factors)), conv_(std::move(conv)),\
    \ inv_(inverses(n)) {\n        build();\n    }\n\n    const V& coefficients()\
    \ const { return g_; }\n\n    // Derivatives of reward dot G w.r.t. each multiplicity\
    \ and each\n    // marking variable z -> t_i z evaluated at t_i=1, respectively.\n\
    \    std::vector<Response> pullback(const V& reward) const {\n        if (reward.size()!=g_.size())\
    \ throw std::invalid_argument(\"EulerProduct reward size\");\n        V corr=product(V(reward.rbegin(),reward.rend()),g_,conv_);\n\
    \        V count(n_+1,F(0)), log(n_+1,F(0));\n        for (int d=1;d<=n_;++d)\
    \ {\n            for (int j=1,i=d;i<=n_;i+=d,++j) {\n                const F&\
    \ z=corr[n_-i];\n                count[d]=count[d]+z;\n                log[d]=log[d]+z*inv_[j];\n\
    \            }\n        }\n        std::vector<Response> result;\n        result.reserve(factors_.size());\n\
    \        for (const auto& f : factors_) {\n            int w=f.weight;\n     \
    \       if (w>n_) {\n                result.push_back({F(0),F(0)});\n        \
    \        continue;\n            }\n            int b=cutoff(f);\n            result.push_back({log[w]-log[b],f.multiplicity*(count[w]-F(b/w)*count[b])});\n\
    \        }\n        return result;\n    }\n\n    // Normalized inverse transform:\
    \ G=product_d (1-x^d)^(-a[d]).\n    // Returns n+1 entries, including a[0]=0,\
    \ not the original capped list.\n    static V factorize(const V& g,const Conv&\
    \ conv) {\n        if (g.empty() || !(g[0]==F(1))) throw std::invalid_argument(\"\
    EulerProduct constant\");\n        if (g.size()-1>INT_MAX/4) throw std::length_error(\"\
    EulerProduct degree\");\n        int n=int(g.size())-1;\n        V inv=inverses(n);\n\
    \        V h(1,F(1));\n        for (int k=1;k<=n;k*=2) extend(g,h,std::min(2*k,n+1),conv);\n\
    \        V a=g;\n        for (int i=0;i<=n;++i) a[i]=a[i]*F(i);\n        a=product(a,h,conv);\n\
    \        a.resize(n+1,F(0));\n        for (int d=1;d<=n;++d) {\n            for\
    \ (int j=d+d;j<=n;j+=d) a[j]=a[j]-a[d];\n            a[d]=a[d]*inv[d];\n     \
    \   }\n        return a;\n    }\n};\n\n} // namespace eez::fast\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/fps/EulerProduct.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/fps/EulerProduct.hpp.html\n#include\
    \ <algorithm>\n#include <climits>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::fast {\n\
    \n// Capped Euler products G=product_i (1+z+...+z^cap)^multiplicity,\n// z=x^weight,\
    \ in an exact field with n! nonzero, modulo x^(n+1).\n// Conv computes a full\
    \ linear convolution of nonempty vectors.\ntemplate<class F,class Conv>\nclass\
    \ EulerProduct {\npublic:\n    struct Factor { int weight; std::uint64_t cap;\
    \ F multiplicity; };\n    struct Response { F multiplicity, usage; };\n\nprivate:\n\
    \    using V=std::vector<F>;\n    int n_;\n    std::vector<Factor> factors_;\n\
    \    Conv conv_;\n    V inv_, g_;\n\n    static V inverses(int n) {\n        if\
    \ (n<0) throw std::invalid_argument(\"EulerProduct negative degree\");\n     \
    \   if (n>INT_MAX/4) throw std::length_error(\"EulerProduct degree\");\n     \
    \   V a(n+1,F(1));\n        for (int i=1;i<=n;++i) a[i]=a[i-1]*F(i);\n       \
    \ if (a[n]==F(0)) throw std::domain_error(\"EulerProduct characteristic\");\n\
    \        F x=a[n].inv();\n        for (int i=n;i>0;--i) {\n            a[i]=a[i-1]*x;\n\
    \            x=x*F(i);\n        }\n        return a;\n    }\n    static V product(const\
    \ V& a,const V& b,const Conv& conv) {\n        V c=conv(a,b);\n        if (c.size()!=a.size()+b.size()-1)\n\
    \            throw std::invalid_argument(\"EulerProduct convolution length\");\n\
    \        return c;\n    }\n    // Extend g*h=1 mod x^k to precision s<=2k.\n \
    \   static void extend(const V& g,V& h,int s,const Conv& conv) {\n        int\
    \ k=int(h.size());\n        V r=product(V(g.begin(),g.begin()+s),h,conv);\n  \
    \      V t=product(V(r.begin()+k,r.begin()+s),h,conv);\n        for (int i=0;i<s-k;++i)\
    \ h.push_back(F(0)-t[i]);\n    }\n    // Return 0 for a cutoff outside the truncation,\
    \ without overflowing cap+1.\n    int cutoff(const Factor& f) const {\n      \
    \  if (f.cap>=std::uint64_t(n_/f.weight)) return 0;\n        return f.weight*(int(f.cap)+1);\n\
    \    }\n    void build() {\n        V logd(n_+1,F(0));\n        for (const auto&\
    \ f : factors_) {\n            if (f.weight<=0) throw std::invalid_argument(\"\
    EulerProduct weight\");\n            if (f.weight>n_) continue;\n            int\
    \ b=cutoff(f);\n            logd[f.weight]=logd[f.weight]+f.multiplicity;\n  \
    \          if (b) logd[b]=logd[b]-f.multiplicity;\n        }\n        // Turn\
    \ unbounded exponents into x G'/G by a divisor sum.\n        for (int d=n_;d>0;--d)\
    \ {\n            F z=F(d)*logd[d];\n            logd[d]=z;\n            for (int\
    \ i=d+d;i<=n_;i+=d) logd[i]=logd[i]+z;\n        }\n        g_.assign(1,F(1));\n\
    \        V inverse(1,F(1));\n        for (int k=1;k<=n_;) {\n            int s=std::min(2*k,n_+1);\n\
    \            // Residual H*g-x*g' vanishes below k. Above k, g is\n          \
    \  // truncated, so the residual is exactly the tail of H*g.\n            V r=product(V(logd.begin(),logd.begin()+s),g_,conv_);\n\
    \            V delta=product(V(r.begin()+k,r.begin()+s),inverse,conv_);\n    \
    \        delta.resize(s-k,F(0));\n            for (int i=k;i<s;++i) delta[i-k]=delta[i-k]*inv_[i];\n\
    \            V tail=product(delta,g_,conv_);\n            g_.insert(g_.end(),tail.begin(),tail.begin()+(s-k));\n\
    \            if (s<=n_) extend(g_,inverse,s,conv_);\n            k=s;\n      \
    \  }\n    }\n\npublic:\n    EulerProduct(int n,std::vector<Factor> factors,Conv\
    \ conv)\n        : n_(n), factors_(std::move(factors)), conv_(std::move(conv)),\
    \ inv_(inverses(n)) {\n        build();\n    }\n\n    const V& coefficients()\
    \ const { return g_; }\n\n    // Derivatives of reward dot G w.r.t. each multiplicity\
    \ and each\n    // marking variable z -> t_i z evaluated at t_i=1, respectively.\n\
    \    std::vector<Response> pullback(const V& reward) const {\n        if (reward.size()!=g_.size())\
    \ throw std::invalid_argument(\"EulerProduct reward size\");\n        V corr=product(V(reward.rbegin(),reward.rend()),g_,conv_);\n\
    \        V count(n_+1,F(0)), log(n_+1,F(0));\n        for (int d=1;d<=n_;++d)\
    \ {\n            for (int j=1,i=d;i<=n_;i+=d,++j) {\n                const F&\
    \ z=corr[n_-i];\n                count[d]=count[d]+z;\n                log[d]=log[d]+z*inv_[j];\n\
    \            }\n        }\n        std::vector<Response> result;\n        result.reserve(factors_.size());\n\
    \        for (const auto& f : factors_) {\n            int w=f.weight;\n     \
    \       if (w>n_) {\n                result.push_back({F(0),F(0)});\n        \
    \        continue;\n            }\n            int b=cutoff(f);\n            result.push_back({log[w]-log[b],f.multiplicity*(count[w]-F(b/w)*count[b])});\n\
    \        }\n        return result;\n    }\n\n    // Normalized inverse transform:\
    \ G=product_d (1-x^d)^(-a[d]).\n    // Returns n+1 entries, including a[0]=0,\
    \ not the original capped list.\n    static V factorize(const V& g,const Conv&\
    \ conv) {\n        if (g.empty() || !(g[0]==F(1))) throw std::invalid_argument(\"\
    EulerProduct constant\");\n        if (g.size()-1>INT_MAX/4) throw std::length_error(\"\
    EulerProduct degree\");\n        int n=int(g.size())-1;\n        V inv=inverses(n);\n\
    \        V h(1,F(1));\n        for (int k=1;k<=n;k*=2) extend(g,h,std::min(2*k,n+1),conv);\n\
    \        V a=g;\n        for (int i=0;i<=n;++i) a[i]=a[i]*F(i);\n        a=product(a,h,conv);\n\
    \        a.resize(n+1,F(0));\n        for (int d=1;d<=n;++d) {\n            for\
    \ (int j=d+d;j<=n;j+=d) a[j]=a[j]-a[d];\n            a[d]=a[d]*inv[d];\n     \
    \   }\n        return a;\n    }\n};\n\n} // namespace eez::fast\n"
  dependsOn: []
  isVerificationFile: false
  path: fast/fps/EulerProduct.hpp
  requiredBy:
  - tests/euler_product.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-other/yosupo-sharp-p-subset-sum.test.cpp
  - verify/verify-yosupo-other/yosupo-partition-function.test.cpp
documentation_of: fast/fps/EulerProduct.hpp
layout: document
title: "\u6709\u9650 Euler \u7A4D\u306E\u4FC2\u6570\u30FB\u6307\u6570\u611F\u5EA6\u30FB\
  \u9078\u629E\u500B\u6570\u306E\u7DCF\u548C"
---

<!-- eez:problem-statement -->

## 問題

### 与えられるもの

- 品物の種類ごとに重み w と個数上限 c が与えられます。基本の因子は 1+x^w+…+x^(wc) です。

### 求めるもの

- 全因子の積を次数 n まで求めます。係数は合計重み別の組合せ数です。
- 各係数に報酬を付ける場合は、品物の種類ごとの選択個数の報酬付き総和も求められます。

## 制約（適用条件）

- 正確な体を使い、n! が可逆であること（正標数なら標数 > n）。
- 報酬付きの選択個数は、重み w を掛けた値ではありません。指数感度とは別の出力です。

## API

- `eez::fast::EulerProduct<F,Conv>(n,factors,conv)`。 `Factor{weight,cap,multiplicity}` は $w_i,c_i,a_i$ に対応。 $n\ge0$、$w_i>0$、$c_i$ は `std::uint64_t`（`UINT64_MAX` 可）、$a_i$ は体の元で、非負整数に限らない。 $w_i>n$ の因子は打ち切り範囲で 1。
- `coefficients()` は長さ $n+1$ の低次順係数（const 参照）。`pullback(reward)` は同長の低次順報酬に対し、因子と同じ順序で `Response{multiplicity,usage}` を返す。
- `multiplicity` は各因子の指数の微分 $\langle\mathrm{reward},G\log S_i\rangle$。 `usage` は因子内の $x^{w_i}$ を $t_i x^{w_i}$ に置き換えた $t_i=1$ での微分。整数の多重度ならそのグループの**選択個数**の報酬付き総和で、重み $w_i$ 倍はしない。形式的には $\langle\mathrm{reward},G a_i(\sum_j j x^{jw_i})/S_i\rangle$ 。
- `static factorize(coeff,conv)` は定数項 1 の級数を、打ち切り範囲で一意の無制限 Euler 積 $\prod_{d=1}^n(1-x^d)^{-e_d}$ に変換する。返り値は長さ $n+1$、$e_0=0$。元の有限因子リストの逆変換ではない。
- 正確な体で整数からの構築、加減乗算・等値比較・非零元の逆元が必要。 $n!$ は可逆（従って正標数なら $n$ より大きい）。 `Conv` は const 呼び出しできる全長線形積。形・重み・定数項・乗算結果の長さが不正なら `std::invalid_argument`、$n>\texttt{INT_MAX}/4$ は `std::length_error`、標数条件違反は `std::domain_error`。

```cpp
#include "fast/fps/EulerProduct.hpp"
#include "daily/convolution/ntt998.hpp"
#include <cassert>

int main() {
    using F=eez::daily::ntt998::mint;
    using V=std::vector<F>;
    const auto conv=[](const V& x,const V& y){
        return eez::daily::ntt998::convolution(x,y);
    };
    using P=eez::fast::EulerProduct<F,decltype(conv)>;
    P p(4, { {1,2,F(1)}, {2,1,F(1)} },conv);
    assert((p.coefficients()==V{1,1,2,1,1}));
    auto r=p.pullback({0,0,0,0,1});
    assert(r[0].usage==F(2) && r[1].usage==F(1));
}
```

## 原理

$S_i=(1-x^{w_i(c_i+1)})/(1-x^{w_i})$ なので、分母の指数に $a_i$、カットオフの分子には $-a_i$ を加える。カットオフが打ち切り範囲外であれば先に除外するため、`cap+1` のオーバーフローを起こさない。まとめた指数 $e_d$ から対数微分 $$H=xG'/G$$ を倍数への篩で求める。定数項は 1 とし、Newton 倍化で $$H G-xG'$$ の高次残差を逆級数で割り、次数で割ってから $G$ を掛け戻して修正する。

逆変換は $H$ を計算後、約数和 $H_d=\sum_{j\mid d}j e_j$ を低次順に引き去り、$d$ で割る。この三角構造と $n!$ の可逆性が一意性を保証する。感度では報酬を反転した線形畳み込みで全ての $\langle\mathrm{reward},Gx^j\rangle$ を求める。ログの係数では倍数の項を $j$ で割って加算し、選択数のマークでは指数微分の $j$ が除数を打ち消す。分子側のカットオフではマーク変数による微分に $c_i+1$ が掛かる。

## 計算量

$M(n)$ は畳み込み時間、$m$ は因子数です。$M(n)/n$ が非減少とします。

- 構築・感度：$O(M(n)+n\log n+m)$。
- 逆変換：$O(M(n)+n\log n)$。
- 領域：$O(n+m)$ に加え、畳み込みが使う作業領域。

## 検証・計測

独立 2,200 例で有限・無制限因子、指数感度と選択数、逆変換を検証。Library Checker は Partition Function 11 件・#P Subset Sum 24 件の通常の係数だけをローカルで照合した。オンライン提出はしていない。

Linux GCC 14 C++20 `-O3 -mno-avx -mno-avx2`、3 シード中央値。次数 60,000・小重み 10,000 因子は構築 0.116 秒、独立なスライド DP 0.733 秒、感度 0.0226 秒（ピーク約 4.9 MiB）。広い重み 2,000 因子・次数 50,000 は構築 0.113 秒 対 DP 0.0962 秒、単一因子・次数 100,000 は 0.179 秒 対 0.000110 秒。少数・疎な因子では専用法が速い。
