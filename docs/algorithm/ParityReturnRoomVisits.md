---
title: 訪問回数の偶奇で遷移先が変わる機能グラフの初回到達時刻
documentation_of: ../../daily/algorithm/ParityReturnRoomVisits.hpp
---

## 問題

部屋iは奇数回目の訪問後に以前の部屋next[i]へ戻り、偶数回目はi+1へ。最初の部屋から各部屋を初めて訪れる日を剰余で算出する。

## API

`parity_room_first_days(next,mod)` は長さ $N$ の各部屋の初訪問日。$0\le next_i\le i$、最初の部屋が 0 日目。`mod` は正の `uint32_t`（合成数も可）。

## 計算量

時間 $O(N)$、出力以外の空間 $O(1)$。

## なぜ正しいか

初めて部屋 $i$ に来た時点では、より前の部屋の訪問回数はすべて偶数。$next_i$ に戻ってから $i$ に再到達するまでの所要日数は、初訪問日差 $d_i-d_{next_i}$ と等しい。戻る一日・次室への一日も足して $d_{i+1}=2d_i-d_{next_i}+2$。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/ParityReturnRoomVisits.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int>a{0,0,2};assert((parity_room_first_days(a,100)==std::vector<std::uint32_t>{0,2,6}));
}
~~~
{% endraw %}
