---
title: 棒を追加・回収しながら正方形と長方形を同時に作れるか判定する
documentation_of: ../../daily/algorithm/SquareRectangleStickStock.hpp
---

長さの袋に棒を追加したり取り去ったりする。切断はできない。正方形には同長4本、長方形には同長2本ずつが必要で、長方形が正方形になってもよい。 指定個数の両図形を同時に組めるか返す。

## API

`ShapeStickStock` の `add(length,count=1), remove(length,count=1), can_make(squares,rectangles)`。0長の棒は不正。除去個数超過なら false で不変。全在庫数は非負64ビット。照会は在庫を消費しない。

~~~cpp
#include "daily/algorithm/SquareRectangleStickStock.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    ShapeStickStock s; s.add(2,6); s.add(3,2); assert(s.can_make(1,1)); s.remove(2); assert(!s.can_make(1,1));
}
~~~

## 正当性と計算量

長さ別本数 $c_i$ からペア数 $P=\sum\lfloor c_i/2\rfloor$、4本組数 $Q=\sum\lfloor c_i/4\rfloor$ を維持する。まず $S$ 個の正方形を作れるのは $Q\ge S$ のとき。その後ペアは必ず $P-2S$ 組で、任意の2ペアを長方形にできる。従って $P\ge2(S+R)$ も満たすことが必要十分。

異なる長さ $D$ に対し更新 $O(\log(D+2))$、照会 $O(1)$、空間 $O(D)$。
