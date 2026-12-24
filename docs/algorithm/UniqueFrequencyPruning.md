---
title: 削除後の正頻度を相異ならせる
documentation_of: ../../daily/algorithm/UniqueFrequencyPruning.hpp
---

ラベル別の個数が与えられる。1 個ずつ削除し、正の頻度をどの 2 ラベル間でも異なるようにする。 最小削除数を求める。

## API

名前空間は `eez::daily`。`distinct_frequency_deletions(counts)` は最小削除数。何ラベルでも 0 にできる。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/UniqueFrequencyPruning.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(distinct_frequency_deletions(A{3,3,3})==3);
}
~~~

## 正当性と計算量

元頻度の降順に最終頻度を割り当てる。最終正頻度も同じ順にできることは交換から従う。従って、直前の値未満で可能な最大値を残すと、以後の任意の選択肢を失わない。0 まで下がった残りはすべて消す。

色数 $D$ に対して時間 $O(D\log D)$、追加空間 $O(D)$。
