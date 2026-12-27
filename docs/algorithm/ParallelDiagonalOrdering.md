---
title: 平行な斜め列それぞれを指定方向へ独立に整列する
documentation_of: ../../daily/algorithm/ParallelDiagonalOrdering.hpp
---

長方形の整数盤で、左上から右下へ向かう各対角線の要素をその対角線内で並べ替える。主対角線以下と上側で独立に昇順・降順を選んだ結果を求める。

## API

`parallel_diagonal_ordering(matrix,lower_descending,upper_descending)`。既定はいずれも昇順。主対角線は下側に含む。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ParallelDiagonalOrdering.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto a=parallel_diagonal_ordering({{3,9},{8,1}}); assert(a[0][0]==1 && a[1][1]==3 && a[0][1]==9);
}
~~~
{% endraw %}

## 正当性

同じ r−c のセルが一本の対角線であり、先頭は上辺または左辺にただ一つある。それぞれの値だけを取り出して希望方向にソートし、同じ場所へ戻す。

## 計算量・制約

時間 $O(HW\log(2+\min(H,W)))$、出力を除く空間 $O(\min(H,W))$。
