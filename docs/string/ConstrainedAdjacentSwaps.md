---
title: 禁止組がある隣接交換の最小回数
documentation_of: ../../daily/string/ConstrainedAdjacentSwaps.hpp
---

## 問題

元の整数列と目標の整数列、隣接交換できない値の組に対して、変換が可能かを判定し、可能なら必要な最小交換回数と要素の対応を求める。

## API

- `constrained_adjacent_swaps(source,target,forbidden)`：符号付き64ビット整数の2列と禁止組を渡す。禁止組 $(a,b)$ は左右いずれの順序でも交換禁止。
- 長さまたは値の多重集合が異なる場合や、禁止組の相対順を変えなければ到達できない場合は `std::nullopt`。可能なら `swaps` と `source_indices` を返す。後者の第 $j$ 要素は目標の位置 $j$ に対応する0-indexed 入力位置。空列から空列への変換は交換0回で、空の対応列を返す。
- 同値同士の禁止、入力列にない値、同じ禁止組の重複は結果に影響しない。交換数の上界 $N(N-1)/2$ が符号なし64ビットに収まらない場合は `std::length_error`（長さが一致する場合の上限検査）。

~~~cpp
#include "daily/string/ConstrainedAdjacentSwaps.hpp"
#include <cassert>
int main() {
    const std::int64_t a[] = {1,2,3}, b[] = {2,1,3};
    const std::pair<std::int64_t,std::int64_t> bad[] = { {2,3} };
    const auto p=eez::daily::constrained_adjacent_swaps(a,b,bad);
    assert(p && p->swaps==1);
}
~~~

## 計算量

列長 $N$、指定禁止組数 $F$、値 $v$ に対する有効な相手数 $d(v)$ とする。
時間 $O((N+F)\log(N+F+1)+\sum_i d(\mathrm{source}_i))$、追加領域 $O(N+F)$。

同じ値の要素を元の順序のまま対応させる。この対応で順序が逆転した要素同士だけを隣接交換すれば最小回数で変換できる。逆転した組に交換禁止の値の組が含まれていれば、どの変換も不可能である。
