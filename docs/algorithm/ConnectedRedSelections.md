---
title: 障害セルを避けてちょうどKセルを辺連結に選ぶ方法を数える
documentation_of: ../../daily/algorithm/ConnectedRedSelections.hpp
---

8×8以下の許可セルの中から異なる K セルを選ぶ。辺でつながる選択集合の数を、塗る順番の違いを区別せずに求める。

## API

`connected_red_selections(allowed,k)`。1が許可、1≤K≤8。合同でも位置や実セル集合が異なれば別の選択。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ConnectedRedSelections.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(connected_red_selections({"11","11"},2)==4);
}
~~~
{% endraw %}

## 正当性

単一セルから現在の集合の4近傍に許可セル1個を加えて次の層を作る。連結集合には全域木が存在し、葉を除いて帰納できるので全候補が生成される。同一マスクは各層で一度にまとめ、増やす順序を重複計上しない。

## 計算量・制約

サイズ $s$ の連結集合数を $F_s$、許可セル数を $P$ とする。ハッシュ集合の期待時間 $O(HW+P\sum_{s<K}F_s)$、領域 $O(\max_{s\le K} F_s)$。
