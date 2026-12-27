---
title: 隣接濃度差の閾値を満たす3×3領域だけで画像を平滑化する
documentation_of: ../../daily/algorithm/SmoothPatchAverageFilter.hpp
---

非負濃度の整数画像と閾値に対し、全12本の内部隣接辺の濃度差が閾値以下となる3×3領域を有効とする。各領域の平均を切り捨て、各画素をそれを含む有効領域の平均値の平均（切り捨て）に置き換える。

## API

`smooth_patch_average_filter(image,threshold)`。二段階の切り捨てを区別する。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/SmoothPatchAverageFilter.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    Matrix a{{1,1,1},{1,4,1},{1,1,1}}; auto b=smooth_patch_average_filter(a,3); assert(b[1][1]==1);
}
~~~
{% endraw %}

## 正当性

各3×3の有効性と平均は元画像だけから定まる。有効なら9セルに同じ切り捨て平均を足し、全領域処理後に参加領域数で割ることで順序による差を除く。

## 計算量・制約

時間・空間ともに $O(HW)$。
