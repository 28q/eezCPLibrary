---
title: 共通ラベルを許す最大同値成分の削除・列圧縮・全体回転
documentation_of: ../../daily/algorithm/RainbowRotationGroups.hpp
---

有色・虹色・固定障害・空きの正方盤で、同色と虹色からなる最大の四近傍群を一つ選んで消す。落下、反時計回り90度回転、落下を続け、得点と最終盤面を求める。

## API

`rainbow_rotation_groups(board)`。−2は空き、−1は固定障害、0は虹色、正が色。2個以上の群のみ。大きさ、虹色数、基準セルの行・列の順に大きい候補を優先する。基準セルは通常色のうち行優先で最小のもの。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/RainbowRotationGroups.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto [s,b]=rainbow_rotation_groups({{1,0},{-1,2}}); assert(s==4 && b.size()==2);
}
~~~
{% endraw %}

## 正当性

各色に対する連結成分として候補群を探索する。虹色は別色の候補でも使えるが、通常色マスの属する同色成分は一意なので一度だけ起点にすればよい。最優先群を消し、障害で区切った各列を安定に下詰めし、回転後も同じ落下を行う。

## 計算量・制約

$S=N^2$、最大で $S/2$ 回の削除。各探索では最悪 $O(S^2)$、全体の上界 $O(S^3)$、空間 $O(S)$。
