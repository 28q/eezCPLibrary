---
title: 完全順列と不動点の個数
documentation_of: ../../daily/math/RencontresNumbers.hpp
---

## 問題

最大の順列長 $n$ に対して、長さごとの完全順列の個数を求める。または、長さ $n$ を固定し、固定点の個数ごとに順列を数える。

## API

- `eez::daily::derangement_numbers<T>(n)`：戻り値の添字 $i=0,\ldots,n$ に長さ $i$ の完全順列の個数を格納する。
- `eez::daily::rencontres_numbers<T>(n)`：戻り値の添字 $k=0,\ldots,n$ に固定点がちょうど $k$ 個ある長さ $n$ の順列の個数を格納する。

長さ0ではどちらも要素1個の配列 `{1}` を返す。
完全順列は $D_0=1, D_1=0, D_i=(i-1)(D_{i-1}+D_{i-2})$。
固定点数別の表は $\binom{n}{k}D_{n-k}$。除算が不要なので合成数法でも使える。
型 T の加算・乗算・サイズからの変換が必要。固定幅整数でのオーバーフローは呼出側で避ける。

## 計算量

完全順列表は時間 $O(n)$、固定点個数別の表は時間 $O(n^2)$。メモリはいずれも $O(n)$。長さ0は定数時間・空間。

## 使用例

~~~cpp
#include "daily/math/RencontresNumbers.hpp"
#include <cassert>
int main() {
    const auto d = eez::daily::derangement_numbers<long long>(4);
    const auto f = eez::daily::rencontres_numbers<long long>(4);
    assert(d[4] == 9 && f[2] == 6 && f[4] == 1);
}
~~~
