---
title: 1,2,0,2,…を保つ対角経路を時計回りに一度だけ曲げる
documentation_of: ../../daily/algorithm/ClockwiseVPattern.hpp
---

0,1,2の盤面で、1から開始し 2,0,2,0,… と値を読んで斜め4方向のいずれかに進む。途中で時計回りに90度を高々一度曲がれるときの最大セル数を求める。

## API

`clockwise_v_pattern(a)`。時計回りは右下→左下→左上→右上→右下。開始セルだけの長さは1。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ClockwiseVPattern.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(clockwise_v_pattern({{1,0,0},{0,2,0},{0,0,0}})==3);
}
~~~
{% endraw %}

## 正当性

方向ごとに、曲がらない後続長と、まだ曲がれる後続長を求める。次セル値が規定の次の値と等しい場合だけ遷移する。直進なら同方向の次セルへ、今曲がるなら時計回り方向の直線表へ移る。各方向の次セルを先に処理すれば閉路はない。

## 計算量・制約

時間・領域 $O(HW)$。
