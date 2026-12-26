---
title: 利用日を覆う期間乗車券の最安購入計画
documentation_of: ../../daily/algorithm/CalendarRidePasses.hpp
---

## 問題

利用日が昇順に並び、有効日数と価格の異なる期間券を何枚でも購入できる。全利用日を覆う料金の最小値と、購入日・券種を求める。

## API

`calendar_ride_passes(days,passes)` は `cost` と `(利用日インデックス,券種ID)` の `buys` を返す。`days` は狭義昇順の符号付き32ビット整数、券種 `(duration,price)` は正の日数、非負の符号付き32ビット価格。少なくとも1種類。購入日を含む連続 `duration` 日間に有効。

## 計算量

利用日数 $N$、券種数 $T$ として $O(NT+T)$ 時間、$O(N+T)$ 領域。日付の幅には依存しない。

## なぜ正しいか

最初の未被覆日を覆う券は、その日に買っても残りへの被覆は悪化しない。そこで各券をその日に買い、次の未被覆日からの最安料金を加える。逆順 DP で各券種の次の未被覆位置は左へしか動かず、各ポインタ更新は全体で線形。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/CalendarRidePasses.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> d{1,4,6,7,8,20};
    std::vector<std::pair<int,int>> p{{1,2},{7,7},{30,15}};
    assert(calendar_ride_passes(d,p).cost==11);
}
~~~
{% endraw %}
