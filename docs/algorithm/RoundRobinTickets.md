---
title: 巡回キューでの固定必要回数の各要素完了時刻
documentation_of: ../../daily/algorithm/RoundRobinTickets.hpp
---

## 問題

各客の必要チケット枚数に対し、先頭が1枚受け取り、未完了なら最後尾に回る。全員の完了時刻を枚数に比例せず求める。

## API

`round_robin_tickets(need)` は元の客番号順の完了時刻列を返す。

開始時刻0、1枚に1単位時間。0枚の客は時刻0で完了。

## 計算量

N は入力要素数。 時間 $O(N\log N)$、領域 $O(N)$。

## なぜ正しいか

k 枚必要な客は k 周目に完了する。前の k−1 周までの総発券数に、自分までに残っている客数を加える。枚数順と Fenwick 木で後者を数える。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/RoundRobinTickets.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto t=round_robin_tickets(std::vector<std::uint32_t>{2,3,2}); assert(t[0]==4 && t[2]==6);
}
~~~
{% endraw %}
