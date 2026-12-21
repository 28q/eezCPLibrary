---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_formal_and_tensor.cpp
    title: tests/daily_formal_and_tensor.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/math/TensorGridInterpolation.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/math/TensorGridInterpolation.hpp
  bundledCode: "#line 2 \"daily/math/TensorGridInterpolation.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/TensorGridInterpolation.hpp.html\n\
    #include <cstddef>\n#include <limits>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\ntemplate<class\
    \ F>\nclass TensorGridInterpolation {\n    std::vector<std::vector<F>> nodes_,weight_;\n\
    \    std::vector<F> grid_;\n\n    static F unit_inverse(F x) {\n        if(x==F{0})\
    \ throw std::invalid_argument(\"duplicate tensor interpolation node\");\n    \
    \    const F u=[&] {\n            if constexpr(requires { x.inv(); }) return x.inv();\n\
    \            else return F{1}/x;\n        }();\n        if(!(x*u==F{1})) throw\
    \ std::invalid_argument(\"nonunit tensor node difference\");\n        return u;\n\
    \    }\n\npublic:\n    struct ValueGradient { F value; std::vector<F> gradient;\
    \ };\n\n    TensorGridInterpolation(std::vector<std::vector<F>> nodes,std::vector<F>\
    \ grid)\n        : nodes_(std::move(nodes)),weight_(nodes_.size()),grid_(std::move(grid))\
    \ {\n        std::size_t volume=1;\n        for(const auto& x:nodes_) {\n    \
    \        if(x.empty()) throw std::invalid_argument(\"empty interpolation axis\"\
    );\n            if(x.size()>std::numeric_limits<std::size_t>::max()/volume)\n\
    \                throw std::length_error(\"tensor volume overflows\");\n     \
    \       volume*=x.size();\n        }\n        if(volume!=grid_.size()) throw std::invalid_argument(\"\
    tensor volume mismatch\");\n        for(std::size_t axis=0;axis<nodes_.size();++axis)\
    \ {\n            const auto& x=nodes_[axis];\n            auto& w=weight_[axis];\n\
    \            w.resize(x.size());\n            for(std::size_t i=0;i<x.size();++i)\
    \ {\n                F den{1};\n                for(std::size_t j=0;j<x.size();++j)\
    \ if(i!=j) den=den*(x[i]-x[j]);\n                w[i]=unit_inverse(den);\n   \
    \         }\n        }\n    }\n\n    ValueGradient evaluate(std::span<const F>\
    \ point) const {\n        const auto d=nodes_.size();\n        if(d!=point.size())\
    \ throw std::invalid_argument(\"tensor query dimension mismatch\");\n        std::vector<std::vector<F>>\
    \ val(d),deriv(d);\n        for(std::size_t a=0;a<d;++a) {\n            const\
    \ auto n=nodes_[a].size();\n            val[a].resize(n);deriv[a].resize(n);\n\
    \            std::vector<F> pref(n+1,F{1}),diff(n+1,F{0});\n            for(std::size_t\
    \ i=0;i<n;++i) {\n                const auto t=point[a]-nodes_[a][i];\n      \
    \          pref[i+1]=pref[i]*t;\n                diff[i+1]=diff[i]*t+pref[i];\n\
    \            }\n            F tail{1},dtail{0};\n            for(auto i=n;i--\
    \ >0;) {\n                const auto w=weight_[a][i],t=point[a]-nodes_[a][i];\n\
    \                val[a][i]=pref[i]*tail*w;\n                deriv[a][i]=(diff[i]*tail+pref[i]*dtail)*w;\n\
    \                dtail=dtail*t+tail;\n                tail=tail*t;\n         \
    \   }\n        }\n        ValueGradient out{F{0},std::vector<F>(d,F{0})};\n  \
    \      std::vector<std::size_t> idx(d);\n        std::vector<F> left(d+1,F{1});\n\
    \        for(std::size_t i=0;i<grid_.size();++i) {\n            auto q=i;\n  \
    \          for(auto a=d;a-- >0;) { idx[a]=q%nodes_[a].size();q/=nodes_[a].size();\
    \ }\n            for(std::size_t a=0;a<d;++a) left[a+1]=left[a]*val[a][idx[a]];\n\
    \            out.value=out.value+grid_[i]*left.back();\n            F right=grid_[i];\n\
    \            for(auto a=d;a-- >0;) {\n                out.gradient[a]=out.gradient[a]+left[a]*deriv[a][idx[a]]*right;\n\
    \                right=right*val[a][idx[a]];\n            }\n        }\n     \
    \   return out;\n    }\n};\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/TensorGridInterpolation.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/math/TensorGridInterpolation.hpp.html\n\
    #include <cstddef>\n#include <limits>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\ntemplate<class\
    \ F>\nclass TensorGridInterpolation {\n    std::vector<std::vector<F>> nodes_,weight_;\n\
    \    std::vector<F> grid_;\n\n    static F unit_inverse(F x) {\n        if(x==F{0})\
    \ throw std::invalid_argument(\"duplicate tensor interpolation node\");\n    \
    \    const F u=[&] {\n            if constexpr(requires { x.inv(); }) return x.inv();\n\
    \            else return F{1}/x;\n        }();\n        if(!(x*u==F{1})) throw\
    \ std::invalid_argument(\"nonunit tensor node difference\");\n        return u;\n\
    \    }\n\npublic:\n    struct ValueGradient { F value; std::vector<F> gradient;\
    \ };\n\n    TensorGridInterpolation(std::vector<std::vector<F>> nodes,std::vector<F>\
    \ grid)\n        : nodes_(std::move(nodes)),weight_(nodes_.size()),grid_(std::move(grid))\
    \ {\n        std::size_t volume=1;\n        for(const auto& x:nodes_) {\n    \
    \        if(x.empty()) throw std::invalid_argument(\"empty interpolation axis\"\
    );\n            if(x.size()>std::numeric_limits<std::size_t>::max()/volume)\n\
    \                throw std::length_error(\"tensor volume overflows\");\n     \
    \       volume*=x.size();\n        }\n        if(volume!=grid_.size()) throw std::invalid_argument(\"\
    tensor volume mismatch\");\n        for(std::size_t axis=0;axis<nodes_.size();++axis)\
    \ {\n            const auto& x=nodes_[axis];\n            auto& w=weight_[axis];\n\
    \            w.resize(x.size());\n            for(std::size_t i=0;i<x.size();++i)\
    \ {\n                F den{1};\n                for(std::size_t j=0;j<x.size();++j)\
    \ if(i!=j) den=den*(x[i]-x[j]);\n                w[i]=unit_inverse(den);\n   \
    \         }\n        }\n    }\n\n    ValueGradient evaluate(std::span<const F>\
    \ point) const {\n        const auto d=nodes_.size();\n        if(d!=point.size())\
    \ throw std::invalid_argument(\"tensor query dimension mismatch\");\n        std::vector<std::vector<F>>\
    \ val(d),deriv(d);\n        for(std::size_t a=0;a<d;++a) {\n            const\
    \ auto n=nodes_[a].size();\n            val[a].resize(n);deriv[a].resize(n);\n\
    \            std::vector<F> pref(n+1,F{1}),diff(n+1,F{0});\n            for(std::size_t\
    \ i=0;i<n;++i) {\n                const auto t=point[a]-nodes_[a][i];\n      \
    \          pref[i+1]=pref[i]*t;\n                diff[i+1]=diff[i]*t+pref[i];\n\
    \            }\n            F tail{1},dtail{0};\n            for(auto i=n;i--\
    \ >0;) {\n                const auto w=weight_[a][i],t=point[a]-nodes_[a][i];\n\
    \                val[a][i]=pref[i]*tail*w;\n                deriv[a][i]=(diff[i]*tail+pref[i]*dtail)*w;\n\
    \                dtail=dtail*t+tail;\n                tail=tail*t;\n         \
    \   }\n        }\n        ValueGradient out{F{0},std::vector<F>(d,F{0})};\n  \
    \      std::vector<std::size_t> idx(d);\n        std::vector<F> left(d+1,F{1});\n\
    \        for(std::size_t i=0;i<grid_.size();++i) {\n            auto q=i;\n  \
    \          for(auto a=d;a-- >0;) { idx[a]=q%nodes_[a].size();q/=nodes_[a].size();\
    \ }\n            for(std::size_t a=0;a<d;++a) left[a+1]=left[a]*val[a][idx[a]];\n\
    \            out.value=out.value+grid_[i]*left.back();\n            F right=grid_[i];\n\
    \            for(auto a=d;a-- >0;) {\n                out.gradient[a]=out.gradient[a]+left[a]*deriv[a][idx[a]]*right;\n\
    \                right=right*val[a][idx[a]];\n            }\n        }\n     \
    \   return out;\n    }\n};\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/math/TensorGridInterpolation.hpp
  requiredBy:
  - tests/daily_formal_and_tensor.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/math/TensorGridInterpolation.hpp
layout: document
title: "\u76F4\u7A4D\u683C\u5B50\u304B\u3089\u306E\u591A\u5909\u6570\u88DC\u9593\u3068\
  \u52FE\u914D"
---

## 問題

各軸の標本点と、その直積上の値が与えられる。軸ごとの次数が標本数未満の多項式を補間し、任意点の値と勾配を求める。

## API

`TensorGridInterpolation<F>(nodes,grid), evaluate(point)`

各軸は空でなく、同一軸の相異なる節点同士の差がすべて単元であること。異なる軸間で節点が同じでもよい。
直積上の値は長さ $V$ の配列とし、最後の軸を最速に並べる。たとえば2軸なら格子点 $(i,j)$ の値を `grid[i*n1+j]` に置く。
`evaluate` は値 `value` と軸順の偏微分列 `gradient` を返す。標本点上でも動き、照会時に除算しない。
\(D\) は軸数、\(n_i\) は軸 \(i\) の標本数、\(V=\prod_i n_i\)。
空の軸、値配列の長さ不一致、および照会点の次元不一致は `std::invalid_argument`。
0軸の場合は、空の軸を1本指定するのではなく軸配列自体を空にし、標本値は1個指定する。空の点を照会するとその値と空勾配を返す。

## 計算量

構築 \(O(V+\sum_i n_i^2)\)、照会 $O(DV)$（0軸では定数時間）、領域 \(O(V+\sum_i n_i)\)。各軸の標本数 $n_i$ は $V$ 以下。

## 使用例

~~~cpp
#include "daily/math/TensorGridInterpolation.hpp"
#include "daily/math/ModInt.hpp"
#include <cassert>
#include <vector>
int main() {
    using F=eez::daily::ModInt<101>;
    const eez::daily::TensorGridInterpolation<F> t({ {0,1}, {0,2} },{1,7,3,9});
    const std::vector<F> point{4,5};
    const auto got=t.evaluate(point);
    assert(got.value==F(24) && got.gradient==std::vector<F>({2,3}));
}
~~~
