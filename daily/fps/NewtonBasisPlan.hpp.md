---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/newton_basis_plan.cpp
    title: tests/newton_basis_plan.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-fps/newton_basis_plan.test.cpp
    title: verify/verify-yosupo-fps/newton_basis_plan.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-fps/newton_stirling_first.test.cpp
    title: verify/verify-yosupo-fps/newton_stirling_first.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-fps/newton_stirling_second.test.cpp
    title: verify/verify-yosupo-fps/newton_stirling_second.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/fps/NewtonBasisPlan.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/fps/NewtonBasisPlan.hpp
  bundledCode: "#line 2 \"daily/fps/NewtonBasisPlan.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/fps/NewtonBasisPlan.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\ntemplate<class\
    \ T,class Convolve>\nclass NewtonBasisPlan {\n    using Poly=std::vector<T>;\n\
    \    using Span=std::span<const T>;\n    using S=std::size_t;\n    static constexpr\
    \ S cutoff=32;\n    S n_;\n    T zero_,one_;\n    [[no_unique_address]] Convolve\
    \ convolve_;\n    std::vector<Poly> product_;\n\n    Poly multiply(Span a,Span\
    \ b)const{\n        if(a.empty()||b.empty())return {};\n        const S lim=Poly().max_size();\n\
    \        if(b.size()>lim || a.size()>lim-(b.size()-1))\n            throw std::length_error(\"\
    Newton basis product too large\");\n        const S size=a.size()+b.size()-1;\n\
    \        if(std::min(a.size(),b.size())>cutoff){\n            Poly r=convolve_(a,b);\n\
    \            if(r.size()!=size)throw std::length_error(\"incorrect Newton basis\
    \ convolution length\");\n            return r;\n        }\n        Poly r(size,zero_);\n\
    \        for(S i=0;i<a.size();++i)for(S j=0;j<b.size();++j)\n            r[i+j]=r[i+j]+a[i]*b[j];\n\
    \        return r;\n    }\n    void build(S v,Span nodes){\n        if(nodes.size()==1){product_[v]={zero_-nodes[0],one_};return;}\n\
    \        const S m=nodes.size()/2;\n        build(2*v,nodes.first(m));build(2*v+1,nodes.subspan(m));\n\
    \        product_[v]=multiply(product_[2*v],product_[2*v+1]);\n    }\n    Poly\
    \ reciprocal(Span f,S size)const{\n        Poly h{one_};\n        while(h.size()<size){\n\
    \            const S k=h.size()+std::min(h.size(),size-h.size());\n          \
    \  auto r=multiply(h,f.first(std::min(k,f.size())));\n            r.resize(k,zero_);\n\
    \            for(T& x:r)x=zero_-x;\n            r[0]=r[0]+one_+one_;\n       \
    \     h=multiply(h,r);\n            h.resize(k,zero_);\n        }\n        return\
    \ h;\n    }\n    std::pair<Poly,Poly> divide(Span f,Span g)const{\n        const\
    \ S m=g.size()-1,n=f.size()-m;\n        if(std::min(m,n)<=cutoff){\n         \
    \   Poly a(f.begin(),f.end()),q(n,zero_);\n            for(S i=n;i--!=0;){\n \
    \               q[i]=a[i+m];\n                for(S j=0;j<m;++j)a[i+j]=a[i+j]-q[i]*g[j];\n\
    \            }\n            a.resize(m,zero_);\n            return {std::move(a),std::move(q)};\n\
    \        }\n        const Poly reversed_g(g.rbegin(),g.rbegin()+std::min(n,g.size()));\n\
    \        const Poly reversed_f(f.rbegin(),f.rbegin()+n);\n        auto q=multiply(reversed_f,reciprocal(reversed_g,n));\n\
    \        q.resize(n,zero_);std::reverse(q.begin(),q.end());\n        auto a=multiply(q,g.first(m));a.resize(m,zero_);\n\
    \        for(S i=0;i<m;++i)a[i]=f[i]-a[i];\n        return {std::move(a),std::move(q)};\n\
    \    }\n    void split(S v,Span f,S offset,Poly& out)const{\n        if(f.size()==1){out[offset]=f[0];return;}\n\
    \        auto [a,b]=divide(f,product_[2*v]);\n        split(2*v,a,offset,out);split(2*v+1,b,offset+a.size(),out);\n\
    \    }\n    Poly join(S v,Span f)const{\n        if(f.size()==1)return {f[0]};\n\
    \        const S m=f.size()/2;\n        auto a=join(2*v,f.first(m));\n       \
    \ auto b=multiply(product_[2*v],join(2*v+1,f.subspan(m)));\n        for(S i=0;i<m;++i)b[i]=b[i]+a[i];\n\
    \        return b;\n    }\n    Poly padded(Span f)const{\n        if(f.size()>n_)throw\
    \ std::invalid_argument(\"Newton basis input too long\");\n        Poly out(f.begin(),f.end());\n\
    \        out.resize(n_,zero_);\n        return out;\n    }\npublic:\n    NewtonBasisPlan(Span\
    \ nodes,T zero,T one,Convolve convolve,S max_nodes=4'000'000)\n        :n_(nodes.size()),zero_(std::move(zero)),one_(std::move(one)),convolve_(std::move(convolve)){\n\
    \        if(n_>max_nodes || n_>product_.max_size()/4 || n_>=Poly().max_size())\n\
    \            throw std::length_error(\"Newton basis node budget exceeded\");\n\
    \        if(n_){product_.resize(4*n_);build(1,nodes);}\n    }\n    S size()const{return\
    \ n_;}\n    Poly to_newton(Span coefficients)const{\n        auto f=padded(coefficients);\n\
    \        Poly out(n_,zero_);\n        if(n_)split(1,f,0,out);\n        return\
    \ out;\n    }\n    Poly to_monomial(Span coefficients)const{\n        auto f=padded(coefficients);\n\
    \        return n_?join(1,f):Poly{};\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/fps/NewtonBasisPlan.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/fps/NewtonBasisPlan.hpp.html\n#include\
    \ <algorithm>\n#include <cstddef>\n#include <span>\n#include <stdexcept>\n#include\
    \ <utility>\n#include <vector>\n\nnamespace eez::daily {\n\ntemplate<class T,class\
    \ Convolve>\nclass NewtonBasisPlan {\n    using Poly=std::vector<T>;\n    using\
    \ Span=std::span<const T>;\n    using S=std::size_t;\n    static constexpr S cutoff=32;\n\
    \    S n_;\n    T zero_,one_;\n    [[no_unique_address]] Convolve convolve_;\n\
    \    std::vector<Poly> product_;\n\n    Poly multiply(Span a,Span b)const{\n \
    \       if(a.empty()||b.empty())return {};\n        const S lim=Poly().max_size();\n\
    \        if(b.size()>lim || a.size()>lim-(b.size()-1))\n            throw std::length_error(\"\
    Newton basis product too large\");\n        const S size=a.size()+b.size()-1;\n\
    \        if(std::min(a.size(),b.size())>cutoff){\n            Poly r=convolve_(a,b);\n\
    \            if(r.size()!=size)throw std::length_error(\"incorrect Newton basis\
    \ convolution length\");\n            return r;\n        }\n        Poly r(size,zero_);\n\
    \        for(S i=0;i<a.size();++i)for(S j=0;j<b.size();++j)\n            r[i+j]=r[i+j]+a[i]*b[j];\n\
    \        return r;\n    }\n    void build(S v,Span nodes){\n        if(nodes.size()==1){product_[v]={zero_-nodes[0],one_};return;}\n\
    \        const S m=nodes.size()/2;\n        build(2*v,nodes.first(m));build(2*v+1,nodes.subspan(m));\n\
    \        product_[v]=multiply(product_[2*v],product_[2*v+1]);\n    }\n    Poly\
    \ reciprocal(Span f,S size)const{\n        Poly h{one_};\n        while(h.size()<size){\n\
    \            const S k=h.size()+std::min(h.size(),size-h.size());\n          \
    \  auto r=multiply(h,f.first(std::min(k,f.size())));\n            r.resize(k,zero_);\n\
    \            for(T& x:r)x=zero_-x;\n            r[0]=r[0]+one_+one_;\n       \
    \     h=multiply(h,r);\n            h.resize(k,zero_);\n        }\n        return\
    \ h;\n    }\n    std::pair<Poly,Poly> divide(Span f,Span g)const{\n        const\
    \ S m=g.size()-1,n=f.size()-m;\n        if(std::min(m,n)<=cutoff){\n         \
    \   Poly a(f.begin(),f.end()),q(n,zero_);\n            for(S i=n;i--!=0;){\n \
    \               q[i]=a[i+m];\n                for(S j=0;j<m;++j)a[i+j]=a[i+j]-q[i]*g[j];\n\
    \            }\n            a.resize(m,zero_);\n            return {std::move(a),std::move(q)};\n\
    \        }\n        const Poly reversed_g(g.rbegin(),g.rbegin()+std::min(n,g.size()));\n\
    \        const Poly reversed_f(f.rbegin(),f.rbegin()+n);\n        auto q=multiply(reversed_f,reciprocal(reversed_g,n));\n\
    \        q.resize(n,zero_);std::reverse(q.begin(),q.end());\n        auto a=multiply(q,g.first(m));a.resize(m,zero_);\n\
    \        for(S i=0;i<m;++i)a[i]=f[i]-a[i];\n        return {std::move(a),std::move(q)};\n\
    \    }\n    void split(S v,Span f,S offset,Poly& out)const{\n        if(f.size()==1){out[offset]=f[0];return;}\n\
    \        auto [a,b]=divide(f,product_[2*v]);\n        split(2*v,a,offset,out);split(2*v+1,b,offset+a.size(),out);\n\
    \    }\n    Poly join(S v,Span f)const{\n        if(f.size()==1)return {f[0]};\n\
    \        const S m=f.size()/2;\n        auto a=join(2*v,f.first(m));\n       \
    \ auto b=multiply(product_[2*v],join(2*v+1,f.subspan(m)));\n        for(S i=0;i<m;++i)b[i]=b[i]+a[i];\n\
    \        return b;\n    }\n    Poly padded(Span f)const{\n        if(f.size()>n_)throw\
    \ std::invalid_argument(\"Newton basis input too long\");\n        Poly out(f.begin(),f.end());\n\
    \        out.resize(n_,zero_);\n        return out;\n    }\npublic:\n    NewtonBasisPlan(Span\
    \ nodes,T zero,T one,Convolve convolve,S max_nodes=4'000'000)\n        :n_(nodes.size()),zero_(std::move(zero)),one_(std::move(one)),convolve_(std::move(convolve)){\n\
    \        if(n_>max_nodes || n_>product_.max_size()/4 || n_>=Poly().max_size())\n\
    \            throw std::length_error(\"Newton basis node budget exceeded\");\n\
    \        if(n_){product_.resize(4*n_);build(1,nodes);}\n    }\n    S size()const{return\
    \ n_;}\n    Poly to_newton(Span coefficients)const{\n        auto f=padded(coefficients);\n\
    \        Poly out(n_,zero_);\n        if(n_)split(1,f,0,out);\n        return\
    \ out;\n    }\n    Poly to_monomial(Span coefficients)const{\n        auto f=padded(coefficients);\n\
    \        return n_?join(1,f):Poly{};\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/fps/NewtonBasisPlan.hpp
  requiredBy:
  - tests/newton_basis_plan.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-fps/newton_stirling_second.test.cpp
  - verify/verify-yosupo-fps/newton_basis_plan.test.cpp
  - verify/verify-yosupo-fps/newton_stirling_first.test.cpp
documentation_of: daily/fps/NewtonBasisPlan.hpp
layout: document
title: "\u5358\u9805\u5F0F\u57FA\u5E95\u3068 Newton \u57FA\u5E95\u306E\u76F8\u4E92\
  \u5909\u63DB"
---

## 問題

固定した節点列と多項式の係数列に対して、単項式基底と Newton 基底の間で係数を変換する。

## API

- `NewtonBasisPlan<T,Convolve>(nodes,zero,one,convolve,max_nodes=4000000)`：
  固定した節点列を前処理します。順序が基底を決め、節点は重複しても構いません。
  第 $i$ 基底は $\prod_{j=0}^{i-1}(X-\mathrm{nodes}[j])$。節点数が予算を超えると `std::length_error`。
- `to_newton(coefficients)` は単項式基底から Newton 基底へ、
  `to_monomial(coefficients)` はその逆です。係数は低次順で、短い入力は末尾を0で埋めます。
  返値は常に節点数と同じ長さ。もっと長い係数列は、末尾の余分な項が0でも `std::invalid_argument`。節点数0なら空の係数列だけを受け付け、結果も空。`size()` で節点数を取得できます。
- T は単位元つき可換環です。除算・階乗・節点差の逆元は不要です。
  `convolve(a,b)` は const 呼び出し可能で、結果長を `a.size()+b.size()-1` とします。
  小さい積を直接計算することがある。実際に呼んだ畳み込みの結果長が異なる場合は `std::length_error`。

積木の左半分のモニック多項式で商と余りに分けて変換します。
逆方向では左半分の積と右側の係数多項式を掛け、左側を足します。
節点数 $N\ge2$ とし、多項式積の時間を $M(N)$ とする。準線形な積では構築・各変換は $O(M(N)\log N)$ 時間、積木の保存は $O(N\log N)$ 係数。$N\le1$ はいずれも定数。

節点 0,1,2,… を選ぶと下降階乗基底になり、第1種・第2種 Stirling 数は
それぞれ逆方向・順方向の特殊例です。

```cpp
#include <cassert>
#include "daily/convolution/ntt998.hpp"
#include "daily/fps/NewtonBasisPlan.hpp"
int main(){
    using namespace eez::daily;
    using ntt998::mint;
    const mint nodes[] = {1,1,2};
    const mint a[] = {1,-2,1};
    const NewtonBasisPlan<mint,decltype(&ntt998::convolution)> plan(nodes,0,1,ntt998::convolution);
    const auto b=plan.to_newton(a);
    assert(b[0]==0 && b[1]==0 && b[2]==1);
}
```
