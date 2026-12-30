---
title: 部分 Bell 多項式（ブロック数・サイズ別重み付き集合分割）
documentation_of: ../../daily/math/PartialBellPolynomials.hpp
---

## 問題

区別できる $$n$$ 個の要素と、大きさごとのブロック重みが与えられる。ちょうど $$k$$ ブロックに分割したときの重み積の和を求める。

## API

`partial_bell_polynomials<T>(weights,n,max_blocks), partial_bell_column<F>(weights,n,k,fps)`

添字 $$j-1$$ を大きさ $$j$$ のブロックの重みとし、入力外の大きさは重み 0。
表の要素 `out[m][k]` は $m$ 個のラベル付き要素を $k$ ブロックに分けた結果。加算・乗算を使うが、除算は使わない。
列の要素 `out[m]` はブロック数を $k$ に固定した結果。空集合の0ブロック分割の重みは1。
列で $k=0$、$k>N$、または重み配列が空なら、FPSを呼ばず結果を返す。
それ以外では $N!$ が逆元を持つ必要がある。`k >= 2` で冪が打ち切り範囲に残る場合、指数型母関数の最初の非零係数も逆元を持つ必要がある。$$S$$ は重みの長さ、$$M(N)$$ は畳み込み時間。
全重みを 1 にすると、第 2 種 Stirling 数になる。

## 計算量

表の行数を $A=N+1$、列数を $B=K+1$ とする。ブロック重みがあり $N>0$ のとき、時間 $O(AB\min(N,S))$、領域 $O(AB)$。重みが空なら表を初期化するだけ。列だけを求める場合は時間 $O(M(N)+N)$、追加領域 $O(N)$ と畳み込み領域。

## 使用例

~~~cpp
#include "daily/math/PartialBellPolynomials.hpp"
#include <cassert>
#include <cmath>
#include <vector>
int main() {
    const std::vector<long long> w{1,1,1,1};
    const auto a=eez::daily::partial_bell_polynomials<long long>(w,4,3);
    assert(a[4][2]==7 && a[4][3]==6);
}
~~~
