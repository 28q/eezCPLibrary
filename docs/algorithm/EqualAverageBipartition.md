---
title: 2 つの非空袋に分けて平均を等しくする
documentation_of: ../../daily/algorithm/EqualAverageBipartition.hpp
---

すべての品を 2 つの非空袋に分配し、両袋の値の算術平均を一致させる。 一方に入れる元添字集合、または不可能を返す。

## API

名前空間は `eez::daily`。`same_average_bag_subset(values)`。$N\le32$ 専用（上限超は `length_error`）。結果の補集合がもう片方。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/EqualAverageBipartition.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    auto s=same_average_bag_subset(A{1,2,3,4}); assert(s && s->size()==2);
}
~~~

## 正当性と計算量

総和を $S$ とすると、袋 $I$ の平均が全体と一致する条件は $\sum_{i\in I}(Na_i-S)=0$。添字を左右半分に分け、一方の部分和の符号を反転した値を他方の表で探す。空集合と全体集合は除く。ある左部分和につき、最小・最大マスクを両方残せば、右マスクが空または全体の場合の除外による取りこぼしもない。

品数 $N$ として時間 $O(N2^{\lceil N/2\rceil})$、追加空間 $O(2^{\lceil N/2\rceil})$。
