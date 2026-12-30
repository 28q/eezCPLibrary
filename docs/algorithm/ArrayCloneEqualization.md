---
title: 全多重集合の複製と要素交換による全値一致
documentation_of: ../../daily/algorithm/ArrayCloneEqualization.hpp
---

袋の複製に 1 手、任意の 2 袋間で品を 1 個ずつ交換するのに 1 手かかる。初めに袋は 1 個。 いずれかの袋を一色にする最小手数を求める。

## API

名前空間は `eez::daily`。`clone_and_swap_equalization(values)`。空なら 0。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/ArrayCloneEqualization.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(clone_and_swap_equalization(A{1,1,2,3,4})==5);
}
~~~

## 正当性と計算量

目標色が初めに $f$ 個であれば、複製 1 回で全体のその色の所持数は高々 2 倍。最終袋の複製元をさかのぼる鎖では、目標色を増やす 1 手につき最大 1 個で、交換も少なくとも $N-f$ 回必要。最も目標色の多い袋を複製してそこから必要なだけ交換すれば、1 段階ごとに在庫を最大 2 倍まで詰められ、両下界を達成する。最頻色を選べばよい。

袋の初期要素数 $N$、色数 $D$ として時間 $O(N\log D)$、追加空間 $O(D)$。 対数の引数は計算量表記では最低 2 とする。
