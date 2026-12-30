---
title: 整数多重集合の連続三値・同値三個・同値二個への分割判定
documentation_of: ../../daily/algorithm/SuitMeldDecomposition.hpp
---

数字ごとの枚数から、同数 3 枚または連続する数字 3 枚を何度でも取り除く。必要に応じて同数 2 枚をちょうど一度使う。 すべての牌を取り切れるか判定する。

## API

名前空間は `eez::daily`。`suit_melds_possible(counts,require_pair=false)`。1 種の数系列を扱い、同一数字の枚数に上限 4 の仮定はない。他の役や字牌を自動判定しない。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/SuitMeldDecomposition.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(suit_melds_possible(A{2,3,1,1,1},true));
}
~~~

## 正当性と計算量

雀頭を使う場合はその数字をすべて試す。残りの最小数字で始まる順子が 3 本以上なら、同じ 9 牌を 3 組の刻子に変換できる。したがって余剰枚数の 3 での余りだけ新しい順子を始めれば十分であり、残りはその場で刻子にできる。先行 2 段で始めた順子の続きが払えない場合は不可能。

数字の種類数 $D$ として雀頭なしは時間 $O(D)$、ありは $O(D^2)$、追加空間はいずれも $O(1)$。
