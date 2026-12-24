---
title: 分割不可の荷物を同じ合計の K 袋に分ける
documentation_of: ../../daily/algorithm/EqualSumParcelGroups.hpp
---

非負整数の荷物を全て、ちょうど $K$ 個の非空袋に分け、全袋の合計を等しくする。 可能かを判定する。

## API

名前空間は `eez::daily`。`equal_sum_parcel_groups(weights,k)`。$K=0$ は空入力のみ可。要素数が 22 を超えると `length_error`（ビットマスク DP の上限）。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/EqualSumParcelGroups.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(equal_sum_parcel_groups(A{4,3,2,3,5,2,1},4));
}
~~~

## 正当性と計算量

各袋の目標を $t$ と固定する。非負なら袋の途中の和が $t$ を超えることは許されず、ぴったり $t$ で次袋に進む。使用済み集合 $S$ で未完成袋の和は総使用量を $t$ で割った余りに決まるので、値ごとの組合せ DP ではなく 1 ビット追加で済む。$t=0$ は全要素 0 の場合で、非空条件だけ調べる。

荷物数 $N$ として時間 $O(N2^N)$、追加空間 $O(2^N)$。
