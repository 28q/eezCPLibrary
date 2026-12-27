---
title: 直進区間の上下限を守って通過コストを最小化する
documentation_of: ../../daily/algorithm/RunBoundedHeatRoute.hpp
---

各セルに非負コストがある盤で四近傍を進む。向きの即時反転は不可、曲がるまで・最後に停止するまでの全直進区間の長さはL以上U以下とする。始点を除き進入ごとのコスト総和を最小化する。

## API

`run_bounded_heat_route(cost,source,target,lo,hi)`。コスト非負、1≤lo≤hi。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/RunBoundedHeatRoute.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    Matrix a{{0,2,1},{9,9,3}}; assert(run_bounded_heat_route(a,{0,0},{1,2},1,3)==6);
}
~~~
{% endraw %}

## 正当性

経路を極大な直進区間に分けると軸が交互になる。直前の軸を状態とし、次の軸の両向きにL〜Uセル進んだ状態への辺を列挙する。辺重みは区間内の通過費の和で非負なのでDijkstraで最小値を得る。

## 計算量・制約

$B=\min(U,\max(H,W))$ として時間 $O(HWB\log(HWB+2))$、空間 $O(HWB)$。
