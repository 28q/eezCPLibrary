---
title: Hamming 重みで圧縮した Walsh 変換
documentation_of: ../../daily/convolution/KrawtchoukTransform.hpp
---

## 問題

ビット数 $$d$$ と、1 の個数だけに依存する関数の値が与えられる。Walsh 変換の値を周波数マスクの重みごとに求める。

## API

`krawtchouk_transform<T>(by_weight)`

入力の長さ $$d+1$$ からビット数を定める。添字 $$j$$ は 1 の個数 $$j$$。
結果の添字 $$k$$ は周波数マスクの 1 の個数 $$k$$。周波数マスクを $s$ とすると、$$\sum_{x\in\{0,1\}^d}(-1)^{|x\cap s|}f(|x|)$$ の値を返す（非正規化）。出力長は入力と同じ。
加算・減算・乗算を使い、法が偶数でも動く。固定幅整数の場合は係数と中間値を表せることを呼び出し側で確保する。逆変換に必要な $$2^d$$ での除算は行わない。空列は空列、長さ1（$d=0$）では元の値1個を返す。

## 計算量

入力長 $N=d+1$ に対して時間 $O(N^2)$、領域 $O(N)$。空列は定数時間・空間。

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
