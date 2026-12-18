---
title: ブロックの大きさに重みがある集合分割
documentation_of: ../../daily/math/PartialBellPolynomials.hpp
---

## 問題

区別できる \(n\) 個の要素と、大きさごとのブロック重みが与えられる。ちょうど \(k\) ブロックに分割したときの重み積の和を求める。

## API

`partial_bell_polynomials<T>(weights,n,max_blocks), partial_bell_column<F>(weights,n,k,fps)`

添字 \(j-1\) を大きさ \(j\) のブロックの重みとし、入力外の大きさは重み 0。
表は \(m\le N\)、\(k\le K\) の結果を返し、除算を使わない。列はブロック数を \(k\) に固定し、\(m=0,\ldots,N\) の結果を返す。
列の非自明な場合は、階乗および冪計算で使う先頭係数が単元であることを要求する。\(S\) は重みの長さ、\(M(N)\) は畳み込み時間。
全重みを 1 にすると、第 2 種 Stirling 数になる。

## 計算量

表は時間 \(O((N+1)(K+1)(\min(N,S)+1))\)、領域 \(O((N+1)(K+1))\)。列は時間 \(O(M(N)+N)\)、追加領域 \(O(N)\) と畳み込み領域。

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
