---
title: 取り除ける個数の範囲で残る色数を最小にする
documentation_of: ../../daily/algorithm/BudgetedClassErasure.hpp
---

多重集合から最大 $K$ 個削除できる。 残る異なる値の数の最小値を返す。

## API

名前空間は `eez::daily`。`fewest_remaining_classes(values,budget)`。予算が総数以上なら 0。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/BudgetedClassErasure.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(fewest_remaining_classes(A{3,3,4,5,5},3)==1);
}
~~~

## 正当性と計算量

一つの色を減らすにはその色の全個体を払う必要があり、一部削除に利益はない。必要額が小さい色から消すのが最適。色ごとの個数を昇順に並べ、予算を超える直前で止める。

要素数 $N$、色数 $D$ として時間 $O(N\log D)$、追加空間 $O(N)$。 対数の引数は計算量表記では最低 2 とする。
