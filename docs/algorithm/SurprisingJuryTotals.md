---
title: 三値の和と最大値−最小値の制約下で最大値閾値を満たす組数最大化
documentation_of: ../../daily/algorithm/SurprisingJuryTotals.hpp
---

各人に三つの整数点（0から10）が付き、合計だけが与えられる。点差は最大2で、最大と最小の差が2の人をちょうど $S$ 人とする。 三点中の最高点が基準 $P$ 以上になる人数の最大値を返す。

## API

`surprising_jury_totals(totals,s,p)`。合計は0..30。例外人数が実現できないなら `nullopt`。閾値10超は全員未達。

~~~cpp
#include "daily/algorithm/SurprisingJuryTotals.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<unsigned>a{15,13,11}; assert(surprising_jury_totals(a,1,5)==3 && !surprising_jury_totals(a,4,5));
}
~~~

## 正当性と計算量

三点の全組を定数個調べ、合計ごとに通常と例外それぞれで閾値達成可能かを得る。通常の得点から例外に切り替えたとき増える達成人数を計算し、可能な人から増分上位 $S$ 人を採用する。

人数 $N$ に対し時間 $O(N)$、空間 $O(1)$（点域0..10）。
