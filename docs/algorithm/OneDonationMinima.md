---
title: 各袋から高々一品だけ寄付して袋の最小値の和を最大にする
documentation_of: ../../daily/algorithm/OneDonationMinima.hpp
---

各袋に 2 品以上入っている。各袋は元の品のうち高々一つを他の任意の袋へ送れる。受け取る品数は無制限。 操作後の各袋の最小値の総和の最大値を求める。

## API

`maximum_one_donation_minima(bags)` は32ビット値の袋のリストから64ビットの最大値を返す。空なら 0、2 品未満の袋は `invalid_argument`、袋数は32ビット以内。

~~~cpp
#include "daily/algorithm/OneDonationMinima.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::vector<std::uint32_t>> b{ {1,8}, {2,4} };
    assert(maximum_one_donation_minima(b)==9);
}
~~~

## 正当性と計算量

各袋は元の第 2 最小値を超える最小値にはできない。全体の最小値を持つ袋だけはその値が上限なので、総和は第 2 最小値合計からその最小のものを引き全体最小を足した値以下。その袋を受取先として他全袋から最小値を送れば上限に一致する。

全品数 $N$ として時間 $O(N)$、追加空間 $O(1)$。
