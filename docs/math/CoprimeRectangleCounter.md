---
title: 二つの整数区間の互いに素な組数
documentation_of: ../../daily/math/CoprimeRectangleCounter.hpp
---

## 問題

二つの正整数の区間が与えられる。$$\gcd(x,y)=1$$ となる組を数える。

## API

`CoprimeRectangleCounter<Z>(cutoff), mertens(x), count_leq(x,y), count_rectangle(lx,rx,ly,ry)`

端点は `uint64_t`。両方とも閉区間で、逆順の端点があれば空区間として0を返す。
逆順でない長方形の下端が0なら `std::invalid_argument`。`count_leq(x,y)` は各下端を 1 とし、上端 0 なら 0。
`mertens(x)` は $\sum_{i=1}^x\mu(i)$、`mertens(0)` は0。
`cutoff` は正（既定100000）で、0を渡すと `std::invalid_argument`。
$Z$ は全中間値を表す符号付き整数または剰余型。答えが大きいときは固定幅でのあふれを利用側で避ける。
$$B$$ は先に計算する範囲、$$G$$ は商のブロック数、和は照会中に初めて計算する Mertens 引数 $$t$$ について取る。新たに計算した $C$ 件をオブジェクト内に保存し、その後の照会で使い回す。件数の上限や自動削除はない。

## 計算量

構築 $O(B)$、ハッシュの参照・挿入を平均 $O(1)$ とした照会時間 $O(G+\sum\sqrt t)$。領域 $O(B+C)$。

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
