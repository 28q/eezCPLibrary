---
title: 公差固定の等差数列を 1 組ずつ消す
documentation_of: ../../daily/algorithm/ConsecutiveHandErasure.hpp
---

非負整数の多重集合から、長さ $K$、公差 $d>0$ の等差数列を 1 本ずつ取り除く。 空にできるか判定する。

## API

名前空間は `eez::daily`。`consecutive_hand_erasable(values,k,d=1)`。要素列（頻度配列ではない）を渡す。$K=0$ または $d=0$ は `false`。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/ConsecutiveHandErasure.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(consecutive_hand_erasable(A{1,3,3,5},2,2));
}
~~~

## 正当性と計算量

現存する最小値はそれより小さい前任者がないため、すべて新しい組の先頭となる。その個数ぶん各後続値を引き、一つでも不足すれば不可能。成功した組を除いた残りに同じ議論を適用できる。

要素数 $N$、異なる値数 $D$ として時間 $O(N\log D)$、追加空間 $O(D)$。 対数の引数は計算量表記では最低 2 とする。
