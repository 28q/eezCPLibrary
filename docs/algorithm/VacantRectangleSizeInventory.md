---
title: 障害物を含まない全高さ・幅の軸平行長方形の個数
documentation_of: ../../daily/algorithm/VacantRectangleSizeInventory.hpp
---

空き・障害物の盤面に対し、すべての高さと幅の組について、障害物に重ならずに長方形を置ける左上隅の個数をまとめて求める。

## API

`vacant_rectangle_size_inventory(g)`。0は空き、1は障害物。配置は移動したものを区別し、高さ・幅は交換しない。縦横正。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/VacantRectangleSizeInventory.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto a=vacant_rectangle_size_inventory({"00","00"});
    assert((a==std::vector<std::vector<std::int64_t>>{{4,2},{2,1}}));
}
~~~
{% endraw %}

## 正当性

各底行について縦の空き連長を並べる。横区間の高さはその区間の最小連長まで選べる。各区間を最小値の最右列に割り当てると、そこから伸ばせる左側選択肢 A 個・右側 B 個に対し、幅ごとの個数は二つの連続した1列の畳み込みで台形になる。幅方向の二階差分の4点に加算し、最後に最小連長以上を高さ方向に累積する。

## 計算量・制約

時間・領域 $O(HW)$。総配置数ではなく各サイズの個数を64ビットで返す。
