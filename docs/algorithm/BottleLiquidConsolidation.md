---
title: 全量を最少本数の瓶に集め、注ぐ量も最小にする
documentation_of: ../../daily/algorithm/BottleLiquidConsolidation.hpp
---

各瓶の容量と現在量が与えられる。瓶の間で液体をこぼさず移せる。 空でない瓶数を最小化し、その中で移動した総量を最小化する。

## API

名前空間は `eez::daily`。`minimum_remaining_bottles(capacity,water,volume_limit=2000000)`。結果は個数と移動量の組。不正容量は `invalid_argument`、総量が制限を超えれば `length_error`。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/BottleLiquidConsolidation.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    auto ans=minimum_remaining_bottles(A{4,5,8},A{4,2,1}); assert(ans.first==1 && ans.second==6);
}
~~~

## 正当性と計算量

最後に使う瓶集合の容量和は総量以上でなければならず、これで十分。その集合に元々入っていた液体を動かさず、外から空き容量へ直接移せるので、移動量は全量から元々残る量を引いた値。容量和を全量で打ち切った DP で、まず選択数、次に保持量を比較する。

正の総量 $S$、瓶数 $N$ として時間 $O(NS)$、追加空間 $O(S)$。総量 0 では時間 $O(N)$、追加空間 $O(1)$。
