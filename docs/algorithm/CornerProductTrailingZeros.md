---
title: 高々一度折れる経路の積の末尾ゼロ数を最大化する
documentation_of: ../../daily/algorithm/CornerProductTrailingZeros.hpp
---

正整数盤上で、行または列に沿って進み、高々一度だけ直角に曲がる経路を選ぶ。通過セルの積の末尾に並ぶ十進の0の数を最大にする経路を一つ求める。

## API

`corner_product_trailing_zeros(a)`。正の32ビット整数。開始は水平な腕の端、終了は垂直な腕の端で、長さ0の腕も許す。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/CornerProductTrailingZeros.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=corner_product_trailing_zeros({{10,2},{25,1}});
    assert(p.zeros==2);
}
~~~
{% endraw %}

## 正当性

積の末尾0の数は、全セルの2の指数和と5の指数和の小さい方。指数は非負なので、各腕を盤端まで延ばしても損しない。各行・列に沿う指数の累積和から、各角と4向きの組を定数時間ずつ評価する。

## 計算量・制約

セル数 $N=HW$、値の上限 $U$ として時間 $O(N\log U)$（32ビット固定なら $O(N)$）、領域 $O(N)$。
