---
title: 回転・反転・平行移動で一致する星団を同じ種類に分類する
documentation_of: ../../daily/algorithm/DihedralStarClusters.hpp
---

二値の星図から8近傍でつながる星団を取り出す。同じ形を回転・鏡映・平行移動した星団に同じ種類番号を割り当てた盤を求める。

## API

`dihedral_star_clusters(stars)`。90度単位の回転・鏡映を許す。拡大や縮小は許さない。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/DihedralStarClusters.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto a=dihedral_star_clusters({"10001","11011"}); assert(a[0][0]==1 && a[0][4]==1);
}
~~~
{% endraw %}

## 正当性

各連結成分について8通りの座標変換を施し、それぞれを左上原点に平行移動して座標列をソートする。最小の列は許した変換で一致する場合に限り等しい正規形となる。

## 計算量・制約

$S=HW$ として時間 $O(S\log S)$、空間 $O(S)$。正規形は座標列の辞書順で確定的に比較する。
