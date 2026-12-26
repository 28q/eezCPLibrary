---
title: 障害のない全セルを一度ずつ通って終点に着く歩行数
documentation_of: ../../daily/algorithm/VisitEveryFloorPath.hpp
---

壁以外が20セル以下の盤で、指定開始点から指定終点へ4近傍移動する。全ての壁以外のセルをちょうど一度ずつ訪れる歩行の数を求める。

## API

`visit_every_floor_path(g,start,goal)`。.=空き、#=障害。終点で終わる使用可能セル1個の問題は1通り。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/VisitEveryFloorPath.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(visit_every_floor_path({"..",".."},{0,0},{1,0})==1);
}
~~~
{% endraw %}

## 正当性

使用済みセルをマスクにし、未訪問の隣への全ての遷移を調べる。終点は未訪問セルが残らない場合だけ成功する。連結していない未訪問領域を飛び越す手はなく、区別された経路の総数を返せばよい。

## 計算量・制約

$F\le20$ を空きセル数とし時間 $O(HW+3^F)$、領域 $O(HW+F)$。
