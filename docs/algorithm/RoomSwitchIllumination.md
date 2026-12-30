---
title: 有向辺による頂点有効化と4近傍到達可能性の閉包
documentation_of: ../../daily/algorithm/RoomSwitchIllumination.hpp
---

$H\times W$ 格子の頂点と有向辺 $(u,v)$ の集合が与えられる。初期状態では左上頂点のみ有効かつ到達済みとする。到達済みの $u$ から辺 $(u,v)$ で $v$ を有効化できる。有効な4近傍頂点には移動できる。これらの操作の閉包として、全有効頂点集合と全到達可能頂点集合を求める。

関連する一般版: [到達頂点からの有効化を伴う到達可能性閉包](SwitchLitRoomAccess.hpp.html)。

## API

`room_switch_illumination(h,w,switches)`。各組は有向辺 $(u,v)$。有効化は単調で、無効化操作は行わない。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/RoomSwitchIllumination.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto a=room_switch_illumination(2,3,{{{0,0},{1,2}}});
    assert(a.lit[1][2]=='1'&&a.visited[1][2]=='0');
}
~~~
{% endraw %}

## 正当性

到達済み頂点の出辺はすべて適用してよい。有効化された頂点が既到達頂点と隣接するとき、および後から既到達頂点と隣接するときに探索キューへ追加する。探索終了時は適用可能な有効化・移動が残らない。

## 計算量・制約

$S$ 本の有向辺で時間・領域 $O(HW+S)$。
