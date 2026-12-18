---
title: 二つの整数区間の互いに素な組数
documentation_of: ../../daily/math/CoprimeRectangleCounter.hpp
---

## 問題

二つの正整数の区間が与えられる。\(\gcd(x,y)=1\) となる組を数える。

## API

`CoprimeRectangleCounter<Z>(cutoff), mertens(x), count_leq(x,y), count_rectangle(lx,rx,ly,ry)`

区間の両端は正の 64 ビット符号なし整数で、双方とも閉区間。`count_leq(x,y)` は各下端を 1 とし、上端 0 なら 0。
\(Z\) は全中間値を表す符号付き整数または剰余型。答えが大きいときは固定幅でのあふれを利用側で避ける。
\(B\) は先に計算する範囲、\(G\) は商のブロック数、和は照会中に初めて計算する Mertens 引数 \(t\) について取る。結果は \(C\) 件のキャッシュを同じオブジェクトで使い回す。

## 計算量

構築 \(O(B)\)、照会 \(O(G+\sum\sqrt t)\)、領域 \(O(B+C)\)。

## 使用例

~~~cpp
#include "daily/math/CoprimeRectangleCounter.hpp"
#include <cassert>
#include <vector>
int main() {
    eez::daily::CoprimeRectangleCounter<long long> c(64);
    assert(c.count_leq(3,3)==7 && c.count_rectangle(2,3,2,3)==2);
}
~~~
