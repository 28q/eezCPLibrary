---
title: 単位増減で最大と最小の差を縮める
documentation_of: ../../daily/algorithm/BudgetedValueSpread.hpp
---

非負整数の多重集合に対して、合計 $B$ 手以内で任意の要素を 1 ずつ増減する。 最大値と最小値の差の最小値を求める。

## API

名前空間は `eez::daily`。`minimum_unit_edit_spread(values,budget)`。空または 1 要素なら 0。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/BudgetedValueSpread.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(minimum_unit_edit_spread(A{1,1,9},5)==3);
}
~~~

## 正当性と計算量

幅を 1 減らすには、最小側を一段上げるか最大側を一段下げる必要がある。両端それぞれで段を進める限界費用は、その高さまで加わった要素数であり非減少。二つの非減少な費用列を安い順に取り出すのが最適で、次の元の高さまでまとめられる。両端が出会ったら終了。

要素数 $N$ として時間 $O(N\log N)$、追加空間 $O(N)$。
