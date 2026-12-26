---
title: 列を厳密増加列と厳密減少列へ順序を保って分ける
documentation_of: ../../daily/algorithm/OppositeMonotoneColoring.hpp
---

整数列の各位置に二色のどちらかを付ける。第一色の部分列が狭義増加、第二色の部分列が狭義減少になる彩色を求める。

## API

`eez::daily::opposite_monotone_coloring(a)`

0が増加側、1が減少側の彩色。不能なら nullopt。 空の側を許す。等しい値を同じ単調列に続けて置くことはできない。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/OppositeMonotoneColoring.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=opposite_monotone_coloring({3,1,4,2}); assert(p && p->size()==4);
}
~~~

## 成立する理由

直前を増加側へ置いた場合、その側の末尾は確定している。減少側の末尾は大きいほど将来有利なので最大のものだけを残す。逆に直前が減少側なら増加側の最小末尾だけを保持する。各遷移の親をたどって彩色できる。

**関連問題：** [CF1144G](https://codeforces.com/contest/1144/problem/G)
