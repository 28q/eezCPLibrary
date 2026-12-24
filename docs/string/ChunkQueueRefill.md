---
title: 先頭を固定長だけ捨て、末尾に同じ長さを足す
documentation_of: ../../daily/string/ChunkQueueRefill.hpp
---

## 問題

長さ $N$ の列 $P,Q$ に対して、1 回で先頭 $K$ 文字を消し、自由に選んだ $K$ 文字を末尾に足す。$P$ を $Q$ に変える最少回数を求める。

## API

`chunk_queue_refill(P,Q,K,positive=false)`（名前空間 `eez::daily`）。長さ不一致、$K=0$ または $K>N$ は `nullopt`。`positive=true` は $P=Q$ のときも 1 回以上要求する。

## 判定と計算量

$tK<N$ 回分の文字を捨てた時点では $P[tK,N)$ が $Q$ の先頭と一致することが必要十分。KMP の失敗リンクで $P$ の接尾辞かつ $Q$ の接頭辞である長さを降順に調べる。一致が残らない場合も $\lceil N/K\rceil$ 回後には全位置を指定できる。

$N=\lvert P\rvert, M=\lvert Q\rvert$。時間・領域 $O(N)$。

## 使用例

~~~cpp
#include "daily/string/ChunkQueueRefill.hpp"
#include <array>
#include <cassert>
int main() {
    assert(eez::daily::chunk_queue_refill("abcab","cabxy",2)==1);
    assert(eez::daily::chunk_queue_refill("aaaa","aaaa",2,true)==1);
}
~~~
