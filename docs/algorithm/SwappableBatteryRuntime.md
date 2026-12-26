---
title: 電池を差し替えながら全端末を同時に動かす
documentation_of: ../../daily/algorithm/SwappableBatteryRuntime.hpp
---

容量の異なる電池と $K$ 台の端末がある。各分の開始時に電池を自由に割り当て直せるが、同じ電池を同じ分に複数台には使えない。 全端末が同時に動く最長の整数分数を求める。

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
