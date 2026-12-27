---
title: 同数の板に分け、最短板の差を抑えながら各組の最短板の総和を最大化する
documentation_of: ../../daily/algorithm/ToleranceBarrelStaves.hpp
---

全板を $N$ 組へ同じ本数ずつ分ける。各組の容量はその組の最短板の長さで、全組の容量の差は $L$ 以下でなければならない。 容量総和の最大値を返す。条件を満たせないなら解なし。

## API

`tolerance_barrel_staves(values,per_group,tolerance)`。板数100万以下、長さ非負32ビット、組の大きさ正で割り切れること。

~~~cpp
#include "daily/algorithm/ToleranceBarrelStaves.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>a{1,2,4,8}; assert(tolerance_barrel_staves(a,2,3)==5);
}
~~~

## 正当性と計算量

全体の最短板は必ず一組の最短板なので、許容値は全体最小から $L$ 以内。昇順の板のうちこれを満たす個数を $M$ とする。0始まりで $j$ 番目の最短板の添字は、これ以前の組に入る板数から $jK$ 以下、あとに必要な最短板数から $M-N+j$ 以下。二上限の小さい方を選ぶと隣接添字差は1以上 $K$ 以下で、間の板を直前の組に入れ余った大きい板で満たせる。

時間 $O(S\log S)$、空間 $O(S)$（$S$ は板数）。
