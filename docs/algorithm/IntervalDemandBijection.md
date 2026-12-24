---
title: 受け取り可能区間の異なる注文に全品を一対一で割り当てる
documentation_of: ../../daily/algorithm/IntervalDemandBijection.hpp
---

各注文の許容値の閉区間と品物の値が与えられる。各注文にちょうど 1 個の許容品を、一品も重ねず割り当てる。 全品を使い切る元添字の割当、または不可能を返す。

## API

名前空間は `eez::daily`。`interval_item_bijection(low,high,items)`。戻り値の $i$ 番目は注文 $i$ に使う品の元添字。長さ不一致や逆転区間は `nullopt`。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/IntervalDemandBijection.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    auto w=interval_item_bijection(A{1,2},A{3,2},A{2,3}); assert(w && (*w==std::vector<std::size_t>{1,0}));
}
~~~

## 正当性と計算量

右端の小さい注文から処理し、その左端以上で最も小さい未使用の品を当てる。任意の解でそれより高い品を受け取っていたら、その 2 品を交換できる。他方の注文はより遅い右端を持ち、もともと小さい品を許すので大きい方も許す。この交換により実現可能性を失わない。

注文数 $N$ として時間 $O(N\log N)$、追加空間 $O(N)$。
