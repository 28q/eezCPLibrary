---
title: 指定セルまたは四方向の最寄り残存セルを削除する動的個数管理
documentation_of: ../../daily/algorithm/CrossBlastWalls.hpp
---

長方形格子の全セルが初め残存している。指定セルが残存していれば削除し、削除済みなら上下左右の各方向で最寄りの残存セルを同時に削除する。 各操作後の残存セル数を求める。

## API

`cross_blast_walls(h,w,queries)` は `vector<int64_t>` を返す。座標は `Cell{r,c}`。縦横は正の int、壁数は64ビット。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/CrossBlastWalls.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto a = cross_blast_walls(3, 3, {{1,1},{1,1},{1,1}});
    assert((a == std::vector<std::int64_t>{8,4,4}));
}
~~~
{% endraw %}

## 正当性

各行・各列に壊れた座標の極大連続区間だけを保存する。既に壊れた位置を含む区間の左右の直外は、存在すれば必ず最寄りの壁。更新前に四候補を取り出した後、各点の両軸の区間を連結すれば同時操作と一致する。

## 計算量・制約

爆破数 $Q$ に対し時間 $O(Q\log Q)$、領域 $O(Q)$。盤の全マスは確保しない。
