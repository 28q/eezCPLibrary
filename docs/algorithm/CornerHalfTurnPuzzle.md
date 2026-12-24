---
title: 四隅の部分長方形を半回転する
documentation_of: ../../daily/algorithm/CornerHalfTurnPuzzle.hpp
---

高さ $H$・幅 $W$ の整数盤面に対し、四隅から一つ選び、その隅に接する $(H-1)\times(W-1)$ の長方形を半回転する。上限以下の最短列で目標にできるかを求める。

## API

`corner_half_turn_puzzle(p,q,bound=20,max_states=400000)`（名前空間 `eez::daily::board`）

`HalfTurnPlan{verdict,corners}` の座標は部分長方形左上（各軸 $0$ または $1$）。`solved` は最短、`no_path_within_bound` は指定手数以内に解なし、`state_limit` は探索を完了できなかった。上限は $0$～$30$。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/CornerHalfTurnPuzzle.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto p=corner_half_turn_puzzle({{1,2,3},{4,5,6}},{{2,1,3},{4,5,6}},1);
    assert(p.verdict==HalfTurnVerdict::solved && p.corners.size()==1);
}
~~~
{% endraw %}

## 判定の根拠

半回転は自分自身が逆操作。始点から手数上限の半分まで、目標から残り半分まで幅優先探索し、両側に現れた盤面で距離和を最小化する。上限以内のどの解も途中で二探索範囲の共通点を通る。

## 計算量と契約

両側の訪問状態総数を $S\ge2$ として、盤面ベクトルの辞書比較を含む時間 $O(SHW\log S)$、空間 $O(SHW)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
