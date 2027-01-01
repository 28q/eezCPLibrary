---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: fast/fps/MultivariateComposition.hpp
    title: "\u591A\u5909\u6570 FPS \u3078\u306E\u591A\u9805\u5F0F\u5408\u6210\u3068\
      \ Power Projection"
  - icon: ':warning:'
    path: tests/composition_plan.cpp
    title: tests/composition_plan.cpp
  - icon: ':warning:'
    path: tests/multivariate_composition.cpp
    title: tests/multivariate_composition.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-fps/yosupo-composition-of-formal-power-series-large.test.cpp
    title: verify/verify-yosupo-fps/yosupo-composition-of-formal-power-series-large.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-fps/yosupo-compositional-inverse-of-formal-power-series-large.test.cpp
    title: verify/verify-yosupo-fps/yosupo-compositional-inverse-of-formal-power-series-large.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/fps/CompositionPlan.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/fps/CompositionPlan.hpp
  bundledCode: "#line 2 \"fast/fps/CompositionPlan.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/fps/CompositionPlan.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <climits>\n#include <cstddef>\n\
    #include <stdexcept>\n#include <type_traits>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::fast {\n\nnamespace composition_detail {\ntemplate<class F,class\
    \ Conv>\nstd::vector<F> product(Conv& conv,const std::vector<F>& a,const std::vector<F>&\
    \ b) {\n    auto p = conv(a,b);\n    if (p.size() != a.size()+b.size()-1)\n  \
    \      throw std::invalid_argument(\"CompositionPlan product length\");\n    return\
    \ p;\n}\n} // namespace composition_detail\n\n// Composition with a fixed inner\
    \ g, and its exact transpose. The ring may\n// have positive characteristic or\
    \ zero divisors. g(0) must be zero.\ntemplate<class F,class Conv>\nclass CompositionPlan\
    \ {\n    static_assert(!std::is_same_v<F,bool>, \"use a ring type\");\n    using\
    \ Vec = std::vector<F>;\n    Conv conv_;\n    int n_, N_;\n    // At height h,\
    \ store Q = 1 + y*q with deg_x q < h and deg_y q < N/h.\n    // The coefficient\
    \ of x^i y^j in q lives at j*h+i.\n    std::vector<Vec> levels_;\n\n    Vec product(const\
    \ Vec& a,const Vec& b) {\n        return composition_detail::product(conv_,a,b);\n\
    \    }\n    // Split f(x,y) = e(x^2,y) + x*o(x^2,y). The y stride h prevents\n\
    \    // interference between coefficient rows in all products below.\n    Vec\
    \ parity(const Vec& f,int h,int bit) const {\n        Vec a(N_-h/2,F(0));\n  \
    \      for (int b=0; b<N_; b+=h)\n            for (int j=0; j<h/2; ++j) a[b+j]\
    \ = f[b+2*j+bit];\n        return a;\n    }\n    Vec reduce(const Vec& q,int h)\
    \ {\n        Vec e = parity(q,h,0), o = parity(q,h,1);\n        Vec a = product(e,e),\
    \ b = product(o,o);\n        Vec z(N_,F(0));\n        // (Q(x)Q(-x)-1)/y = 2e\
    \ + y(e^2-x^2 o^2).\n        for (int i=0; i<N_; i+=h/2) for (int j=0; j<h/2;\
    \ ++j) {\n            if (2*i<N_) z[i+j] = e[2*i+j]+e[2*i+j];\n            if\
    \ (i) {\n                int t = 2*i-h+j;\n                z[i+j] = z[i+j]+a[t];\n\
    \                if (j) z[i+j] = z[i+j]-b[t-1];\n            }\n        }\n  \
    \      return z;\n    }\n    Vec descend(const Vec& p,const Vec& q,int h) {\n\
    \        auto pe = parity(p,h,0), po = parity(p,h,1);\n        auto a = product(po,parity(q,h,0));\n\
    \        auto b = product(pe,parity(q,h,1));\n        Vec z(N_,F(0));\n      \
    \  // The odd part of P(x)Q(-x) is po + y(po*e - pe*o).\n        for (int i=0;\
    \ i<N_; i+=h/2) for (int j=0; j<h/2; ++j) {\n            if (2*i<N_) z[i+j] =\
    \ po[2*i+j];\n            if (i) {\n                int t = 2*i-h+j;\n       \
    \         z[i+j] = z[i+j]+a[t]-b[t];\n            }\n        }\n        return\
    \ z;\n    }\n    Vec ascend(const Vec& w,const Vec& q,int h) {\n        // Transpose\
    \ the product part: drop y^0, reverse the remaining\n        // weights in both\
    \ coordinates and convolve with the same kernels.\n        Vec rev(2*N_-h-h/2,F(0));\n\
    \        for (int i=h/2; i<N_; i+=h/2)\n            for (int j=0; j<h/2; ++j)\
    \ rev[2*N_-2*i-h/2-1-j] = w[i+j];\n        auto a = product(rev,parity(q,h,0));\n\
    \        auto b = product(rev,parity(q,h,1));\n        Vec z(N_,F(0));\n     \
    \   for (int i=0; i<N_; i+=h) for (int j=0; j<h/2; ++j) {\n            int t =\
    \ 2*N_-h-h/2-1-i-j;\n            z[i+2*j] = F(0)-b[t];\n            z[i+2*j+1]\
    \ = w[i/2+j]+a[t];\n        }\n        return z;\n    }\n\npublic:\n    CompositionPlan(const\
    \ Vec& inner, Conv convolution) : conv_(std::move(convolution)) {\n        if\
    \ (inner.size()>INT_MAX/8) throw std::length_error(\"CompositionPlan size\");\n\
    \        n_ = int(inner.size());\n        N_ = int(std::bit_ceil(unsigned(n_)));\n\
    \        if (n_ && !(inner[0] == F(0))) throw std::invalid_argument(\"CompositionPlan\
    \ constant\");\n        if (N_ == 1) return;\n        Vec q(N_,F(0));\n      \
    \  for (int i=0; i<n_; ++i) q[i] = F(0)-inner[i];\n        levels_.push_back(std::move(q));\n\
    \        for (int h=N_; h>2; h/=2) levels_.push_back(reduce(levels_.back(),h));\n\
    \    }\n    int size() const { return n_; }\n\n    // Output k is the dot product\
    \ of weight with g^k mod x^n.\n    Vec project(const Vec& weight) {\n        if\
    \ (weight.size()!=std::size_t(n_)) throw std::invalid_argument(\"CompositionPlan\
    \ weight\");\n        Vec p(N_,F(0));\n        std::reverse_copy(weight.begin(),weight.end(),p.end()-n_);\n\
    \        int h = N_;\n        for (const auto& q : levels_) {\n            p =\
    \ descend(p,q,h);\n            h /= 2;\n        }\n        return Vec(p.begin(),p.begin()+n_);\n\
    \    }\n    Vec compose(const Vec& outer) {\n        if (outer.size()!=std::size_t(n_))\
    \ throw std::invalid_argument(\"CompositionPlan outer\");\n        auto w = outer;\n\
    \        w.resize(N_,F(0));\n        int h = 1;\n        for (auto it=levels_.rbegin();\
    \ it!=levels_.rend(); ++it) {\n            h *= 2;\n            w = ascend(w,*it,h);\n\
    \        }\n        return Vec(w.rbegin(),w.rbegin()+n_);\n    }\n};\n\ntemplate<class\
    \ F,class Conv>\nCompositionPlan(const std::vector<F>&,Conv) -> CompositionPlan<F,Conv>;\n\
    \n// The caller supplies the inverse of f[1]. No division by a coefficient\n//\
    \ index, and no restriction on the characteristic, is needed.\ntemplate<class\
    \ F,class Conv>\nstd::vector<F> revert_series(const std::vector<F>& f, F inverse_linear,\
    \ Conv convolution) {\n    using Vec = std::vector<F>;\n    if (f.size()<2 ||\
    \ !(f[0] == F(0)) || !(f[1]*inverse_linear == F(1)))\n        throw std::invalid_argument(\"\
    revert_series linear term\");\n    if (f.size()>INT_MAX/8) throw std::length_error(\"\
    revert_series size\");\n    int n = int(f.size());\n    Vec g{F(0),inverse_linear};\n\
    \    for (int m=2; m<n; m*=2) {\n        int t = std::min(2*m,n);\n        g.resize(t,F(0));\n\
    \        Vec h = CompositionPlan(g,convolution).compose(Vec(f.begin(),f.begin()+t));\n\
    \        // H = f(g)-x = lambda*x^m + ... . By the chain rule, modulo x^m,\n \
    \       // 1/f'(g) = g'*(1-m*lambda*x^(m-1)). Keep that last correction.\n   \
    \     Vec dg;\n        dg.reserve(m-1);\n        for (int i=1; i<m; ++i) dg.push_back(g[i]*F(i));\n\
    \        Vec d = composition_detail::product(convolution,Vec(h.begin()+m,h.end()),dg);\n\
    \        for (int i=m; i<t && i-m<int(d.size()); ++i) g[i] = F(0)-d[i-m];\n  \
    \      if (t == 2*m) g[t-1] = g[t-1]+F(m)*h[m]*h[m]*g[1];\n    }\n    return g;\n\
    }\n\n} // namespace eez::fast\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/fps/CompositionPlan.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/fps/CompositionPlan.hpp.html\n#include\
    \ <algorithm>\n#include <bit>\n#include <climits>\n#include <cstddef>\n#include\
    \ <stdexcept>\n#include <type_traits>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::fast {\n\nnamespace composition_detail {\ntemplate<class F,class\
    \ Conv>\nstd::vector<F> product(Conv& conv,const std::vector<F>& a,const std::vector<F>&\
    \ b) {\n    auto p = conv(a,b);\n    if (p.size() != a.size()+b.size()-1)\n  \
    \      throw std::invalid_argument(\"CompositionPlan product length\");\n    return\
    \ p;\n}\n} // namespace composition_detail\n\n// Composition with a fixed inner\
    \ g, and its exact transpose. The ring may\n// have positive characteristic or\
    \ zero divisors. g(0) must be zero.\ntemplate<class F,class Conv>\nclass CompositionPlan\
    \ {\n    static_assert(!std::is_same_v<F,bool>, \"use a ring type\");\n    using\
    \ Vec = std::vector<F>;\n    Conv conv_;\n    int n_, N_;\n    // At height h,\
    \ store Q = 1 + y*q with deg_x q < h and deg_y q < N/h.\n    // The coefficient\
    \ of x^i y^j in q lives at j*h+i.\n    std::vector<Vec> levels_;\n\n    Vec product(const\
    \ Vec& a,const Vec& b) {\n        return composition_detail::product(conv_,a,b);\n\
    \    }\n    // Split f(x,y) = e(x^2,y) + x*o(x^2,y). The y stride h prevents\n\
    \    // interference between coefficient rows in all products below.\n    Vec\
    \ parity(const Vec& f,int h,int bit) const {\n        Vec a(N_-h/2,F(0));\n  \
    \      for (int b=0; b<N_; b+=h)\n            for (int j=0; j<h/2; ++j) a[b+j]\
    \ = f[b+2*j+bit];\n        return a;\n    }\n    Vec reduce(const Vec& q,int h)\
    \ {\n        Vec e = parity(q,h,0), o = parity(q,h,1);\n        Vec a = product(e,e),\
    \ b = product(o,o);\n        Vec z(N_,F(0));\n        // (Q(x)Q(-x)-1)/y = 2e\
    \ + y(e^2-x^2 o^2).\n        for (int i=0; i<N_; i+=h/2) for (int j=0; j<h/2;\
    \ ++j) {\n            if (2*i<N_) z[i+j] = e[2*i+j]+e[2*i+j];\n            if\
    \ (i) {\n                int t = 2*i-h+j;\n                z[i+j] = z[i+j]+a[t];\n\
    \                if (j) z[i+j] = z[i+j]-b[t-1];\n            }\n        }\n  \
    \      return z;\n    }\n    Vec descend(const Vec& p,const Vec& q,int h) {\n\
    \        auto pe = parity(p,h,0), po = parity(p,h,1);\n        auto a = product(po,parity(q,h,0));\n\
    \        auto b = product(pe,parity(q,h,1));\n        Vec z(N_,F(0));\n      \
    \  // The odd part of P(x)Q(-x) is po + y(po*e - pe*o).\n        for (int i=0;\
    \ i<N_; i+=h/2) for (int j=0; j<h/2; ++j) {\n            if (2*i<N_) z[i+j] =\
    \ po[2*i+j];\n            if (i) {\n                int t = 2*i-h+j;\n       \
    \         z[i+j] = z[i+j]+a[t]-b[t];\n            }\n        }\n        return\
    \ z;\n    }\n    Vec ascend(const Vec& w,const Vec& q,int h) {\n        // Transpose\
    \ the product part: drop y^0, reverse the remaining\n        // weights in both\
    \ coordinates and convolve with the same kernels.\n        Vec rev(2*N_-h-h/2,F(0));\n\
    \        for (int i=h/2; i<N_; i+=h/2)\n            for (int j=0; j<h/2; ++j)\
    \ rev[2*N_-2*i-h/2-1-j] = w[i+j];\n        auto a = product(rev,parity(q,h,0));\n\
    \        auto b = product(rev,parity(q,h,1));\n        Vec z(N_,F(0));\n     \
    \   for (int i=0; i<N_; i+=h) for (int j=0; j<h/2; ++j) {\n            int t =\
    \ 2*N_-h-h/2-1-i-j;\n            z[i+2*j] = F(0)-b[t];\n            z[i+2*j+1]\
    \ = w[i/2+j]+a[t];\n        }\n        return z;\n    }\n\npublic:\n    CompositionPlan(const\
    \ Vec& inner, Conv convolution) : conv_(std::move(convolution)) {\n        if\
    \ (inner.size()>INT_MAX/8) throw std::length_error(\"CompositionPlan size\");\n\
    \        n_ = int(inner.size());\n        N_ = int(std::bit_ceil(unsigned(n_)));\n\
    \        if (n_ && !(inner[0] == F(0))) throw std::invalid_argument(\"CompositionPlan\
    \ constant\");\n        if (N_ == 1) return;\n        Vec q(N_,F(0));\n      \
    \  for (int i=0; i<n_; ++i) q[i] = F(0)-inner[i];\n        levels_.push_back(std::move(q));\n\
    \        for (int h=N_; h>2; h/=2) levels_.push_back(reduce(levels_.back(),h));\n\
    \    }\n    int size() const { return n_; }\n\n    // Output k is the dot product\
    \ of weight with g^k mod x^n.\n    Vec project(const Vec& weight) {\n        if\
    \ (weight.size()!=std::size_t(n_)) throw std::invalid_argument(\"CompositionPlan\
    \ weight\");\n        Vec p(N_,F(0));\n        std::reverse_copy(weight.begin(),weight.end(),p.end()-n_);\n\
    \        int h = N_;\n        for (const auto& q : levels_) {\n            p =\
    \ descend(p,q,h);\n            h /= 2;\n        }\n        return Vec(p.begin(),p.begin()+n_);\n\
    \    }\n    Vec compose(const Vec& outer) {\n        if (outer.size()!=std::size_t(n_))\
    \ throw std::invalid_argument(\"CompositionPlan outer\");\n        auto w = outer;\n\
    \        w.resize(N_,F(0));\n        int h = 1;\n        for (auto it=levels_.rbegin();\
    \ it!=levels_.rend(); ++it) {\n            h *= 2;\n            w = ascend(w,*it,h);\n\
    \        }\n        return Vec(w.rbegin(),w.rbegin()+n_);\n    }\n};\n\ntemplate<class\
    \ F,class Conv>\nCompositionPlan(const std::vector<F>&,Conv) -> CompositionPlan<F,Conv>;\n\
    \n// The caller supplies the inverse of f[1]. No division by a coefficient\n//\
    \ index, and no restriction on the characteristic, is needed.\ntemplate<class\
    \ F,class Conv>\nstd::vector<F> revert_series(const std::vector<F>& f, F inverse_linear,\
    \ Conv convolution) {\n    using Vec = std::vector<F>;\n    if (f.size()<2 ||\
    \ !(f[0] == F(0)) || !(f[1]*inverse_linear == F(1)))\n        throw std::invalid_argument(\"\
    revert_series linear term\");\n    if (f.size()>INT_MAX/8) throw std::length_error(\"\
    revert_series size\");\n    int n = int(f.size());\n    Vec g{F(0),inverse_linear};\n\
    \    for (int m=2; m<n; m*=2) {\n        int t = std::min(2*m,n);\n        g.resize(t,F(0));\n\
    \        Vec h = CompositionPlan(g,convolution).compose(Vec(f.begin(),f.begin()+t));\n\
    \        // H = f(g)-x = lambda*x^m + ... . By the chain rule, modulo x^m,\n \
    \       // 1/f'(g) = g'*(1-m*lambda*x^(m-1)). Keep that last correction.\n   \
    \     Vec dg;\n        dg.reserve(m-1);\n        for (int i=1; i<m; ++i) dg.push_back(g[i]*F(i));\n\
    \        Vec d = composition_detail::product(convolution,Vec(h.begin()+m,h.end()),dg);\n\
    \        for (int i=m; i<t && i-m<int(d.size()); ++i) g[i] = F(0)-d[i-m];\n  \
    \      if (t == 2*m) g[t-1] = g[t-1]+F(m)*h[m]*h[m]*g[1];\n    }\n    return g;\n\
    }\n\n} // namespace eez::fast\n"
  dependsOn: []
  isVerificationFile: false
  path: fast/fps/CompositionPlan.hpp
  requiredBy:
  - tests/composition_plan.cpp
  - tests/multivariate_composition.cpp
  - fast/fps/MultivariateComposition.hpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-fps/yosupo-compositional-inverse-of-formal-power-series-large.test.cpp
  - verify/verify-yosupo-fps/yosupo-composition-of-formal-power-series-large.test.cpp
documentation_of: fast/fps/CompositionPlan.hpp
layout: document
title: "\u5F62\u5F0F\u7684\u51AA\u7D1A\u6570\u306E\u5408\u6210\u30FB\u51AA\u5C04\u5F71\
  \u30FB\u5408\u6210\u9006\u5143"
---

定数項が 0 の形式的冪級数 $$g$$ を固定し、別の級数との合成と、合成写像の転置を同じ前計算で求める。合成逆級数にも対応。素数法だけでなく、可換環（標数 2 や零因子を含む法など）上で使える。

## API

名前空間は `eez::fast`。配列は定数項から順に係数を格納し、長さ $$n$$ は法 $$x^n$$ を表す。

- `CompositionPlan(g,convolution)`: 内側の級数 $$g$$ の前処理。`g[0]==0` が必要。空も可。
- `plan.size()`, `plan.compose(f)`: 固定長 $$n$$、および $$f(g(x))\bmod x^n$$。$$f$$ も同じ長さ。
- `plan.project(w)`: 係数 $$k$$ は $$\sum_{i=0}^{n-1} w_i[x^i]g(x)^k$$。$$w$$ も長さ $$n$$。ベクトルの内積について $$\langle\texttt{compose}(f),w\rangle=\langle f,\texttt{project}(w)\rangle$$。
- `revert_series(f,inverse_linear,convolution)`: $$f(g)=x\bmod x^n$$ となる $$g$$ を返す。$$n\ge2$$、$$f_0=0$$、$$f_1$$ は単元（逆元を呼び出し側で渡す）。他の係数や整数で割らない。
- 型 $$F$$ は厳密な可換環（`bool` は不可）。整数からの構築（0、1、係数添字を含む）、等値、加法、減法、乗法が必要。畳み込みは二つの非空ベクトルに対する普通の線形畳み込みを、末尾の 0 も含めてちょうど $$\lvert a\rvert+\lvert b\rvert-1$$ 項返す。ヘッダー自体は NTT に依存しない。
- 係数数が `INT_MAX/8` を超える場合は `std::length_error`。実際の上限は畳み込みの最大長とメモリで決まる（内部の積の長さは丸めた長さの 3 倍未満）。定数項・長さ・逆元・畳み込みの戻り値長が不正なら `std::invalid_argument`。

```cpp
#include "fast/fps/CompositionPlan.hpp"
#include <cassert>
struct Z8 {
    int v;
    explicit Z8(int x):v(x&7){}
    bool operator==(const Z8&)const=default;
    Z8 operator+(Z8 b)const{return Z8(v+b.v);}
    Z8 operator-(Z8 b)const{return Z8(v-b.v);}
    Z8 operator*(Z8 b)const{return Z8(v*b.v);}
};
int main(){
    using V=std::vector<Z8>;
    const auto conv=[](const V& a,const V& b){
        V c(a.size()+b.size()-1,Z8(0));
        for(size_t i=0;i<a.size();++i)for(size_t j=0;j<b.size();++j)c[i+j]=c[i+j]+a[i]*b[j];
        return c;
    };
    V g{Z8(0),Z8(1),Z8(1),Z8(0)};
    eez::fast::CompositionPlan plan(g,conv);
    assert((plan.compose({Z8(2),Z8(3),Z8(4),Z8(5)})==V{Z8(2),Z8(3),Z8(7),Z8(5)}));
    assert((plan.project({Z8(1),Z8(2),Z8(3),Z8(4)})==V{Z8(1),Z8(5),Z8(3),Z8(4)}));
    assert((eez::fast::revert_series(g,Z8(1),conv)==V{Z8(0),Z8(1),Z8(7),Z8(2)}));
}
```

## 仕組み

Yasunori Kinoshita・Baitian Li の [Power Series Composition in Near-Linear Time](https://arxiv.org/abs/2404.05177) の Graeffe 反復を使う。$$n$$ を次の 2 冪 $$N$$ に丸め、$$P(x)=\sum_i w_i x^{N-1-i}$$、$$Q(x,y)=1-yg(x)$$ と置く。$$P/Q$$ の $$x^{N-1}y^k$$ 係数が転置の $$k$$ 番目。分子・分母を $$Q(-x,y)$$ で同時に掛けると分母は偶数次に限られる。求める $$x$$ の次数は奇数なので分子の奇数次だけを取り、分母の偶数次とともに指数を半分にする。この反復で $$x$$ の次数が 0 になる。$$Q$$ の $$x$$ 定数項は常に 1 なので、最後の分子からそのまま答えが得られる。

段階の $$x$$ 幅を $$h$$ とすると、$$y$$ の係数行を間隔 $$h$$ で詰める。偶・奇を分けた積では各 $$x$$ 行幅が半分になるため、積の行が干渉せず普通の一変数畳み込みに帰着する。$$Q=1+yq$$、$$q=e(x^2,y)+xo(x^2,y)$$ なら、分母の積から定数 1 を除いて $$y$$ で形式的に因数を外した部分は $$2e+y(e^2-x^2o^2)$$。奇数次の分子も和・積・切り出しだけで求まる。2 で割って偶奇を分けないので標数 2 でも正しい。段階ごとの分子変換は線形で、畳み込み部分の転置は係数順を反転した相関として同じ畳み込みで実装する。段階を逆順に転置すると通常の合成になる。

逆級数は長さを倍にする Newton 更新。近似 $$g$$ が $$x^m$$ まで正しいとき、$$H=f(g)-x$$ と置けば補正は $$-H/f'(g)$$。連鎖律より $$f'(g)g'=1+H'$$。$$H=\lambda x^m+\cdots$$ なので $$(1+H')^{-1}=1-m\lambda x^{m-1}\bmod x^m$$。これより補正は $$-Hg'+m\lambda^2g_1 x^{2m-1}\bmod x^{2m}$$。最上位項の補正も行い、係数添字による割り算は一切しない。

最大畳み込み長 $$L=O(N)$$、畳み込み時間 $$M(L)$$ として、構築・合成・転置は各 $$O(M(L)\log N)$$、保持は $$O(N\log N)$$ と畳み込みの作業領域。通常の準線形畳み込みでは倍増各段階の合計も同程度なので逆級数は同じ漸近上界。内側級数が同じなら前処理を使い回せる。

## 実測と verify

Linux / GCC / C++20 `-O3 -mno-avx -mno-avx2`、mod 998244353 の portable NTT、3 試行の中央値。32 項×150 回では再利用時の合成 3.63 ms、打ち切り Horner 1.57 ms。1,024 項では構築 2.53 ms、合成 6.90 ms 対 Horner 281 ms、転置 3.57 ms 対直接累乗 273 ms（各結果一致）。8,192 項の同じ内側級数・合成 8 回は構築 39.2 ms＋0.827 秒 対毎回再構築 1.07 秒。内側が $$g=x$$ ならコピーで済み、8,192 項×5 回で両写像のコピー計 0.0363 ms 対、汎用合成 0.431 秒＋転置 0.216 秒。小さい問題や単項には専用法が有利。

131,072 項は構築 1.05 秒、合成 2.90 秒、転置 1.50 秒、**二種類の逆級数の計算合計** 12.7 秒（検証配列込み約 39 MiB）。合成・転置は独立な閉形式のサンプルと内積で、逆級数は有理級数と二次式の全係数を独立な式で確認した。

Library Checker の [Composition of Formal Power Series (Large)](https://judge.yosupo.jp/problem/composition_of_formal_power_series_large) 32 ケースと [Compositional Inverse of Formal Power Series (Large)](https://judge.yosupo.jp/problem/compositional_inverse_of_formal_power_series_large) 28 ケースをローカル照合。転置や一般環は独立の直接累乗・係数再帰で検証する。
