---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_fornberg_stencil.cpp
    title: tests/daily_fornberg_stencil.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/math/FornbergStencil.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/math/FornbergStencil.hpp
  bundledCode: "#line 2 \"daily/math/FornbergStencil.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/FornbergStencil.hpp.html\n\
    #include <algorithm>\n#include <cmath>\n#include <concepts>\n#include <cstddef>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\n// Derivative weights of the interpolating polynomial at a fixed point\
    \ on distinct nodes.\ntemplate<class Field>\nclass FornbergStencil {\n    std::vector<std::vector<Field>>\
    \ weights_;\n\n    static void check_finite(const Field& x) {\n        if constexpr\
    \ (std::floating_point<Field>)\n            if (!std::isfinite(x)) throw std::overflow_error(\"\
    finite-difference weight or gap overflow\");\n    }\n\npublic:\n    FornbergStencil(std::span<const\
    \ Field> nodes,Field point,std::size_t order) {\n        const auto n=nodes.size();\n\
    \        if (!n||order>=n) throw std::invalid_argument(\"finite-difference stencil\
    \ order\");\n        if constexpr (std::floating_point<Field>) {\n           \
    \ if (!std::isfinite(point)||std::any_of(nodes.begin(),nodes.end(),[](Field x){return\
    \ !std::isfinite(x);}))\n                throw std::invalid_argument(\"nonfinite\
    \ stencil node\");\n        }\n        weights_.assign(order+1,std::vector<Field>(n));\n\
    \        weights_[0][0]=Field{1};\n        Field previous=nodes[0]-point;\n  \
    \      check_finite(previous);\n        for (std::size_t i=1;i<n;++i) {\n    \
    \        const Field shift=nodes[i]-point;\n            check_finite(shift);\n\
    \            Field ratio{1};\n            const auto top=std::min(i,order);\n\
    \            for (std::size_t j=0;j<i;++j) {\n                const Field gap=nodes[i]-nodes[j];\n\
    \                if (gap==Field{}) throw std::invalid_argument(\"repeated stencil\
    \ node\");\n                check_finite(gap);\n                if (j+1<i) ratio=ratio*((nodes[i-1]-nodes[j])/gap);\n\
    \                else {\n                    // Build the new column from the\
    \ old last column before overwriting it.\n                    for (std::size_t\
    \ k=top;k>0;--k)\n                        weights_[k][i]=ratio*(Field(k)*weights_[k-1][j]-previous*weights_[k][j])/gap;\n\
    \                    weights_[0][i]=ratio*((Field{}-previous)*weights_[0][j])/gap;\n\
    \                }\n                for (std::size_t k=top;k>0;--k)\n        \
    \            weights_[k][j]=(shift*weights_[k][j]-Field(k)*weights_[k-1][j])/gap;\n\
    \                weights_[0][j]=shift*weights_[0][j]/gap;\n            }\n   \
    \         previous=shift;\n        }\n        if constexpr (std::floating_point<Field>)\n\
    \            for (const auto& row:weights_) for (const auto& x:row) check_finite(x);\n\
    \    }\n\n    std::size_t size() const noexcept { return weights_.front().size();\
    \ }\n    std::size_t max_order() const noexcept { return weights_.size()-1; }\n\
    \n    std::span<const Field> weights(std::size_t derivative) const {\n       \
    \ if (derivative>max_order()) throw std::out_of_range(\"finite-difference order\
    \ outside stencil\");\n        return weights_[derivative];\n    }\n\n    Field\
    \ apply(std::span<const Field> samples,std::size_t derivative) const {\n     \
    \   if (samples.size()!=size()) throw std::invalid_argument(\"finite-difference\
    \ sample count\");\n        const auto w=weights(derivative);\n        Field result{};\n\
    \        for (std::size_t i=0;i<size();++i) result=result+w[i]*samples[i];\n \
    \       return result;\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/FornbergStencil.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/math/FornbergStencil.hpp.html\n#include\
    \ <algorithm>\n#include <cmath>\n#include <concepts>\n#include <cstddef>\n#include\
    \ <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\n\
    // Derivative weights of the interpolating polynomial at a fixed point on distinct\
    \ nodes.\ntemplate<class Field>\nclass FornbergStencil {\n    std::vector<std::vector<Field>>\
    \ weights_;\n\n    static void check_finite(const Field& x) {\n        if constexpr\
    \ (std::floating_point<Field>)\n            if (!std::isfinite(x)) throw std::overflow_error(\"\
    finite-difference weight or gap overflow\");\n    }\n\npublic:\n    FornbergStencil(std::span<const\
    \ Field> nodes,Field point,std::size_t order) {\n        const auto n=nodes.size();\n\
    \        if (!n||order>=n) throw std::invalid_argument(\"finite-difference stencil\
    \ order\");\n        if constexpr (std::floating_point<Field>) {\n           \
    \ if (!std::isfinite(point)||std::any_of(nodes.begin(),nodes.end(),[](Field x){return\
    \ !std::isfinite(x);}))\n                throw std::invalid_argument(\"nonfinite\
    \ stencil node\");\n        }\n        weights_.assign(order+1,std::vector<Field>(n));\n\
    \        weights_[0][0]=Field{1};\n        Field previous=nodes[0]-point;\n  \
    \      check_finite(previous);\n        for (std::size_t i=1;i<n;++i) {\n    \
    \        const Field shift=nodes[i]-point;\n            check_finite(shift);\n\
    \            Field ratio{1};\n            const auto top=std::min(i,order);\n\
    \            for (std::size_t j=0;j<i;++j) {\n                const Field gap=nodes[i]-nodes[j];\n\
    \                if (gap==Field{}) throw std::invalid_argument(\"repeated stencil\
    \ node\");\n                check_finite(gap);\n                if (j+1<i) ratio=ratio*((nodes[i-1]-nodes[j])/gap);\n\
    \                else {\n                    // Build the new column from the\
    \ old last column before overwriting it.\n                    for (std::size_t\
    \ k=top;k>0;--k)\n                        weights_[k][i]=ratio*(Field(k)*weights_[k-1][j]-previous*weights_[k][j])/gap;\n\
    \                    weights_[0][i]=ratio*((Field{}-previous)*weights_[0][j])/gap;\n\
    \                }\n                for (std::size_t k=top;k>0;--k)\n        \
    \            weights_[k][j]=(shift*weights_[k][j]-Field(k)*weights_[k-1][j])/gap;\n\
    \                weights_[0][j]=shift*weights_[0][j]/gap;\n            }\n   \
    \         previous=shift;\n        }\n        if constexpr (std::floating_point<Field>)\n\
    \            for (const auto& row:weights_) for (const auto& x:row) check_finite(x);\n\
    \    }\n\n    std::size_t size() const noexcept { return weights_.front().size();\
    \ }\n    std::size_t max_order() const noexcept { return weights_.size()-1; }\n\
    \n    std::span<const Field> weights(std::size_t derivative) const {\n       \
    \ if (derivative>max_order()) throw std::out_of_range(\"finite-difference order\
    \ outside stencil\");\n        return weights_[derivative];\n    }\n\n    Field\
    \ apply(std::span<const Field> samples,std::size_t derivative) const {\n     \
    \   if (samples.size()!=size()) throw std::invalid_argument(\"finite-difference\
    \ sample count\");\n        const auto w=weights(derivative);\n        Field result{};\n\
    \        for (std::size_t i=0;i<size();++i) result=result+w[i]*samples[i];\n \
    \       return result;\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/math/FornbergStencil.hpp
  requiredBy:
  - tests/daily_fornberg_stencil.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/math/FornbergStencil.hpp
layout: document
title: "\u4E0D\u7B49\u9593\u9694\u7BC0\u70B9\u306E\u6709\u9650\u5DEE\u5206\u91CD\u307F"
---

## 問題

互いに異なる 1 次元の節点と評価点に対して、各階の微分を
節点での関数値の重み付き和として求める有限差分公式を作る。
節点を共有する複数の標本列に同じ重みを再利用できる。

## API

- `FornbergStencil<Field>(nodes,point,order)`:
  N 個の節点に対して、0 階から order 階までを前計算する。\\(0\le\mathrm{order}<N\\)。
  評価点は節点に一致しても、節点の範囲外でもよい。
- `weights(k)`: 元の節点順の k 階微分重み。範囲外なら std::out_of_range。
- `apply(samples,k)`: 節点上の標本値に k 階の重みを適用する。
  0 階は補間値。標本値の長さが異なると std::invalid_argument。

Field は節点差の除算を扱う厳密な体、または浮動小数点型を使う。
重複節点、空節点列、不正な階数、非有限な浮動小数点節点・評価点は std::invalid_argument。
浮動小数点の重みや計算する節点差が非有限なら std::overflow_error。

得られる重みは次数 \\(N-1\\) 以下の補間多項式の微分に一致する。
一般の関数に適用した場合は微分の近似。節点の配置による条件数や丸め誤差の保証はない。

## 計算量

最大階数を \\(D\\) として、前計算は \\(O(N^2(D+1))\\) 算術演算、保存領域 \\(O(N(D+1))\\)。
一つの階への適用は \\(O(N)\\)。
節点を一つずつ追加する [Fornberg の漸化式](https://doi.org/10.1090/S0025-5718-1988-0935077-0) を使う。

## 使用例

~~~cpp
#include "daily/math/FornbergStencil.hpp"
#include <cassert>
int main() {
    const std::vector<double> nodes{-1,0,1};
    const std::vector<double> samples{1,0,1}; // f(x)=x*x
    const eez::daily::FornbergStencil<double> f(nodes,0,2);
    assert(f.apply(samples,1)==0&&f.apply(samples,2)==2);
}
~~~
