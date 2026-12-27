---
title: 各ベルトの向きを選び、トーラス盤の一斉移動を全単射にする
documentation_of: ../../daily/algorithm/BijectiveTorusBelts.hpp
---

各マスに縦・横・二種類の対角ベルトがあり、向きは両端のいずれかに選べる。トーラス上で全マスの駒を同時に1歩動かしても衝突しない向き付けの数を求める。

## API

`bijective_torus_belts(board,mod)`。記号は縦棒、ハイフン、左右の斜線。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/BijectiveTorusBelts.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(bijective_torus_belts({"---","---","---"},1000003)==8);
}
~~~
{% endraw %}

## 正当性

各出発点を二つの着地点を結ぶ無向辺とみなす。全頂点にちょうど1本を向けるには各連結成分が辺数＝頂点数でなければならない。この条件では成分は単閉路に木を付けた形。葉の向きは強制され、閉路だけが二択。多重辺・自己ループでも物理的な二方向の数は同じ。

## 計算量・制約

時間 $O(HW\,\alpha(HW))$、空間 $O(HW)$。
