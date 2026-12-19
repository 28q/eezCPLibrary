---
title: Stirling 変換・下降階乗基底・Riordan 配列
documentation_of: ../../daily/fps/RiordanArray.hpp
---

## 問題

列の各項を Stirling 数で重み付けした和に変換する。例えば、k 個のブロックをもつ集合分割に重み $a_k$ を付けた総和を全サイズで求める。
多項式の $x^k$ と下降階乗 $x(x-1)\cdots(x-k+1)$ の間の変換にも使える。

## API

- `stirling_transform(a)` は第 2 種 Stirling 数による $b_n=\sum_k S(n,k)a_k$。
  `stirling_transform(b,true)` は符号付き第 1 種による逆変換。
- `to_falling_basis(f)` は通常の係数から下降階乗の係数へ変換する。`from_falling_basis` は逆向き。
- `lah_transform(a)` は符号なし Lah 数による変換。第 n 項は、各ブロック内に順序がある集合分割の重みの和。
  第 2 引数を `true` にすると逆変換。
- `RiordanArray r{g,f}` は $R_{ij}=[x^i]g(x)f(x)^j$。f の定数項は 0。
  `r.apply(a)` は Ra、`r.transpose(a)` は転置行列を掛けた列を入力長で返す。
- `apply_egf(a)`, `transpose_egf(a)` では $i!/j!$ を各成分に掛けた行列を使う。g, f は通常の係数列で与える。
- `r.multiply(b,n)` は積 R B、`r.inverse(n)` は逆行列を先頭 n 行・列に限って求める。
  逆行列には g の定数項と f の一次係数が非零であることが必要。

## 計算量

長さ N に対して Lah 変換は $O(N\log N)$ 時間、$O(N)$ 領域、$N\le 2^{22}$。
他の演算は $O(N\log^2 N)$ 時間、$O(N\log N)$ 領域、$N\le 2^{20}$。

## 使用例

~~~cpp
#include "daily/fps/RiordanArray.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::fps998;
    Series a{1,1,1,1,1};
    assert(stirling_transform(a)==Series({1,1,2,5,15}));
    auto c=to_falling_basis({0,0,0,1});
    assert(c==Series({0,1,3,1}));
    assert(from_falling_basis(c)==Series({0,0,0,1}));
}
~~~
