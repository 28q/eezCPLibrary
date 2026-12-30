---
title: 複数周期列と使用可能数上限で目標個数に到達する最早時刻
documentation_of: ../../daily/algorithm/CappedPeriodicProduction.hpp
---

機械 $i$ は時刻 $p_i,2p_i,\ldots$ に 1 個ずつ生産し、合計 $c_i$ 個で停止する。 総在庫が $T$ に達する最初の時刻を求める。

## API

名前空間は `eez::daily`。`earliest_stock_completion(period,quota,target)`。容量不足は `nullopt`。周期 0 または配列長不一致は `invalid_argument`。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/CappedPeriodicProduction.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(earliest_stock_completion(A{2,3},A{2,4},4)==6);
}
~~~

## 正当性と計算量

時刻 $t$ までの生産数は機械ごとに $\min(c_i,\lfloor t/p_i\rfloor)$。総和が $T$ 以上かは単調で、最後の機械の完了時刻までを二分探索できる。

機械数 $N$、最終完了時刻 $H$ として時間 $O(N\log H)$、追加空間 $O(1)$。 対数の引数は計算量表記では最低 2 とする。
