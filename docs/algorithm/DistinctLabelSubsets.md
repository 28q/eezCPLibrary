---
title: 全て異なるラベルからなる品の選び方を数える
documentation_of: ../../daily/algorithm/DistinctLabelSubsets.hpp
---

ラベル付きの品から $K$ 個を選び、同じラベルを二つ以上使わない。等しいラベルでも個々の品は区別する。 条件を満たす添字部分集合の個数を指定した法で求める。

## API

`distinct_label_subsets(labels,k,mod)`。法は正の32ビット。空選択は1の剰余。ラベルは符号付き32ビット。 `distinct_label_subsets_exact(labels,k)` は64ビットの厳密値、答えが表現不能のときだけ `nullopt`。

~~~cpp
#include "daily/algorithm/DistinctLabelSubsets.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::int32_t>a{2,2,3,4}; assert(distinct_label_subsets(a,2,100)==5 && distinct_label_subsets_exact(a,2)==5);
}
~~~

## 正当性と計算量

ラベルごとに個数 $f$ をまとめると、そのラベルには「使わない」一通りと「一つ使う」$f$ 通りがある。各ラベルで $dp_j\mathrel{+}=f dp_{j-1}$ を降順に行うと同じラベルを二度選ばない。

種類数 $D$ に対し時間 $O(N\log(D+2)+DK)$、空間 $O(D+K)$。
