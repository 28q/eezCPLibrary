---
title: ダイスの底面と着地点を比較して向きを決め同値領域の得点を積む
documentation_of: ../../daily/algorithm/ComponentScoreDie.hpp
---

正の整数盤の左上から東向きにダイスを転がす。はみ出すなら反転して進み、着地点の値と同じ4連結領域の大きさ×その値を加算する。底面値の大小で次の進行方向を決める。

## API

`component_score_die(a,steps)`。縦横2以上。初期の上・下・北・南・西・東は 1,6,2,5,4,3。底が大なら時計回り、小なら反時計回り。加算結果は int64 内。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ComponentScoreDie.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(component_score_die({{1,2},{3,4}},1).score==2);
}
~~~
{% endraw %}

## 正当性

各同値連結成分を1回ずつ塗り、全セルに着地得点を保存する。その後は移動方向と6面の値を更新すれば各歩のコストは一定。セルの値をダイスにコピーする操作とは異なる。

## 計算量・制約

$S=HW$、歩数 $K$ として時間 $O(S+K)$、領域 $O(S)$。
