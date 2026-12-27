---
title: 予約済みの映画館で4人家族の座れる列内グループを最大化する
documentation_of: ../../daily/algorithm/AisleFamilySeatPacking.hpp
---

各列が10席の映画館で、家族4人が使用できる席群を2～5、4～7、6～9番とする。既予約席を避け、互いに席を共用しない家族の最大数を求める。

## API

`aisle_family_seat_packing(row_count,reserved)`。入力座標は全て0始まり、許容群は列番号 [1,4], [3,6], [5,8]。同一席の重複予約を許す。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/AisleFamilySeatPacking.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(aisle_family_seat_packing(1000000000,{{0,1},{0,8}})==1999999999LL);
}
~~~
{% endraw %}

## 正当性

一つの行で2群同時に取れるのは左と右の組だけ。左右を先に試し、どちらも取れないときだけ中央配置が可能かを調べれば最大。予約のない行には常に2群入る。

## 計算量・制約

予約数 $R$ として時間 $O(R\log R)$、空間 $O(R)$。
