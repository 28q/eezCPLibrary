---
title: 一点更新しながら非増加三連を含まない最長部分列を求める
documentation_of: ../../daily/algorithm/AlmostIncreasingRangeIndex.hpp
---

整数列の各区間から選ぶ部分列に、三つ続けて非増加となる位置がないようにする。最長部分列長を取得し、一点の値も更新できる。

## API

`eez::daily::AlmostIncreasingRangeIndex(a); set(i,x); length(l,r)`

指定半開区間で残せる最大の要素数。 同値も非増加に含める。長さ二以下なら全点を残せる。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 構築 $O(N)$、更新・問い合わせ $O(\log N)$、空間 $O(N)$。

## 使用例

~~~cpp
#include "daily/algorithm/AlmostIncreasingRangeIndex.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    AlmostIncreasingRangeIndex p({3,2,1,2,1}); assert(p.length(0,5)==4); p.set(1,0); assert(p.length(0,5)==5);
}
~~~

## 成立する理由

各極大な非増加の連では高々二点を残せる。最初と最後だけを残せば異なる連の境目は厳密増加なので十分。このため内部で両隣と三連を作る中心の個数だけ区間長から引く。変更で影響する中心は高々三つ。

**関連問題：** [CF1817A](https://codeforces.com/contest/1817/problem/A)
