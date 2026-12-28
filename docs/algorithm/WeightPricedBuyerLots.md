---
title: 重さの異なる品を個数上限付きの買手へ割り当て、従量価格の総収入を最大化する
documentation_of: ../../daily/algorithm/WeightPricedBuyerLots.hpp
---

品は不可分で重さを持つ。買手は個数上限を持ち、品の重さに自分の単価を掛けた額を払う。 最大収入と各品の売却先番号を返す。未販売の品は空。

## API

`weight_priced_buyer_lots(weight,buyers)`。買手は(個数上限,単価)。非負32ビット、売上が64ビットを超える場合は例外。

~~~cpp
#include "daily/algorithm/WeightPricedBuyerLots.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>w{1,5,3};std::vector<std::pair<std::uint32_t,std::uint32_t>>b{ {1,4},{1,2} };assert(weight_priced_buyer_lots(w,b).first==26);
}
~~~

## 正当性と計算量

価格が非負なので重い品から採用できる。二つの割当で重い品の単価が低ければ交換して損をしない。単価順の枠を個数だけ順に消費すれば、巨大な枠数を展開する必要はない。

品数 $N$、買手数 $M$ として時間 $O(N\log(N+2)+M\log(M+2))$、空間 $O(N+M)$。
