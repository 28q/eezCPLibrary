---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_interval_counts_and_lattice.cpp
    title: tests/daily_interval_counts_and_lattice.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/math/GaussLattice2D.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/math/GaussLattice2D.hpp
  bundledCode: "#line 2 \"daily/math/GaussLattice2D.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/GaussLattice2D.hpp.html\n\
    #include <stdexcept>\n#include <utility>\n\nnamespace eez::daily {\n\n// All operations\
    \ must be representable exactly in Z.\ntemplate<class Z>\nstruct LatticeVector2\
    \ {\n    Z x{},y{};\n    friend bool operator==(const LatticeVector2&,const LatticeVector2&)=default;\n\
    \    friend LatticeVector2 operator+(const LatticeVector2& a,const LatticeVector2&\
    \ b) {\n        return {a.x+b.x,a.y+b.y};\n    }\n    friend LatticeVector2 operator-(const\
    \ LatticeVector2& a,const LatticeVector2& b) {\n        return {a.x-b.x,a.y-b.y};\n\
    \    }\n    friend LatticeVector2 operator*(const LatticeVector2& a,const Z& b)\
    \ { return {a.x*b,a.y*b}; }\n    Z dot(const LatticeVector2& b) const { return\
    \ x*b.x+y*b.y; }\n    Z cross(const LatticeVector2& b) const { return x*b.y-y*b.x;\
    \ }\n    Z norm2() const { return dot(*this); }\n};\n\ntemplate<class Z>\nclass\
    \ GaussLattice2D {\npublic:\n    using Vec=LatticeVector2<Z>;\n    struct BasisVector\
    \ { Vec vector,coefficients; };\n    struct Closest { Vec vector,coefficients;Z\
    \ squared_distance; };\nprivate:\n    BasisVector u_,v_;\n\n    static Z nearest(const\
    \ Z& x,const Z& den) {\n        Z q=x/den,r=x%den;\n        if(r>Z{0} && r>den-r)\
    \ q=q+Z{1};\n        else if(r<Z{0} && -r>den+r) q=q-Z{1};\n        return q;\n\
    \    }\n\npublic:\n    GaussLattice2D(Vec a,Vec b):u_{a,{Z{1},Z{0}}},v_{b,{Z{0},Z{1}}}\
    \ {\n        if(a.cross(b)==Z{0}) throw std::invalid_argument(\"lattice basis\
    \ must have rank two\");\n        if(v_.vector.norm2()<u_.vector.norm2()) std::swap(u_,v_);\n\
    \        for(;;) {\n            const auto den=u_.vector.norm2();\n          \
    \  const auto k=nearest(u_.vector.dot(v_.vector),den);\n            v_.vector=v_.vector-u_.vector*k;\n\
    \            v_.coefficients=v_.coefficients-u_.coefficients*k;\n            if(!(v_.vector.norm2()<den))\
    \ break;\n            std::swap(u_,v_);\n        }\n    }\n\n    const BasisVector&\
    \ shortest_nonzero() const { return u_; }\n\n    std::pair<BasisVector,BasisVector>\
    \ reduced_basis() const { return {u_,v_}; }\n\n    Closest closest(Vec x) const\
    \ {\n        Z num=u_.vector.cross(x),den=u_.vector.cross(v_.vector);\n      \
    \  if(den<Z{0}) { den=-den;num=-num; }\n        Z floor=num/den;\n        if(num%den<Z{0})\
    \ floor=floor-Z{1};\n        const auto at=[&](const Z& k) {\n            const\
    \ auto base=v_.vector*k;\n            const auto j=nearest(u_.vector.dot(x-base),u_.vector.norm2());\n\
    \            const auto p=base+u_.vector*j;\n            return Closest{p,v_.coefficients*k+u_.coefficients*j,(x-p).norm2()};\n\
    \        };\n        auto a=at(floor);\n        if(num%den==Z{0}) return a;\n\
    \        auto b=at(floor+Z{1});\n        return b.squared_distance<a.squared_distance?b:a;\n\
    \    }\n};\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/GaussLattice2D.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/math/GaussLattice2D.hpp.html\n#include\
    \ <stdexcept>\n#include <utility>\n\nnamespace eez::daily {\n\n// All operations\
    \ must be representable exactly in Z.\ntemplate<class Z>\nstruct LatticeVector2\
    \ {\n    Z x{},y{};\n    friend bool operator==(const LatticeVector2&,const LatticeVector2&)=default;\n\
    \    friend LatticeVector2 operator+(const LatticeVector2& a,const LatticeVector2&\
    \ b) {\n        return {a.x+b.x,a.y+b.y};\n    }\n    friend LatticeVector2 operator-(const\
    \ LatticeVector2& a,const LatticeVector2& b) {\n        return {a.x-b.x,a.y-b.y};\n\
    \    }\n    friend LatticeVector2 operator*(const LatticeVector2& a,const Z& b)\
    \ { return {a.x*b,a.y*b}; }\n    Z dot(const LatticeVector2& b) const { return\
    \ x*b.x+y*b.y; }\n    Z cross(const LatticeVector2& b) const { return x*b.y-y*b.x;\
    \ }\n    Z norm2() const { return dot(*this); }\n};\n\ntemplate<class Z>\nclass\
    \ GaussLattice2D {\npublic:\n    using Vec=LatticeVector2<Z>;\n    struct BasisVector\
    \ { Vec vector,coefficients; };\n    struct Closest { Vec vector,coefficients;Z\
    \ squared_distance; };\nprivate:\n    BasisVector u_,v_;\n\n    static Z nearest(const\
    \ Z& x,const Z& den) {\n        Z q=x/den,r=x%den;\n        if(r>Z{0} && r>den-r)\
    \ q=q+Z{1};\n        else if(r<Z{0} && -r>den+r) q=q-Z{1};\n        return q;\n\
    \    }\n\npublic:\n    GaussLattice2D(Vec a,Vec b):u_{a,{Z{1},Z{0}}},v_{b,{Z{0},Z{1}}}\
    \ {\n        if(a.cross(b)==Z{0}) throw std::invalid_argument(\"lattice basis\
    \ must have rank two\");\n        if(v_.vector.norm2()<u_.vector.norm2()) std::swap(u_,v_);\n\
    \        for(;;) {\n            const auto den=u_.vector.norm2();\n          \
    \  const auto k=nearest(u_.vector.dot(v_.vector),den);\n            v_.vector=v_.vector-u_.vector*k;\n\
    \            v_.coefficients=v_.coefficients-u_.coefficients*k;\n            if(!(v_.vector.norm2()<den))\
    \ break;\n            std::swap(u_,v_);\n        }\n    }\n\n    const BasisVector&\
    \ shortest_nonzero() const { return u_; }\n\n    std::pair<BasisVector,BasisVector>\
    \ reduced_basis() const { return {u_,v_}; }\n\n    Closest closest(Vec x) const\
    \ {\n        Z num=u_.vector.cross(x),den=u_.vector.cross(v_.vector);\n      \
    \  if(den<Z{0}) { den=-den;num=-num; }\n        Z floor=num/den;\n        if(num%den<Z{0})\
    \ floor=floor-Z{1};\n        const auto at=[&](const Z& k) {\n            const\
    \ auto base=v_.vector*k;\n            const auto j=nearest(u_.vector.dot(x-base),u_.vector.norm2());\n\
    \            const auto p=base+u_.vector*j;\n            return Closest{p,v_.coefficients*k+u_.coefficients*j,(x-p).norm2()};\n\
    \        };\n        auto a=at(floor);\n        if(num%den==Z{0}) return a;\n\
    \        auto b=at(floor+Z{1});\n        return b.squared_distance<a.squared_distance?b:a;\n\
    \    }\n};\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/math/GaussLattice2D.hpp
  requiredBy:
  - tests/daily_interval_counts_and_lattice.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/math/GaussLattice2D.hpp
layout: document
title: "\u4E8C\u6B21\u5143\u6574\u6570\u683C\u5B50\u306E\u6700\u77ED\u30FB\u6700\u8FD1\
  \u30D9\u30AF\u30C8\u30EB"
---

## 問題

一次独立な二つの整数ベクトルで生成される格子が与えられる。非零の最短ベクトル、または指定点から最も近い格子点を求める。

## API

`GaussLattice2D<Z>(a,b), shortest_nonzero(), reduced_basis(), closest(point)`

\(Z\) は符号付きの厳密整数型。内積・行列式・平方距離・基底変換などの中間値が収まる型を選ぶ。
入力・目標点は `LatticeVector2<Z>{x,y}`。`coefficients={s,t}` は元の入力基底 \(a,b\) に対して \(sa+tb\) を表す。`shortest_nonzero()` は内部の結果への参照、`reduced_basis()` は基底2本のコピー。
`closest(point)` は格子点と平方距離 `squared_distance` を返す。等距離の解が複数ある場合も一例のみ。
二次元の全格子が対象で、矩形・多角形などの範囲制約は扱わない。一次従属な入力は `std::invalid_argument`。整数幅の不足は検査しない。

## 計算量

構築は Gauss 簡約の各ステップで定数回の整数算術。短縮したベクトルが現在の短い側より短い場合に入れ替えて続ける。最近点照会では簡約基底で高々2本の平行な格子列を確認する。照会の整数算術は定数回で、多倍長型の1演算の費用は別。

## 使用例

~~~cpp
#include "daily/math/GaussLattice2D.hpp"
#include <cassert>
#include <vector>
int main() {
    using V=eez::daily::LatticeVector2<long long>;
    const eez::daily::GaussLattice2D<long long> lattice(V{2,0},V{0,3});
    const auto c=lattice.closest({3,5});
    assert(lattice.shortest_nonzero().vector.norm2()==4 && c.squared_distance==2);
}
~~~
