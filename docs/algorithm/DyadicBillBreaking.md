---
title: 二冪額面を半分に両替して指定額を作る
documentation_of: ../../daily/algorithm/DyadicBillBreaking.hpp
---

$1,2,4,\ldots$ の額面からなる手持ち硬貨がある。1 手で 2 以上の一枚を半額 2 枚に替える。余りは使用しなくてよい。 部分集合でちょうど指定額を支払うための最小両替数を求める。

## API

名前空間は `eez::daily`。`minimum_dyadic_bill_splits(coins,target)`。二冪でない入力や達成不能なら `nullopt`。目標額は 64 bit。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/DyadicBillBreaking.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(minimum_dyadic_bill_splits(A{8},3)==3);
}
~~~

## 正当性と計算量

下位ビットから処理し、必要な額面があれば優先して支払う。手元のより小さい硬貨 2 枚は将来の支払いについて、上の額面 1 枚と等価なので無料で繰り上げる。不足時は直近の大きい額面を分割する。いずれの解でも不足ビットまでの各レベルに 1 回ずつ分割が必要で、最も近い親を選べばその下界に一致する。

要素数 $N$、目標のビット幅 $W=64$ として時間 $O(N+W^2)$、追加空間 $O(W)$。
