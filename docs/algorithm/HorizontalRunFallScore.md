---
title: 同値の水平ランの一斉消去と落下で生じる連鎖得点を求める
documentation_of: ../../daily/algorithm/HorizontalRunFallScore.hpp
---

値の盤で、長さK以上の水平同値ランだけを全て同時に消し、残ったセルを各列で下に詰める。消せなくなるまでの得点と最終盤を求める。

## API

`horizontal_run_fall_score(board,k=3)`。0は空き、正整数は得点。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/HorizontalRunFallScore.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    Matrix a(1,std::vector<int>{3,3,3,2});assert(horizontal_run_fall_score(a).total==9);
}
~~~
{% endraw %}

## 正当性

各行についてランを確定してからまとめて消す。各列の残存セル順序を保ち下へ移すことで次ラウンドを再現し、非空の回は必ずセルが減る。

## 計算量・制約

セル数 $V$、消去回数 $R$ として時間 $O((R+1)V)$、空間 $O(V)$。
