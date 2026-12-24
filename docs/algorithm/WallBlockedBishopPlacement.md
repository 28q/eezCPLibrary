---
title: 遮る壁のある盤面にビショップを最大配置する
documentation_of: ../../daily/algorithm/WallBlockedBishopPlacement.hpp
---

床と壁の盤面に対し、二つの駒が壁のない同じ斜線上に来ないよう、床に置けるビショップの最大個数と配置を求める。

## API

`wall_blocked_bishop_placement(field)`（名前空間 `eez::daily::board`）

`.` が置けるセル、`#` は置けず斜線を遮る壁。`vector<Cell>` に最大配置を返す。単に配置禁止で斜線を通過できるルールとは異なる。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/WallBlockedBishopPlacement.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto v=wall_blocked_bishop_placement({".#.","###",".#."});
    assert(v.size()==4);
}
~~~
{% endraw %}

## 判定の根拠

壁で分断された右下がりの斜線区間と左下がりの斜線区間を二部の頂点にする。一つの床セルはそれぞれ一つずつの区間を使う辺。互いに攻撃しないことは選んだどの二辺も端点を共有しないことと同値なので、最大マッチングが解になる。

## 計算量と契約

床セル数 $F$、斜線区間数 $V$ として時間 $O(HW+F\sqrt V)$、空間 $O(HW)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
