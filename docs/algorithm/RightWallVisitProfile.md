---
title: 右手で壁をたどって出発セルに戻るまでの訪問回数を求める
documentation_of: ../../daily/algorithm/RightWallVisitProfile.hpp
---

壁を1、通路を0とする迷路で、右・直進・左・後退の優先順で行ける方を選ぶ。初めて開始セルに帰るまでの各セルへの進入回数を集計し、孤立・帰還・別の周期を区別する。

## API

`right_wall_visit_profile(bits,s,dir)`。向きは北東南西の0,1,2,3。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/RightWallVisitProfile.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    Bits b; b.emplace_back("000"); auto z=right_wall_visit_profile(b,{0,0},1); assert(z.end==WallWalkEnd::returned && z.entries[0][1]==2);
}
~~~
{% endraw %}

## 正当性

位置と進行方向から次の状態は一意。開始セルへの帰還を先に検査し、それ以外で既出状態が現れれば以後は同じ周期となり初帰還は起きない。

## 計算量・制約

状態は $4HW$ 個なので時間・空間 $O(HW)$。
