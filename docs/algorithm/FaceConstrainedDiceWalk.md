---
title: 上面指定を守ってサイコロを転がす
documentation_of: ../../daily/algorithm/FaceConstrainedDiceWalk.hpp
---

格子上でサイコロを一マスずつ転がす。数字セルでは着地時の上面がその数字である必要がある。開始・終了位置と任意の終了上面に対し最短方向列を求める。

## API

`face_constrained_dice_walk(p,s,t,target_top=0)`（名前空間 `eez::daily::board`）

初期面は上・下・北・南・西・東の順に `1,6,2,5,3,4`。`.` は制約なし、`#` は壁、`1..6` は上面指定。終了上面 `0` は任意。始点の数字条件も適用する。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/FaceConstrainedDiceWalk.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto p=face_constrained_dice_walk({".3"},{0,0},{0,1},3);
    assert(p && *p=="R");
}
~~~
{% endraw %}

## 判定の根拠

回転により可能なサイコロの姿勢は 24 通り。現在位置と姿勢を状態にし、転がした先の上面条件を満たす遷移だけ幅優先探索する。同じ位置に異なる姿勢で戻る経路も正しく区別する。

## 計算量と契約

姿勢数は定数なので時間・空間 $O(HW)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
