---
title: 集合べき級数の四則演算・合成・べき射影と集合分割
documentation_of: ../../daily/fps/SetSeries.hpp
---

## 問題

要素ごとに区別のある集合をブロックに分割し、ブロックごとの重みの積を集計する。
部分集合ごとの値をビットマスク順に持ち、積では同じ要素を両側で使わないようにする。

## API

名前空間は `eez::daily::fps998::sets`。入力は法 998244353 の `Series`。集合の要素数を n とし、表の長さは $2^n$。添字 0 は空集合。
加減算は Series の演算でよい。積・商には必ず sets の関数を使う。

- `mul(f,g)` は $h[S]=\\sum_{T\\subseteq S} f[T]g[S\\setminus T]$。商は `sets::mul(f,sets::inv(g))`。
- `inv(f), log(f), exp(f)` の空集合の値はそれぞれ非零、1、0 を要求する。`pow(f,k)` は非負の 64 ビット整数乗。
- `compose(p,f)` は通常の多項式 p に集合べき級数 f を代入する。p は低次順で空集合の値 f[0] は任意。
- `power_projection(f,w,count)` は $$\sum_S w[S](f^k)[S]$$ を k=0 から count−1 まで返す。
- `partitions(f,c)` は各 S の順序なし分割について、各ブロック B の f[B] の積にブロック数 k の重み c[k] を掛けた総和を返す。f[0]=0、c の長さは n+1。空集合の分割は 0 ブロック 1 通り。
- `partition_profile(f)` は全体集合の分割をブロック数別に集計。`partition_projection(f,w)` は各部分集合 S の集計に w[S] を掛けて全体で足す。いずれも f[0]=0。
- `sets::exp(f)` は c がすべて 1 の集合分割。逆に `sets::log` で単一ブロックの重みを取り出せる。

## 計算量

$n>0$ の基本演算と分割は $O(n^2 2^n)$ 時間、$O(n2^n)$ 追加領域。$n=0$ は定数。整数乗ではさらに空集合の係数の累乗などに $O(n\log k)$ 時間（$n>0$、$k\ge2$）、$n=0$ の場合はスカラー累乗の時間がかかる。
合成とべき射影には多項式長または出力長 L に対する $O(L\\log L)$ 時間、$O(L)$ 領域が加わる。
射影の出力長は $2^{22}$ 以下。合成時の通常の畳み込みは全長 $2^{23}$ 以下。

## 使用例

~~~cpp
#include "daily/fps/SetSeries.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::fps998;
    Series block(8,1);
    block[0]=0;
    assert(sets::partition_profile(block)==Series({0,1,3,1}));
    auto all=sets::exp(block);
    assert(all[7]==5);
    assert(sets::log(all)==block);
}
~~~
