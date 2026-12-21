---
data:
  _extendedDependsOn:
  - icon: ':question:'
    path: fast/convolution/ntt998.hpp
    title: ntt998
  - icon: ':x:'
    path: fast/fps/detail/fps998_inv.hpp
    title: fast/fps/detail/fps998_inv.hpp
  - icon: ':x:'
    path: fast/fps/detail/fps998_inv_ntt.hpp
    title: fast/fps/detail/fps998_inv_ntt.hpp
  - icon: ':x:'
    path: fast/fps/fps998.hpp
    title: "FPS \u9006\u5143\uFF08fast\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: benchmarks/fps_analytic998.cpp
    title: benchmarks/fps_analytic998.cpp
  - icon: ':warning:'
    path: tests/fast_analytic998.cpp
    title: tests/fast_analytic998.cpp
  _extendedVerifiedWith:
  - icon: ':x:'
    path: verify/verify-yosupo-fps/yosupo-fast-analytic-exp.test.cpp
    title: verify/verify-yosupo-fps/yosupo-fast-analytic-exp.test.cpp
  - icon: ':x:'
    path: verify/verify-yosupo-fps/yosupo-fast-analytic-log.test.cpp
    title: verify/verify-yosupo-fps/yosupo-fast-analytic-log.test.cpp
  - icon: ':x:'
    path: verify/verify-yosupo-fps/yosupo-fast-analytic-pow.test.cpp
    title: verify/verify-yosupo-fps/yosupo-fast-analytic-pow.test.cpp
  - icon: ':x:'
    path: verify/verify-yosupo-fps/yosupo-fast-analytic-sqrt.test.cpp
    title: verify/verify-yosupo-fps/yosupo-fast-analytic-sqrt.test.cpp
  _isVerificationFailed: true
  _pathExtension: hpp
  _verificationStatusIcon: ':x:'
  attributes:
    links:
    - https://github.com/28q/eezCPLibrary
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ fast/fps/Analytic998.hpp: line 2: #pragma once found in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary\n#pragma once\n#include\
    \ \"fps998.hpp\"\n#include <cstdint>\n#include <optional>\n#include <utility>\n\
    \nnamespace eez::fps998 {\n\ninline constexpr usize analytic_max_size=ntt998::max_ntt_size;\n\
    \nnamespace analytic_detail {\ninline void check(usize n) {\n    if(n>analytic_max_size)\
    \ throw std::length_error(\"analytic FPS precision exceeds 2^23\");\n}\n// All\
    \ indices are units. One inverse, two sequential sweeps.\ninline poly reciprocals(usize\
    \ n) {\n    poly r(n);\n    if(n<2)return r;\n    mint z=1;\n    for(usize i=1;i<n;++i){r[i]=z;z*=mint(i);}\n\
    \    z=z.inv();\n    for(usize i=n-1;i>0;--i){r[i]*=z;z*=mint(i);}\n    return\
    \ r;\n}\nusing terms=std::vector<std::pair<usize,mint>>;\ninline constexpr usize\
    \ sparse_cutoff=24;\ninline std::span<const mint> trim(std::span<const mint> f)\
    \ {\n    while(!f.empty() && f.back()==mint{}) f=f.first(f.size()-1);\n    return\
    \ f;\n}\ninline terms support(std::span<const mint> a,usize limit) {\n    terms\
    \ s;\n    for(usize j=1;j<a.size();++j) if(a[j]!=mint{}){\n        s.emplace_back(j,a[j]);\
    \ if(s.size()>limit)break;\n    }\n    return s;\n}\ninline poly sparse_exp(const\
    \ terms& s,usize n,const poly& reciproc) {\n    auto t=s;\n    for(auto& [j,x]:t)x*=mint(j);\n\
    \    poly g(n);g[0]=1;\n    for(usize i=1;i<n;++i){\n        mint sum{};\n   \
    \     for(auto [j,x]:t){if(j>i)break;sum+=x*g[i-j];}\n        g[i]=sum*reciproc[i];\n\
    \    }\n    return g;\n}\n// For g=f^alpha, f Dg=alpha g Df gives at output i\
    \ a term\n// (((alpha+1)*j-i)*f[j]/f[0])*g[i-j]. At i=j the weight is alpha*j*f[j]/f[0];\n\
    // update it by a subtraction per row, instead of multiplying by j inside the\
    \ loop.\ninline poly sparse_power(const terms& terms,usize n,mint alpha,mint scale,mint\
    \ inv_c,const poly& recip) {\n    struct term {usize j;mint x,w;};\n    std::vector<term>\
    \ s;s.reserve(terms.size());\n    for(auto [j,z]:terms){const auto x=z*inv_c;s.push_back({j,x,alpha*mint(j)*x});}\n\
    \    poly g(n);g[0]=scale;\n    for(usize i=1;i<n;++i){\n        mint sum{};\n\
    \        for(auto& v:s){if(v.j>i)break;sum+=v.w*g[i-v.j];v.w-=v.x;}\n        g[i]=sum*recip[i];\n\
    \    }\n    return g;\n}\ninline poly small_product(std::span<const mint> a,std::span<const\
    \ mint> b,usize n){\n    auto r=ntt998::convolution(a.first(std::min(n,a.size())),b.first(std::min(n,b.size())));\n\
    \    r.resize(n); return r;\n}\ninline poly exp_with(std::span<const mint> f,usize\
    \ n,const poly& reciproc) {\n    const auto sparse_limit=n<=64?n:sparse_cutoff;\n\
    \    auto s=support(f,sparse_limit);\n    if(s.size()<=sparse_limit)return sparse_exp(s,n,reciproc);\n\
    \    constexpr usize start=64;\n    auto g=sparse_exp(support(f.first(std::min(f.size(),start)),start),start,reciproc);\n\
    \    g.reserve(n);\n    // D=x d/dx. For a Newton lift only [m,m+t) of g*Df is\
    \ needed:\n    // Dg is zero there, and wraps in a length-2m cyclic product land\
    \ below m.\n    poly df(f.size());for(usize j=1;j<f.size();++j)df[j]=f[j]*mint(j);\n\
    \    ntt998::frequency_buffer G,T;\n    workspace iw;\n    for(usize m=start;m<n;m*=2)\
    \ {\n        const usize t=std::min(m,n-m),z=2*m;\n        poly e(t);\n      \
    \  if(t<=16) {\n            for(usize j=0;j<t;++j) {\n                const usize\
    \ v=m+j,hi=std::min(v,df.size()-1);\n                for(usize k=j+1;k<=hi;++k)e[j]+=df[k]*g[v-k];\n\
    \            }\n        } else {\n            ntt998::forward_to(g,G,z);\n   \
    \         ntt998::forward_to(std::span(df).first(std::min(df.size(),m+t)),T,z);\n\
    \            ntt998::pointwise_multiply(T,G);\n            poly full(m+t);ntt998::inverse_to(T,full);\n\
    \            std::copy_n(full.begin()+m,t,e.begin());\n        }\n        // e/g\
    \ = x^{-m}D(f-log(g)); integrate, then apply the high correction.\n        auto\
    \ h=inv(g,t,iw);\n        auto u=small_product(e,h,t);\n        for(usize j=0;j<t;++j)u[j]*=reciproc[m+j];\n\
    \        if(t<=m/2) {\n            auto v=small_product(g,u,t);\n            g.insert(g.end(),v.begin(),v.end());\n\
    \        } else {\n            ntt998::forward_to(u,T,z);\n            ntt998::pointwise_multiply(T,G);\n\
    \            g.resize(m+t);\n            ntt998::inverse_to(T,std::span(g).subspan(m,t));\n\
    \        }\n    }\n    return g;\n}\ninline poly log_with(std::span<const mint>\
    \ f,usize n,const poly& reciproc) {\n    auto s=support(f,n<=64?n:sparse_cutoff);\n\
    \    if(s.size()<=(n<=64?n:sparse_cutoff)){\n        // f D(log f)=Df. Keep coefficients\
    \ of D(log f) until the final division.\n        poly g(n);\n        for(usize\
    \ j=1;j<n;++j){\n            mint v=j<f.size()?mint(j)*f[j]:mint{};\n        \
    \    for(auto [k,x]:s){if(k>=j)break;v-=x*g[j-k];}\n            g[j]=v;\n    \
    \    }\n        for(usize j=1;j<n;++j)g[j]*=reciproc[j];\n        return g;\n\
    \    }\n    poly d(f.size()-1);\n    for(usize j=0;j<d.size();++j)d[j]=mint(j+1)*f[j+1];\n\
    \    auto r=small_product(d,inv(f,n-1),n-1);\n    r.resize(n);\n    for(usize\
    \ j=n-1;j>0;--j)r[j]=r[j-1]*reciproc[j];\n    r[0]=0; return r;\n}\n} // namespace\
    \ analytic_detail\n\n// Modulo 998244353, output exactly n coefficients (read\
    \ missing coefficients as zero).\ninline poly exp(std::span<const mint> f,usize\
    \ n) {\n    analytic_detail::check(n);if(!n)return {};\n    f=f.first(std::min(n,f.size()));\n\
    \    if(!f.empty() && f[0]!=mint{})throw std::invalid_argument(\"exp requires\
    \ constant 0\");\n    f=analytic_detail::trim(f);\n    if(f.empty()){poly r(n);r[0]=1;return\
    \ r;}\n    return analytic_detail::exp_with(f,n,analytic_detail::reciprocals(n));\n\
    }\ninline poly log(std::span<const mint> f,usize n) {\n    analytic_detail::check(n);if(!n)return\
    \ {};\n    f=f.first(std::min(n,f.size()));\n    if(f.empty() || f[0]!=mint(1))throw\
    \ std::invalid_argument(\"log requires constant 1\");\n    f=analytic_detail::trim(f);\n\
    \    if(f.size()==1)return poly(n);\n    return analytic_detail::log_with(f,n,analytic_detail::reciprocals(n));\n\
    }\ninline poly pow(std::span<const mint> f,std::uint64_t k,usize n) {\n    analytic_detail::check(n);if(!n)return\
    \ {};\n    if(!k){poly r(n);r[0]=1;return r;}\n    f=f.first(std::min(n,f.size()));\n\
    \    usize v=0;while(v<f.size() && f[v]==mint{})++v;\n    if(v==f.size() || (v\
    \ && k>(n-1)/v))return poly(n);\n    if(k==1){poly r(f.begin(),f.end());r.resize(n);return\
    \ r;}\n    const usize shift=v*static_cast<usize>(k),len=n-shift;\n    f=analytic_detail::trim(f.subspan(v,std::min(len,f.size()-v)));\n\
    \    if(f.size()==1 || mint(k)==mint{}){poly r(n);r[shift]=f[0].pow(k);return\
    \ r;}\n    if(k==2){auto r=ntt998::square(f);r.resize(len);r.insert(r.begin(),shift,mint{});return\
    \ r;}\n    const auto alpha=mint(k),scale=f[0].pow(k),inv_c=f[0].inv();\n    auto\
    \ reciproc=analytic_detail::reciprocals(len);\n    const auto cutoff=len<=64?len:analytic_detail::sparse_cutoff;\n\
    \    auto s=analytic_detail::support(f,cutoff);\n    poly g;\n    if(s.size()<=cutoff)\
    \ {\n        g=analytic_detail::sparse_power(s,len,alpha,scale,inv_c,reciproc);\n\
    \    } else {\n        poly a(f.begin(),f.end());\n        for(auto& x:a)x*=inv_c;\n\
    \        auto l=analytic_detail::log_with(a,len,reciproc);\n        for(auto&\
    \ x:l)x*=alpha;\n        g=analytic_detail::exp_with(l,len,reciproc);\n      \
    \  for(auto& x:g)x*=scale;\n    }\n    g.insert(g.begin(),shift,mint{});\n   \
    \ return g;\n}\n// Choose the sign of the first nonzero coefficient via a scalar\
    \ root callback.\ntemplate<class Root>\ninline std::optional<poly> sqrt(std::span<const\
    \ mint> f,usize n,Root root) {\n    analytic_detail::check(n);if(!n)return poly{};\n\
    \    f=analytic_detail::trim(f.first(std::min(n,f.size())));\n    usize v=0;while(v<f.size()\
    \ && f[v]==mint{})++v;\n    if(v==f.size())return poly(n);\n    if(v%2)return\
    \ std::nullopt;\n    auto c=root(f[v]);\n    if(!c || (*c)*(*c)!=f[v])return std::nullopt;\n\
    \    const usize len=n-v;\n    f=f.subspan(v);\n    const mint inv2=mint::raw((mint::MOD+1)/2);\n\
    \    if(f.size()==1){poly g(n);g[v/2]=*c;return g;}\n    if(len>64){\n       \
    \ auto terms=analytic_detail::support(f,analytic_detail::sparse_cutoff);\n   \
    \     if(terms.size()<=analytic_detail::sparse_cutoff){\n            auto g=analytic_detail::sparse_power(terms,len,inv2,*c,f[0].inv(),analytic_detail::reciprocals(len));\n\
    \            g.insert(g.begin(),v/2,mint{});g.resize(n);return g;\n        }\n\
    \    }\n    const mint inv2c=inv2*c->inv();\n    const usize base=std::min<usize>(64,len);\n\
    \    poly g;g.reserve(len);g.push_back(*c);\n    for(usize i=1;i<base;++i) {\n\
    \        mint a=i<f.size()?f[i]:mint{};\n        for(usize j=1;j<i;++j)a-=g[j]*g[i-j];\n\
    \        g.push_back(a*inv2c);\n    }\n    workspace iw;\n    while(g.size()<len)\
    \ {\n        const usize m=g.size(),t=std::min(len-m,m);\n        poly e(t);\n\
    \        // Only [m,m+t) of g^2 contributes to the Newton correction.\n      \
    \  if(t<=16) {\n            for(usize j=0;j<t;++j)\n                for(usize\
    \ k=j+1;k<m;++k)e[j]+=g[k]*g[m+j-k];\n        } else {\n            auto sq=ntt998::square(g);\n\
    \            for(usize j=0;j<t && m+j<sq.size();++j)e[j]=sq[m+j];\n        }\n\
    \        for(usize j=0;j<t;++j)e[j]=((m+j<f.size()?f[m+j]:mint{})-e[j])*inv2;\n\
    \        auto b=analytic_detail::small_product(e,inv(g,t,iw),t);\n        g.insert(g.end(),b.begin(),b.end());\n\
    \    }\n    g.insert(g.begin(),v/2,mint{});g.resize(n);return g;\n}\n} // namespace\
    \ eez::fps998\n"
  dependsOn:
  - fast/fps/fps998.hpp
  - fast/fps/detail/fps998_inv.hpp
  - fast/fps/detail/fps998_inv_ntt.hpp
  - fast/convolution/ntt998.hpp
  isVerificationFile: false
  path: fast/fps/Analytic998.hpp
  requiredBy:
  - benchmarks/fps_analytic998.cpp
  - tests/fast_analytic998.cpp
  timestamp: '2026-12-21 17:05:02+09:00'
  verificationStatus: LIBRARY_ALL_WA
  verifiedWith:
  - verify/verify-yosupo-fps/yosupo-fast-analytic-sqrt.test.cpp
  - verify/verify-yosupo-fps/yosupo-fast-analytic-log.test.cpp
  - verify/verify-yosupo-fps/yosupo-fast-analytic-exp.test.cpp
  - verify/verify-yosupo-fps/yosupo-fast-analytic-pow.test.cpp
documentation_of: fast/fps/Analytic998.hpp
layout: document
title: "\u5F62\u5F0F\u7684\u51AA\u7D1A\u6570\u306E\u6307\u6570\u30FB\u5BFE\u6570\u30FB\
  \u51AA\u30FB\u5E73\u65B9\u6839\uFF08fast\uFF09"
---

法 $p=998244353$ の係数列 $f$ と精度 $N$ に対して、
$\exp(f),\log(f),f^k,\sqrt f$ のいずれかを $x^N$ で打ち切って求める。

## API

名前空間は `eez::fps998`。入力は低次から並べた `std::span<const mint>`。
不足する係数は 0 とみなし、結果は常に長さ $N$ とする。

| 関数 | 条件・返り値 |
|:--|:--|
| `exp(f,N)` | $f(0)=0$。指数の係数列を返す。 |
| `log(f,N)` | $f(0)=1$。定数項が $0$ の対数を返す。 |
| `pow(f,k,N)` | `std::uint64_t` の指数 $k$。$k=0$ なら零級数に対しても $1$。 |
| `sqrt(f,N,root)` | $g^2\equiv f\pmod{x^N}$ の解を `std::optional<poly>` で返す。零級数の解には零級数を選ぶ。 |

`root(c)` は最初の非零係数 $c$ の希望する平方根を `std::optional<mint>` で返す関数。根の符号はその指定に従う。先頭次数が奇数、またはスカラーの根を取得・検証できない場合、`sqrt` は `std::nullopt` を返す。不定な高次係数は 0 とする。

$0\le N\le2^{23}$。長さ 0 は定数項を検査せず空の結果を返す。非零長での `exp` / `log` の定数項違反は `std::invalid_argument`、長さ上限を超えると `std::length_error`。
C++20、x86 の AVX2・BMI・BMI2・LZCNT・POPCNT など [fast NTT](../../fast/convolution/ntt998.hpp.html) と同じ命令セット・ビルド条件が必要。移植性が必要なら [daily の FPS](../../daily/fps/FPS.hpp.html) を使う。

~~~cpp
#include "fast/fps/Analytic998.hpp"
using namespace eez::fps998;
auto e = exp(poly{0, 1}, 4);     // [1, 1, 1/2, 1/6] (mod p)
auto l = log(poly{1, 1}, 4);     // [0, 1, -1/2, 1/3]
auto p = pow(poly{0, 1}, 3, 5);  // [0, 0, 0, 1, 0]
auto s = eez::fps998::sqrt(poly{1, 2, 1}, 3, [](mint c) -> std::optional<mint> {
    if (c == mint(1)) return mint(1); // この例では定数項 1 の枝 [1, 1, 0]
    return std::nullopt;
});
~~~

## 計算量と使い分け

$N\ge2$ の密な入力は時間 $O(N\log N)$、領域 $O(N)$。`pow` はさらにスカラー冪の $O(\log k)$（$k\ge2$）、`sqrt` はスカラー平方根 1 回を要する。スカラー冪が不要な場合や零級数は早期に返す。

- `exp` / `log` / `pow`：短い級数と非定数の非零項数 $s\le24$ は係数漸化式で計算する。後者は時間 $O(N(s+1))$。正の先頭次数をもつ `pow` は、まず次数のずれを取り除く。正規化後の疎な `sqrt` も $2^{-1}$ 乗用の同じ係数漸化式で計算する。
- 密な `exp` は $D=x\,d/dx$ として、既知の $g\equiv\exp(f)\pmod{x^m}$ から高次部の $gDf-Dg$ を長さ $2m$ の巡回積で取り出す。$g$ で割って積分し、得られた補正に $g$ を掛ける。倍精度への更新では $g$ の変換結果をこの二つの積で再利用する。
- `sqrt` は $(f-g^2)/(2g)$ の新しい係数だけを計算する。最後の段で追加する係数が 16 個以下なら必要な区間を直接走査し、不要な全長変換を避ける。

## 実測

Xeon Platinum 8573C、GCC 14.2、`-O3 -mavx2`。密な乱数入力、`pow` は $k=117$・定数項 1。3 実装を同じコアで交互に測定し、ウォームアップ後 7 回の中央値を採った。各出力は計測外で全係数を照合した。以下は $N=262144$、単位 ms。

| | fast | 同じ AVX 畳み込みを渡した汎用 FPS | portable daily |
|:--|--:|--:|--:|
| exp | 60.2 | 71.1 | 911.1 |
| log | 35.6 | 57.7 | 752.6 |
| pow | 82.6 | 111.1 | 1491.2 |
| sqrt | 36.4 | 71.4 | 1016.4 |

すべての長さで最速とは限らない。同じ条件の $N=65536$ の `pow` は fast 42.3 ms、同じ AVX 畳み込みの汎用版 34.2 ms、portable daily 539.3 ms だった。この一点を根拠にサイズ専用の分岐は設けていない。[測定コード](https://github.com/28q/eezCPLibrary/blob/main/benchmarks/fps_analytic998.cpp)・[他の長さの測定値](https://github.com/28q/eezCPLibrary/blob/main/benchmarks/results/fps_analytic998_xeon8573c.csv)。

疎入力は非零項の配置でも変わる。$N=4096$、定数項 1、非定数項 13 個・$k=117$ の交互測定では、密な経路を使った初版に対して、疎な冪の漸化式は 1036 → 162 µs（次数 1～13）、879 → 140 µs（等間隔に配置）。平方根はそれぞれ 393 → 142 µs、309 → 114 µs。疎な経路では、出力次数が一つ増えるごとに各項の重みを減算一回で更新する。測定コードには精度・反復回数・非定数項数・配置を渡せる（例：`./bench 4096 7 13 spread`）。

## Verify

Library Checker の [exp](https://judge.yosupo.jp/problem/exp_of_formal_power_series)、[log](https://judge.yosupo.jp/problem/log_of_formal_power_series)、[pow](https://judge.yosupo.jp/problem/pow_of_formal_power_series)、[sqrt](https://judge.yosupo.jp/problem/sqrt_of_formal_power_series) に対応する。平方根には符号の異なる正解がありうるため、例の出力と文字列を比べる代わりに公式 checker で検証できる。
