---
title: 同じ箱内のどの 2 値も距離 D 以上にして詰める
documentation_of: ../../daily/algorithm/ValueSeparatedBoxes.hpp
---

整数の多重集合を、同じ箱の任意の 2 個の値が少なくとも $D$ 離れるように分ける。 全個体を詰める最少箱数と、各個体に使う箱番号を返す。

## API

名前空間は `eez::daily`。`minimum_value_separated_boxes(values,d)`。箱番号は 0 始まり。$D=0$ なら全品を 1 箱に入れられる（空は 0 箱）。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/ValueSeparatedBoxes.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    auto w=minimum_value_separated_boxes(A{1,1,3,4,5},2); assert(w.first==2);
}
~~~

## 正当性と計算量

値を昇順に処理する。箱の最終値が現在値より $D$ 以上小さければ、その箱を再利用できる。最終値が最小の箱ですら再利用できなければ、新しい箱が必要。この瞬間は各箱の最終値と今回の値のどの 2 個も距離 $D$ 未満なので、最終的な箱数の下界を実際に達成している。

要素数 $N$ として時間 $O(N\log N)$、出力を含む追加空間 $O(N)$。
