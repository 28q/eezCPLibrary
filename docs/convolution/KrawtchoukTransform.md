---
title: Hamming 重みで圧縮した Walsh 変換
documentation_of: ../../daily/convolution/KrawtchoukTransform.hpp
---

## 問題

ビット数 \(d\) と、1 の個数だけに依存する関数の値が与えられる。Walsh 変換の値を周波数マスクの重みごとに求める。

## API

`krawtchouk_transform<T>(by_weight)`

入力の長さ \(d+1\) からビット数を定める。添字 \(j\) は 1 の個数 \(j\)。
結果の添字 \(k\) は周波数マスクの 1 の個数 \(k\)。通常の Walsh 変換と同じ非正規化の値を返す。
加算・減算・乗算を使い、法が偶数でも動く。逆変換に必要な \(2^d\) での除算は行わない。空列は空列を返す。

## 計算量

時間 \(O((d+1)^2)\)、領域 \(O(d+1)\)。

## 使用例

~~~cpp
#include "daily/convolution/KrawtchoukTransform.hpp"
#include <cassert>
#include <vector>
int main() {
    const std::vector<long long> a{0,1,0};
    assert(eez::daily::krawtchouk_transform<long long>(a)==std::vector<long long>({2,0,-2}));
}
~~~
