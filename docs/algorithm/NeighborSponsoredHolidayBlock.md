---
title: 両隣から無料化できる連続休日を最小費用で作る
documentation_of: ../../daily/algorithm/NeighborSponsoredHolidayBlock.hpp
---

各日を有料で選ぶか、既に両隣が選ばれた日を無料で追加できる。連続して少なくとも $K$ 日を選ぶための最小費用と購入日を求める。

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
