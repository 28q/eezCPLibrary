---
title: 反復拡大された格子部分行列に常に現れる最大連結パターン
documentation_of: ../../daily/algorithm/PersistentMagnifiedPatch.hpp
---

各セルを同じ色の2×2で置換する拡大を繰り返す。元の二色盤から選ぶ四連結セル集合のうち、任意に大きな拡大段階にも平行移動で現れるものの最大サイズと一例を返す。

## API

`persistent_magnified_patch(board)`。B/W、最大20×20。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/PersistentMagnifiedPatch.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    Bits b;b.emplace_back("BW");assert(persistent_magnified_patch(b).size()==2);
}
~~~
{% endraw %}

## 正当性

十分に拡大すると元盤より大きい一色ブロックが並び、模様の外接矩形が跨ぐ境界は縦横それぞれ最大一本。元の隣接2×2色と境界位置の全組を試し、一致セルの最大連結成分を取る。縦・横しか跨がない場合も端の境界で含む。

## 計算量・制約

セル数 $V$ として時間 $O(16V(H+1)(W+1))$、空間 $O(V)$。
