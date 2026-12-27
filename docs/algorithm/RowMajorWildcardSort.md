---
title: 空欄を補い行列を並べ替えて全体を昇順にする
documentation_of: ../../daily/algorithm/RowMajorWildcardSort.hpp
---

非負整数の盤で0は任意の正整数に補える。行全体と列全体をそれぞれ並べ替えた後、行優先に全て非減少とする補完と並べ替えを求める。

## API

`row_major_wildcard_sort(a)`。返す行順・列順は元の添字。完成盤は並べ替え後の順に格納する。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/RowMajorWildcardSort.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=row_major_wildcard_sort({{0,3},{1,0}}); assert(p && p->completed.back().back()==3);
}
~~~
{% endraw %}

## 正当性

各行の既知最小・最大の区間を昇順に並べ、境界で逆転すれば不可能。次に各行で同値列をまとめ、値の小さい群から大きい群への先行関係を補助頂点で線形本数の辺にする。列のトポロジカル順を得られれば、空欄は直前の値で補える。

## 計算量・制約

$S=HW$ として時間 $O(S\log W+H\log H+H+W+S)$、空間 $O(H+W+S)$。
