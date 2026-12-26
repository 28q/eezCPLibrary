---
title: 各順位の得票数を上位から比べて全候補を順位付けする
documentation_of: ../../daily/algorithm/PositionalBallotRankings.hpp
---

各投票用紙は全候補を重複なく並べた順位表。第一位票が多い候補を上に置き、同数なら第二位票、以後同様。全順位が同じなら候補番号の小さい方を優先する。 全候補の最終順位と候補別の順位票数を返す。

## API

`positional_ballot_rankings(n,ballots)`。候補は0..N-1。各用紙は順列でなければ例外。用紙なしなら元番号順。

~~~cpp
#include "daily/algorithm/PositionalBallotRankings.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::vector<std::size_t>> b{ {1,0,2},{0,1,2} }; auto r=positional_ballot_rankings(3,b); assert((r.order==std::vector<std::size_t>{0,1,2}));
}
~~~

## 正当性と計算量

各有効票から候補・順位の組の頻度表を作る。規則は各候補の頻度ベクトルを上位順位から比較する辞書順そのものなので、これを降順、同点を番号順に整列すればよい。

用紙数 $V$、候補数 $N$ に対して時間 $O(VN+N^2\log(N+2))$、空間 $O(N^2)$。
