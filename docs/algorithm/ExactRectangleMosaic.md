---
title: 与えた長方形タイルに重なりも空隙もないか厳密に判定する
documentation_of: ../../daily/algorithm/ExactRectangleMosaic.hpp
---

軸に平行な正面積の整数長方形からなる集合を与える。全タイルがその外接長方形をちょうど一重に被覆するか調べ、違う場合は空隙または重複があるセル領域を返す。

## API

`exact_rectangle_mosaic(rects)`。各長方形は(x0,y0,x1,y1)の半開区間。空集合は盤なしとして拒否。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ExactRectangleMosaic.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    std::vector<MosaicRect>a{{0,0,1,2},{1,0,2,2}}; auto z=exact_rectangle_mosaic(a); assert(z.perfect);
}
~~~
{% endraw %}

## 正当性

x端点間の縦帯では被覆は一定。y端点で離散化した区間に掃引イベントを加減し、最小被覆と最大被覆がともに1なら帯全体が正しい。条件に反した葉に降りると反例領域が得られる。

## 計算量・制約

タイル数 $N$ に対して時間 $O(N\log N)$、空間 $O(N)$。座標積は計算しない。
