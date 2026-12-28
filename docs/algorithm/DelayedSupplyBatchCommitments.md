---
title: 当期生産が次期から使える在庫で、一括要求の成立可否を順に求める
documentation_of: ../../daily/algorithm/DelayedSupplyBatchCommitments.hpp
---

初期在庫、各期の入荷量と一括需要が与えられる。期首在庫で需要全量を満たせない場合、要求は取り消され、在庫を消費しない。当期入荷は判定後に届く。 各要求を満たせたかと、各期末の在庫を返す。

## API

`delayed_supply_batch_commitments(initial,periods)`。periodsは(期末入荷,期首需要)。在庫と個数は非負。64ビット在庫を超える場合は例外。

~~~cpp
#include "daily/algorithm/DelayedSupplyBatchCommitments.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::uint32_t,std::uint32_t>>p{ {5,4},{0,5} };auto z=delayed_supply_batch_commitments(0,p);assert(!z[0].filled && z[1].filled);
}
~~~

## 正当性と計算量

各期の期首に使える未消費在庫だけを保持する。需要未満では部分消費せず、足りる場合だけ需要を差し引く。この後に入荷を加えると次期開始時の在庫と一致する。

期数 $D$ に対し時間・出力空間 $O(D)$、出力以外 $O(1)$。
