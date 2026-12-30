---
title: 二値セル反転クエリと列優先接頭辞への最少任意交換回数
documentation_of: ../../daily/algorithm/ColumnMajorStarPacking.hpp
---

星と空きからなる長方形と、1セルの星の有無を反転する指示列が与えられる。各反転直後の盤について、星を列優先で先頭から詰めるのに必要な任意2セル交換の最少回数を求める。交換は計算上だけ行い、次の指示には持ち越さない。

## API

`column_major_star_packing(g,toggles)`。1が星。座標は列優先順に格納し直す。反転前の答えは返さない。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ColumnMajorStarPacking.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert((column_major_star_packing({"01","00"},{{1,0},{0,0}})==std::vector<int>{1,0}));
}
~~~
{% endraw %}

## 正当性

星が p 個なら先頭 p セルの穴と外側の星を一対一に交換すれば十分で、これより少ない交換では穴を埋めきれない。反転で変わるのは1セルと先頭区間の端1セルだけなので、先頭内の星数を定数時間で維持できる。

## 計算量・制約

$Q$ 回の反転で時間 $O(HW+Q)$、領域 $O(HW+Q)$。縦横正。
