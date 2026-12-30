---
title: 二種類の辺費用体系を途中で一度変更する最短路
documentation_of: ../../daily/algorithm/SingleModeSwitchTrip.hpp
---

## 問題

非対称も許す都市間距離表に対し、前半と後半で料金規則が異なる移動の最少料金と乗換地点。

## API

`single_switch_trip(dist,a,b,c,s,t)`。`uint32_t` 距離の正方行列。車は距離×`a`、列車は距離×`b`+`c`、車→列車だけが許される。`(uint64_t最少料金,最小番号の最適切替点)` を返す。最適値が範囲外なら `overflow_error`。

## 計算量

時間 $O(N^2)$、入力以外の空間 $O(N)$。

## なぜ正しいか

切替点を $v$ とすると、前半の順向き車最短路と後半の逆向き列車最短路は独立に選べる。密な二つのグラフで各一度 Dijkstra 法を行い、和の最小を取る。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/SingleModeSwitchTrip.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::vector<std::uint32_t>>d{{0,1,8},{4,0,1},{4,5,0}};
    assert(single_switch_trip(d,5,2,1,0,2).first==6);
}
~~~
{% endraw %}
