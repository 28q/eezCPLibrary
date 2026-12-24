---
title: 挿入・削除・置換で目標の多重集合にする
documentation_of: ../../daily/algorithm/BagEditTariff.hpp
---

多重集合 $P,Q$ と、個体 1 個の挿入・削除・別ラベルへの置換にかかる一律料金が与えられる。 変換の最小総費用を求める。

## API

名前空間は `eez::daily`。`minimum_multiset_edit_cost(p,q,insert,erase,replace)`。各料金は 32 bit。最小費用が 64 bit を超える場合は `overflow_error`。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/BagEditTariff.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(minimum_multiset_edit_cost(A{1,2,2},A{2,3},4,2,3)==5);
}
~~~

## 正当性と計算量

両者に共通な個体を最大限無料で対応させる。余剰個数 $u$ と不足個数 $v$ につき、置換で両方を 1 減らす費用と、削除・挿入の和を比較すればよい。余分な中間ラベルを介しても、料金非負かつ同じ操作の定額制なので節約にならない。

両袋の要素数の合計 $N$、値の種類 $D$ として時間 $O(N\log D)$、追加空間 $O(D)$。 対数の引数は計算量表記では最低 2 とする。
