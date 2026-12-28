---
title: 地区別の投票記録から勝者と余剰票・死票を集計する
documentation_of: ../../daily/algorithm/DistrictWastedVoteLedger.hpp
---

地区IDと二候補の票数が投票所ごとに与えられる。各地区につき、敗者の全票と勝者の過半数に要る票を超えた分を数える。 地区ごとの勝者・両候補の無効用票と、合計差の絶対値・総投票数を返す。比はこの二整数の商。

## API

<code>district_wasted_vote_ledger(n,precincts)</code>。地区は0始まり。同票・空の地区は例外。票は非負32ビット、全合計は64ビットに収まること。

~~~cpp
#include "daily/algorithm/DistrictWastedVoteLedger.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::tuple<std::size_t,std::uint32_t,std::uint32_t>>p{ {0,7,3},{0,1,0} };auto r=district_wasted_vote_ledger(1,p);assert(r.district[0].wasted_a==2 && r.gap_numerator==1);
}
~~~

## 正当性と計算量

地区の勝者を決めるのは地区内の票の合計で、投票所の分割に依存しない。勝者には過半数に必要な分だけを有効として残す。

地区数 $D$、投票所数 $P$ に対して時間 $O(D+P)$、空間 $O(D)$。
