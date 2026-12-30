---
title: 到着列の容量付き分割で各組の最大待ち時間を最小化
documentation_of: ../../daily/algorithm/PassengerBusWait.hpp
---

## 問題

到着時刻を持つ乗客、使えるバス台数、定員が与えられる。バスは乗客がそろった時刻に出発できるとき、乗客の待ち時間の最大値を最小にする。

## API

`passenger_bus_wait(arrivals,buses,seats)` は最小の最大待ち時間・各バスの入力乗客番号を返す。

各バスは1便だけ、出発時刻を独立に選べる。入力時刻は uint32_t、到着順に整列不要。総定員不足なら nullopt。

## 計算量

$N$ は乗客数、$W$ は到着時刻の幅。 時間 $O(N\log N+N\log(W+2))$、領域 $O(N)$。

## なぜ正しいか

候補待ち時間を固定し、最も早い未乗車客から、定員と待ち時間を満たすだけ順に乗せる。担当が交差する2台は到着順の連続ブロックに直せるため、最初の便が取れる最長接頭辞を取っても残りの条件は悪化しない。必要台数の単調性で時間を二分探索する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/PassengerBusWait.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> t{1,2,10,12};auto s=passenger_bus_wait(t,2,2);
    assert(s && s->wait==2);
}
~~~
{% endraw %}
