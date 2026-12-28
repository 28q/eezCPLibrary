---
title: 隣接移送で全項の差を1以下にする最少回数を求める
documentation_of: ../../daily/algorithm/NearlyEqualNeighborTransfers.hpp
---

符号付き整数列に対して、隣接する二項の間で1単位を移す。最終的な最大値と最小値の差を高々1にする最少回数を求める。

## API

`eez::daily::nearly_equal_neighbor_transfers(a)`

moves、実現する target、各境界を右向きに通る符号付き正味流量 flow_right。 $N\le30000$。各操作を1回と数え、負の値も許す。

**計算量：** 平均の床を引いた余りを $R$ として $O(N(R+1))$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/NearlyEqualNeighborTransfers.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=nearly_equal_neighbor_transfers({0,0,5}); assert(q.moves==4 && q.target.back()==2);
}
~~~

## 成立する理由

終値は平均の床と天井だけで、高い位置は R 個。i 項中の高い位置数を j としてDPし、各境界で元と目標の接頭和の差の絶対値を課す。この差の正味流量を各境界に通すことで下界を達成できる。

**関連問題：** [ABC307G](https://atcoder.jp/contests/abc307/tasks/abc307_g)
