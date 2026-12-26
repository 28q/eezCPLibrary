---
title: 内部に障害物を許す長方形の柵を最大面積で置く
documentation_of: ../../daily/algorithm/FenceClearRectangle.hpp
---

障害物のある盤面に、外周の全セルが空いている軸平行長方形を置く。内部には障害物があってもよいとき、最大面積と一つの配置を求める。

## API

`fence_clear_rectangle(g)`。空き0、障害物1。高さ1・幅1も許す。両端座標を含む。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/FenceClearRectangle.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto a=fence_clear_rectangle({"000","010","000"});
    assert(a&&a->area==9);
}
~~~
{% endraw %}

## 正当性

行数・列数の短い側から2本の境界線を選ぶ。境界線上に障害物があれば横方向の走査を切り、そうでなければ上下の間も通る列だけを左右の端の候補にする。各連続区間で最初と最後の通る列を使えば、その上下境界で最大の面積になる。

## 計算量・制約

時間 $O(HW\min(H,W))$、領域 $O(\max(H,W))$。
