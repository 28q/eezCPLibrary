---
title: 2 袋を最大 K 回交換して片方の総和を最大にする
documentation_of: ../../daily/algorithm/BudgetedBagSwaps.hpp
---

2 袋 $P,Q$ の間で各手 1 個ずつ交換できる。高々 $K$ 手を許す。 交換後の $P$ の総和の最大値を返す。

## API

名前空間は `eez::daily`。`maximum_sum_after_cross_swaps(p,q,k)`。袋のサイズは異なってもよく、交換は省略可能。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/BudgetedBagSwaps.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(maximum_sum_after_cross_swaps(A{1,8},A{2,7,9},1)==17);
}
~~~

## 正当性と計算量

最終的に外へ出る品と入る品の個数は一致し、各々高々 $K$。送り出す品は最小側、入れる品は最大側から選ぶのが最適。各 1 個を対にした差が正の間だけ交換すれば、使うべき個数も同時に決まる。

両袋の要素数の和 $N$ として時間 $O(N\log N)$、追加空間 $O(N)$。
