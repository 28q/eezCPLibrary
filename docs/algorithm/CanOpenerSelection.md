---
title: 補助要素も選択数に含める解除制約付き最大価値選択
documentation_of: ../../daily/algorithm/CanOpenerSelection.hpp
---

そのまま食べる缶、缶切りが必要な缶、最大 $c_i$ 缶を開ける缶切りがある。持込枠 $K$ は缶切りにも 1 枠かかる。 食べられる缶の価値の最大和を求める。

## API

名前空間は `eez::daily`。`maximum_openable_can_value(ready,locked,openers,k)`。缶や缶切りを使わなくてもよく、枠は上限。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/CanOpenerSelection.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(maximum_openable_can_value(A{4},A{10,9},A{2},3)==19);
}
~~~

## 正当性と計算量

開ける缶数 $j$ を固定すると、価値の上位 $j$ 缶と、容量和が $j$ に達するまでの上位缶切りを持つのが最適。余った枠にはそのまま食べる缶の高い順を詰める。$j$ を増やすと必要缶切り数は単調で、走査と累積和で全集合を試す必要はない。

品数 $N$ に対し時間 $O(N\log N)$、追加空間 $O(N)$。
