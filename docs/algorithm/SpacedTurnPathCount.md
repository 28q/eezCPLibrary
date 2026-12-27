---
title: 連続した二交点で曲がらない単調経路を数える
documentation_of: ../../daily/algorithm/SpacedTurnPathCount.hpp
---

壁付き格子で右または下だけに進む。一度曲がった直後の交点では直進しなければならないとき、左上から右下への経路数を求める。

## API

`spaced_turn_path_count(wall,mod)`。1は壁。第一歩は曲がりに数えない。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/SpacedTurnPathCount.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(spaced_turn_path_count({"00","00"},100000)==2);
}
~~~
{% endraw %}

## 正当性

直前の向きと、その直前で曲がったかを状態にする。直進はどの状態からも可、転向は直前が転向でない場合だけ可。各経路は方向列と一対一である。

## 計算量・制約

時間 $O(HW)$、空間 $O(W)$。
