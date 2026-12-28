---
title: 複数の閉長方形が各問い合わせ点を何重に覆うか一括計算する
documentation_of: ../../daily/algorithm/BatchRectangleCoverageDepth.hpp
---

整数の軸平行閉長方形列と問い合わせ点列を与える。各点について、その点を境界も含めて覆う長方形の個数を求める。線分・点に退化した長方形も許す。

## API

`batch_rectangle_coverage_depth(rects,points)`。座標差や面積に依存しない。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/BatchRectangleCoverageDepth.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    std::vector<ClosedCoverageRect>a{{-1,0,1,2},{0,1,0,1}}; auto v=batch_rectangle_coverage_depth(a,{{1,0},{0,-1}});assert(v[0]==2 && v[1]==1);
}
~~~
{% endraw %}

## 正当性

xを昇順に掃引し、同じxで開始・点問合せ・終了の順に処理すると閉区間の両端を正しく含む。yの閉区間を差分Fenwickで加減し、各点の接頭和が被覆枚数。

## 計算量・制約

長方形 $R$ 枚・点 $Q$ 個として時間 $O((R+Q)\log(R+Q+1))$、空間 $O(R+Q)$。
