---
title: K 本の同時処理を容量付き資源で継続できる最大時間
documentation_of: ../../daily/algorithm/SwappableBatteryRuntime.hpp
---

容量の異なる資源がある。各整数時刻に相異なる $K$ 個の資源を選び、それぞれの残容量を 1 減らす。各時刻に選び直してよい。 非負残容量を保って毎時刻 $K$ 個を選べる最大整数時刻数を求める。

## API

`synchronized_battery_minutes(capacity, devices)` は `uint64_t` 分数を返す。$K=0$ は `invalid_argument`。電池は非負32ビット容量、個数は32ビット範囲内。電池が足りなければ 0。

~~~cpp
#include "daily/algorithm/SwappableBatteryRuntime.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> cells{3,3,3};
    assert(synchronized_battery_minutes(cells,2)==4);
}
~~~

## 正当性と計算量

期間 $t$ では各電池を高々 $t$ 分しか使えないので、$\sum_i\min(a_i,t)\ge Kt$ が必要。逆にこの条件なら電池ごとの使用時間を合計 $Kt$ まで切り詰め、長さ $t$ の横列 $K$ 本に順に詰める。境界をまたいだ電池の前後は時刻が重ならないので実行できる。

総容量 $S$、電池数 $N$ として時間 $O(N\log(S+2))$、追加空間 $O(1)$。
