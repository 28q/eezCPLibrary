---
title: 両端が同値で中央が別の三つ組を中心別に数える
documentation_of: ../../daily/algorithm/DifferentMiddleSandwichTriples.hpp
---

整数列に対し、$i<j<k$、$A_i=A_k\ne A_j$ を満たす添字三つ組の個数を、各中央位置 $j$ ごとに求める。

## API

`eez::daily::different_middle_sandwich_triples(a)`

出力 [j] は両端の選び方の個数。添字は連続でなくてよい。 負値と重複を許す。各中心の値は int64。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 異なる値数を $D$ として $O(N\log(D+1))$ 時間、出力外は $O(D)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/DifferentMiddleSandwichTriples.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto z=different_middle_sandwich_triples({1,2,1}); assert(z[1]==1 && z[0]==0);
}
~~~

## 成立する理由

中央の左と右の頻度ベクトルの内積は、左右から同じ値を一つずつ選ぶ組数。中央の値の項だけを除く。中央を一つ移すと該当値の頻度だけが変わるため内積を差分更新できる。

**関連問題：** [ABC318E](https://atcoder.jp/contests/abc318/tasks/abc318_e)
