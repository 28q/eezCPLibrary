---
title: 選択点の両隣が既選択なら費用0となる連続 K 点の最小選択費用
documentation_of: ../../daily/algorithm/NeighborSponsoredHolidayBlock.hpp
---

各位置の選択費用があり、既に両隣が選択されている位置は費用0で追加できる。少なくとも K 点連続して選択されるようにする最小費用と有料選択位置を求める。

## API

`eez::daily::neighbor_sponsored_holiday_block(a,k)`

cost、対象の半開区間 left,end、購入する添字 paid。費用非負、0≤K≤N。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/NeighborSponsoredHolidayBlock.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(neighbor_sponsored_holiday_block({3,1,4,1,5},2).cost==2);
}
~~~

## 成立する理由

選ばれたブロックの両端は購入日で、購入日間の距離は2以下。先頭の購入日から長さ K に初めて届く購入日までなら長さは K か K+1。各範囲の最小値は、1日前か2日前の安い方を使う2状態 DP の min-plus 積で求められる。

**関連問題：** [ABC456F](https://atcoder.jp/contests/abc456/tasks/abc456_f)
