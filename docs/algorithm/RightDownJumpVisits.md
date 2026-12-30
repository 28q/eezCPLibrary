---
title: セル値以下の右・下方向移動による最少訪問セル数
documentation_of: ../../daily/algorithm/RightDownJumpVisits.hpp
---

非負整数の盤で各セルからその値以下の正の距離だけ右または下へ跳べる。左上から右下へ着くまでの最少訪問数を求める。

## API

`right_down_jump_visits(g)`。非空長方形、非負の32ビット整数。開始セルは1回と数える。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/RightDownJumpVisits.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(right_down_jump_visits({{2,0,1},{0,0,0}})==3);
}
~~~
{% endraw %}

## 正当性

行優先順では右跳びと下跳びの出発点は必ず先に処理される。行と列の候補を距離優先ヒープに入れ、到達可能な上限を過ぎた先頭を削除する。残る有効な最短候補に1を足せばよい。

## 計算量・制約

セル数 $N=HW$ として時間 $O(N\log N)$、領域 $O(N)$。飛距離に比例する列挙は行わない。
