---
title: 各セルの上下左右の1の個数を偶数にする最少追加を求める
documentation_of: ../../daily/algorithm/EvenNeighborhoodCompletion.hpp
---

0/1盤の既存の1を残し、0を1に変えて各セルの上下左右にある1の個数をすべて偶数にする。最少の追加数と一つの完成盤を求める。

## API

`even_neighborhood_completion(board)`。列数20以下。盤外は0。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/EvenNeighborhoodCompletion.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    Bits b;b.emplace_back("1");assert(even_neighborhood_completion(b)->added==0);
}
~~~
{% endraw %}

## 正当性

先頭行の完成形を選ぶと、直前行の各パリティ条件から次行が一意に定まる。既存の1・最終行の外側ゼロ条件を検査し全候補の最小を取る。

## 計算量・制約

時間 $O(2^W H+HW)$（幅20以下のビット演算）、空間 $O(HW)$。
