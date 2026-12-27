---
title: 同じチームの参加者を別々の卓につける席割りを構成する
documentation_of: ../../daily/algorithm/DistinctTableTeamSeating.hpp
---

各チームの人数と、各卓に座れる人数の上限が与えられる。同じチームから同じ卓には一人まで配置できる。 全員が座れるかを判定し、可能なら各チームが使う卓を返す。

## API

`distinct_table_team_seating(teams,tables)`。結果の卓番号は0始まり。チーム数、卓数、合計参加人数は各100万以下。

~~~cpp
#include "daily/algorithm/DistinctTableTeamSeating.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<unsigned> a{2,2,1}, b{2,2,1}; auto z=distinct_table_team_seating(a,b); assert(z && (*z)[0].size()==2);
}
~~~

## 正当性と計算量

現在のチームは空きが最も多い卓から一席ずつ取ってよい。より少ない卓に座っていた場合、優先した卓に空席があれば移す。満席なら、優先卓の他チーム数の方が多いため一方だけに座っている他チームと交換できる。チーム単位で抜き出した卓を最後に一括で戻す。

人数合計 $S$、チーム数 $N$、卓数 $M$ で時間 $O(N+(S+M)\log(M+2))$、出力込み空間 $O(N+M+S)$。
