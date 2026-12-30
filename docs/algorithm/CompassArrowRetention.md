---
title: 方向付き可視グラフを盤外へ遷移しないようにする最少点変更
documentation_of: ../../daily/algorithm/CompassArrowRetention.hpp
---

空マスと四方向の矢印からなる盤に対し、各矢印に到達した駒がその方向の次の矢印へ直進する。どの矢印から開始しても盤外へ出ないようにする最少の矢印変更数を求める。

## API

`compass_arrow_retention(board)`。文字は . ^ > v < 。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/CompassArrowRetention.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=compass_arrow_retention({"^","^"}); assert(p && p->first==1);
}
~~~
{% endraw %}

## 正当性

各矢印の進行方向に別の矢印があれば有限盤の次の状態が常に存在し、いつか循環する。向きが無効な各矢印は少なくとも一回変更が必要。見える相手は他の矢印の位置だけで決まり、各変更は独立である。

## 計算量・制約

時間 $O(HW)$、出力を除く空間 $O(H+W)$。
