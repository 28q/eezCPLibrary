---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/box_series.cpp
    title: tests/box_series.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-fps/yosupo-multivariate-convolution.test.cpp
    title: verify/verify-yosupo-fps/yosupo-multivariate-convolution.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/fps/BoxSeries.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/fps/BoxSeries.hpp
  bundledCode: "#line 2 \"fast/fps/BoxSeries.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/fps/BoxSeries.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cstddef>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::fast {\n\n// Mixed-radix\
    \ truncation modulo x_i^shape[i]. The first axis varies fastest.\n// Transform(v,\
    \ false) turns cyclic convolution into pointwise product;\n// Transform(v, true)\
    \ is its normalized inverse. Exact commutative ring.\ntemplate<class F, class\
    \ Transform>\nclass BoxSeries {\n    using Vec = std::vector<F>;\n    using Shape\
    \ = std::vector<int>;\n    Shape shape_;\n    int n_ = 1;\n    Transform transform_;\n\
    \n    void check(const Vec& a) const {\n        if (a.size() != std::size_t(n_))\
    \ throw std::invalid_argument(\"box volume mismatch\");\n    }\n    void run(Vec&\
    \ a, bool inverse) {\n        const auto n = a.size();\n        transform_(a,\
    \ inverse);\n        if (a.size() != n) throw std::invalid_argument(\"transform\
    \ resized vector\");\n    }\n\n    // For i+j=s < volume, chi(s)-chi(i)-chi(j)\
    \ counts carries\n    // across the k-1 internal radix boundaries, modulo k.\n\
    \    Vec product(const Shape& shape, const Vec& a, const Vec& b, int n) {\n  \
    \      if (n == 1) return {a[0]*b[0]};\n        const int k = int(shape.size());\n\
    \        const int length = int(std::bit_ceil(unsigned(2*n-1)));\n        std::vector<unsigned\
    \ char> chi(n, 0);\n        int stride = 1;\n        for (int t = 1; t < k; ++t)\
    \ {\n            stride *= shape[t-1];\n            for (int block = 1, i = stride;\
    \ i < n; ++block, i += stride) {\n                const int delta = block % k;\n\
    \                for (int j = i; j < i+stride; ++j) {\n                    int\
    \ c = chi[j] + delta;\n                    chi[j] = static_cast<unsigned char>(c\
    \ < k ? c : c-k);\n                }\n            }\n        }\n        std::vector<Vec>\
    \ x(k, Vec(length, F(0))), y(k, Vec(length, F(0)));\n        for (int i = 0; i\
    \ < n; ++i) x[chi[i]][i] = a[i], y[chi[i]][i] = b[i];\n        for (int c = 0;\
    \ c < k; ++c) {\n            run(x[c], false);\n            run(y[c], false);\n\
    \        }\n        // Form the cyclic product in the carry coordinate at each\
    \ frequency.\n        Vec z(k, F(0));\n        for (int f = 0; f < length; ++f)\
    \ {\n            std::fill(z.begin(), z.end(), F(0));\n            for (int i\
    \ = 0; i < k; ++i) {\n                const F u = x[i][f];\n                for\
    \ (int j = 0; j < k-i; ++j) z[i+j] = z[i+j] + u*y[j][f];\n                for\
    \ (int j = k-i; j < k; ++j) z[i+j-k] = z[i+j-k] + u*y[j][f];\n            }\n\
    \            for (int i = 0; i < k; ++i) x[i][f] = z[i];\n        }\n        for\
    \ (auto& row : x) run(row, true);\n        Vec out;\n        out.reserve(n);\n\
    \        for (int i = 0; i < n; ++i) out.push_back(x[chi[i]][i]);\n        return\
    \ out;\n    }\n\n    // Lift along the last axis over the smaller quotient ring.\n\
    \    // If a*g = 1 + X^h r, extend by appending -g*r mod X^(d-h).\n    Vec invert(Shape\
    \ shape, const Vec& a, const F& unit, int n) {\n        if (n == 1) return {unit};\n\
    \        const int d = shape.back(), h = (d+1)/2, slice = n/d;\n        const\
    \ int low = h*slice;\n        Shape half = shape;\n        if (h == 1) half.pop_back();\n\
    \        else half.back() = h;\n        Vec g = invert(std::move(half), a, unit,\
    \ low);\n        g.resize(n, F(0));\n        Vec r = product(shape, a, g, n);\n\
    \        r.erase(r.begin(), r.begin()+low);\n        if (d-h == 1) shape.pop_back();\n\
    \        else shape.back() = d-h;\n        Vec extra = product(shape, g, r, n-low);\n\
    \        for (int i = low; i < n; ++i) g[i] = F(0) - extra[i-low];\n        return\
    \ g;\n    }\n\npublic:\n    BoxSeries(const Shape& dimensions, Transform transform)\n\
    \        : transform_(std::move(transform)) {\n        for (int d : dimensions)\
    \ {\n            if (d <= 0) throw std::invalid_argument(\"nonpositive radix\"\
    );\n            if (d > (1 << 29)/n_) throw std::length_error(\"box volume\");\n\
    \            if (d != 1) shape_.push_back(d);\n            n_ *= d;\n        }\n\
    \    }\n    int size() const { return n_; }\n\n    Vec multiply(const Vec& a,\
    \ const Vec& b) {\n        check(a); check(b);\n        return product(shape_,\
    \ a, b, n_);\n    }\n    Vec transpose(const Vec& a, const Vec& weights) {\n \
    \       check(a); check(weights);\n        Vec out = product(shape_, a, Vec(weights.rbegin(),\
    \ weights.rend()), n_);\n        std::reverse(out.begin(), out.end());\n     \
    \   return out;\n    }\n    Vec inverse(const Vec& a, const F& inv_constant) {\n\
    \        check(a);\n        if (!(a[0]*inv_constant == F(1))) throw std::invalid_argument(\"\
    invalid inverse\");\n        return invert(shape_, a, inv_constant, n_);\n   \
    \ }\n};\n} // namespace eez::fast\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/fps/BoxSeries.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/fps/BoxSeries.hpp.html\n#include <algorithm>\n\
    #include <bit>\n#include <cstddef>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::fast {\n\n// Mixed-radix truncation modulo\
    \ x_i^shape[i]. The first axis varies fastest.\n// Transform(v, false) turns cyclic\
    \ convolution into pointwise product;\n// Transform(v, true) is its normalized\
    \ inverse. Exact commutative ring.\ntemplate<class F, class Transform>\nclass\
    \ BoxSeries {\n    using Vec = std::vector<F>;\n    using Shape = std::vector<int>;\n\
    \    Shape shape_;\n    int n_ = 1;\n    Transform transform_;\n\n    void check(const\
    \ Vec& a) const {\n        if (a.size() != std::size_t(n_)) throw std::invalid_argument(\"\
    box volume mismatch\");\n    }\n    void run(Vec& a, bool inverse) {\n       \
    \ const auto n = a.size();\n        transform_(a, inverse);\n        if (a.size()\
    \ != n) throw std::invalid_argument(\"transform resized vector\");\n    }\n\n\
    \    // For i+j=s < volume, chi(s)-chi(i)-chi(j) counts carries\n    // across\
    \ the k-1 internal radix boundaries, modulo k.\n    Vec product(const Shape& shape,\
    \ const Vec& a, const Vec& b, int n) {\n        if (n == 1) return {a[0]*b[0]};\n\
    \        const int k = int(shape.size());\n        const int length = int(std::bit_ceil(unsigned(2*n-1)));\n\
    \        std::vector<unsigned char> chi(n, 0);\n        int stride = 1;\n    \
    \    for (int t = 1; t < k; ++t) {\n            stride *= shape[t-1];\n      \
    \      for (int block = 1, i = stride; i < n; ++block, i += stride) {\n      \
    \          const int delta = block % k;\n                for (int j = i; j < i+stride;\
    \ ++j) {\n                    int c = chi[j] + delta;\n                    chi[j]\
    \ = static_cast<unsigned char>(c < k ? c : c-k);\n                }\n        \
    \    }\n        }\n        std::vector<Vec> x(k, Vec(length, F(0))), y(k, Vec(length,\
    \ F(0)));\n        for (int i = 0; i < n; ++i) x[chi[i]][i] = a[i], y[chi[i]][i]\
    \ = b[i];\n        for (int c = 0; c < k; ++c) {\n            run(x[c], false);\n\
    \            run(y[c], false);\n        }\n        // Form the cyclic product\
    \ in the carry coordinate at each frequency.\n        Vec z(k, F(0));\n      \
    \  for (int f = 0; f < length; ++f) {\n            std::fill(z.begin(), z.end(),\
    \ F(0));\n            for (int i = 0; i < k; ++i) {\n                const F u\
    \ = x[i][f];\n                for (int j = 0; j < k-i; ++j) z[i+j] = z[i+j] +\
    \ u*y[j][f];\n                for (int j = k-i; j < k; ++j) z[i+j-k] = z[i+j-k]\
    \ + u*y[j][f];\n            }\n            for (int i = 0; i < k; ++i) x[i][f]\
    \ = z[i];\n        }\n        for (auto& row : x) run(row, true);\n        Vec\
    \ out;\n        out.reserve(n);\n        for (int i = 0; i < n; ++i) out.push_back(x[chi[i]][i]);\n\
    \        return out;\n    }\n\n    // Lift along the last axis over the smaller\
    \ quotient ring.\n    // If a*g = 1 + X^h r, extend by appending -g*r mod X^(d-h).\n\
    \    Vec invert(Shape shape, const Vec& a, const F& unit, int n) {\n        if\
    \ (n == 1) return {unit};\n        const int d = shape.back(), h = (d+1)/2, slice\
    \ = n/d;\n        const int low = h*slice;\n        Shape half = shape;\n    \
    \    if (h == 1) half.pop_back();\n        else half.back() = h;\n        Vec\
    \ g = invert(std::move(half), a, unit, low);\n        g.resize(n, F(0));\n   \
    \     Vec r = product(shape, a, g, n);\n        r.erase(r.begin(), r.begin()+low);\n\
    \        if (d-h == 1) shape.pop_back();\n        else shape.back() = d-h;\n \
    \       Vec extra = product(shape, g, r, n-low);\n        for (int i = low; i\
    \ < n; ++i) g[i] = F(0) - extra[i-low];\n        return g;\n    }\n\npublic:\n\
    \    BoxSeries(const Shape& dimensions, Transform transform)\n        : transform_(std::move(transform))\
    \ {\n        for (int d : dimensions) {\n            if (d <= 0) throw std::invalid_argument(\"\
    nonpositive radix\");\n            if (d > (1 << 29)/n_) throw std::length_error(\"\
    box volume\");\n            if (d != 1) shape_.push_back(d);\n            n_ *=\
    \ d;\n        }\n    }\n    int size() const { return n_; }\n\n    Vec multiply(const\
    \ Vec& a, const Vec& b) {\n        check(a); check(b);\n        return product(shape_,\
    \ a, b, n_);\n    }\n    Vec transpose(const Vec& a, const Vec& weights) {\n \
    \       check(a); check(weights);\n        Vec out = product(shape_, a, Vec(weights.rbegin(),\
    \ weights.rend()), n_);\n        std::reverse(out.begin(), out.end());\n     \
    \   return out;\n    }\n    Vec inverse(const Vec& a, const F& inv_constant) {\n\
    \        check(a);\n        if (!(a[0]*inv_constant == F(1))) throw std::invalid_argument(\"\
    invalid inverse\");\n        return invert(shape_, a, inv_constant, n_);\n   \
    \ }\n};\n} // namespace eez::fast\n"
  dependsOn: []
  isVerificationFile: false
  path: fast/fps/BoxSeries.hpp
  requiredBy:
  - tests/box_series.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-fps/yosupo-multivariate-convolution.test.cpp
documentation_of: fast/fps/BoxSeries.hpp
layout: document
title: "\u591A\u5909\u6570 FPS \u306E\u5909\u6570\u5225\u6253\u3061\u5207\u308A\u4ED8\
  \u304D\u7A4D\u30FB\u9006\u5143\u30FB\u8EE2\u7F6E"
---

$$x_i^{d_i}=0$$ とする箱型の打ち切り環で、積・積写像の転置・逆元を求める。次数の総和ではなく、軸ごとに上限を指定する。係数は最初の軸が最速の混合基数順に並ぶ。

## API

`eez::fast::BoxSeries<F,Transform> box(dimensions,transform)`。軸長は正、全係数数 $$N=\prod_i d_i$$ は $$2^{29}$$ 以下。空の軸配列または全軸長 1 はスカラー（$$N=1$$）。以降、$$k$$ は軸長 1 を除いた軸数。

- `size()`: 係数数。`multiply(a,b)`: 各軸の上限以上の項を捨てた積。
- `transpose(a,weights)`: 係数内積について $$\langle a b,w\rangle=\langle b,\texttt{transpose}(a,w)\rangle$$ を満たす。
- `inverse(a,inv_constant)`: 定数項の逆元を渡し、積が 1 となる級数を返す。非単元は不可。それ以外の係数での除算はしない。

型 $$F$$ は厳密な可換環で 0、1、等値、加減乗算が必要。零因子は可。ただし変換の側で必要な条件は別途満たす。`transform(vector, false)` は巡回畳み込みを成分ごとの積へ移す変換、`true` は**正規化済みの逆変換**。長さは 2 冪 $$L=\operatorname{bit\_ceil}(2N-1)$$（逆元計算ではより小さい長さも）で、変換は長さを変更してはならない。例えば NTT なら対応する原始根と長さの逆元が必要。一般の環に必要な原始根が存在するとは限らないので呼び出し側が保証する。実際の上限は選んだ変換とメモリにも依存する。無効な軸長、係数数、定数項の逆元、変換の長さ変更は `std::invalid_argument`、体積上限超過は `std::length_error`。

```cpp
#include "fast/fps/BoxSeries.hpp"
#include "daily/convolution/ntt998.hpp"
#include <cassert>
int main(){
    namespace ntt=eez::daily::ntt998;
    using F=ntt::mint;
    auto transform=[](std::vector<F>& a,bool inverse){
        if(inverse)ntt::detail::transform<true>(a);
        else ntt::detail::transform<false>(a);
    };
    eez::fast::BoxSeries<F,decltype(transform)> box({2,2},transform);
    std::vector<F> a{1,1,1,0};
    auto g=box.inverse(a,F(1));
    assert(g[3]==F(2));
    assert((box.multiply(a,g)==std::vector<F>{1,0,0,0}));
}
```

## 仕組み

桁境界より上の桁を整数として読んだ値を各境界について足し、その $$k$$ による剰余を色 $$\chi(i)$$ とする。フラットな添字の和 $$s=i+j<N$$ について、$$\chi(s)-\chi(i)-\chi(j)$$ は内部境界で生じた繰上がりの数（$$0$$〜$$k-1$$）と合同。色別に変換し周波数ごとに色方向の巡回積を取り、色 $$\chi(s)$$ の出力だけを残すと、繰上がりのない妥当な項だけが残る。

転置は箱を全軸で反転した重みに同じ積を適用し、結果を反転する。$$N-1$$ の全桁は各軸の最大値なので、フラット配列の反転がちょうどこの全軸反転になる。逆元は最後の軸 $$X$$ で既知長 $$h$$ の解 $$g$$ とし、$$ag=1+X^h r$$ を計算する。誤差を消す補正は $$-X^h gr$$ で、目標軸長が $$2h$$ 以下なので二次の残差は消える。軸長 1 になればその軸を落とし再帰する。

有効軸がある場合、変換長 $$L$$、変換時間 $$T(L)$$ に対し、積・転置は $$O(kT(L)+k^2 L)$$ 時間、$$O(kL)$$ 作業領域（変換自身のメモリを除く）。スカラーの場合は各操作とも定数時間・空間。逆元は再帰の各サイズで同様の積が高々二回。サイズが幾何級数で減るため、準線形 NTT なら同じ次数の時間・空間である。特に軸数が多いと、色間の二次積が支配する。

## 実測・verify

Linux / GCC / C++20 `-O3 -mno-avx -mno-avx2`、mod 998244353 の portable NTT、3 試行中央値。形 $$[96,48,32]$$・147,456 係数で積 0.337 秒、パディングした異なる積 1.049 秒、転置 0.323 秒、逆元 0.855 秒（比較バッファ込み約 51 MiB）。$$[24,16,12,8,4]$$ は積 0.533 秒対パディング 2.010 秒、転置 0.551 秒、逆元 1.496 秒、約 110 MiB。独立な積で逆元の全係数を照合し、転置では内積恒等式を確認した。

全軸が 2 の 14 軸では汎用積 0.0916 秒に対してランク付き部分集合畳み込み 0.0080 秒。1 軸 131,072 項では汎用 0.0599 秒に対し通常の 1 変数 NTT 0.0520 秒。小さな箱 $$[3,3,2]$$ も列挙が有利。パディングも変換上限を超えることがあり、係数数だけを見て適用可否を判断しない。

[Library Checker: Multivariate Convolution](https://judge.yosupo.jp/problem/multivariate_convolution) の 17 公式ケースをローカルで照合。公式が検証するのは積のみ。転置・逆元・零因子のある環は独立テストで確認する。
