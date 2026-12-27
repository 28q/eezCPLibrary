---
title: 毎年の新規参加後に最強の一人が優勝して引退する大会の歴代優勝者を求める
documentation_of: ../../daily/algorithm/AnnualStrongestRetirement.hpp
---

各参加者の加入年と強さは既知。加入年以降に一度優勝するまで参加し、各年には最高の強さの一人が優勝して以後は参加しない。 指定した期間内の各年の優勝者番号を返す。

## API

`annual_strongest_retirement(entrants,first_year,years)`。参加者は `{year,strength}`。開始年より前の登録は不可、強さ同点は元番号が小さい方。空の年は `nullopt`。

~~~cpp
#include "daily/algorithm/AnnualStrongestRetirement.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::int32_t,std::int32_t>> a{ {1,4},{1,2},{2,3} }; auto z=annual_strongest_retirement(a,1,3); assert(z[0]==0 && z[1]==2 && z[2]==1);
}
~~~

## 正当性と計算量

参加年の昇順に入力を読んで、その年に参加する全員を最大ヒープに追加する。その後一人だけ最大を抜けば未優勝の参加者だけが次年に残り、年順の規則をそのまま満たす。

参加者 $N$、年数 $Y$ に対して時間 $O(N\log(N+2)+Y)$、空間 $O(N+Y)$。
