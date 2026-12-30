---
title: 総和上限付きの最少グループ分割（Bin Packing）
documentation_of: ../../daily/algorithm/UnorderedCapacityBins.hpp
---

分割不能な品物を容量 $C$ の袋に詰める。袋の個数以外の制約はない。 すべて入れるのに必要な最少の非空袋数を求める。

## API

名前空間は `eez::daily`。`minimum_capacity_bin_count(weights,capacity)`。$N\le22$（超過は `length_error`）。単品で容量超なら `nullopt`。重量 0 の品だけの非空入力も 1 袋。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/UnorderedCapacityBins.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(minimum_capacity_bin_count(A{2,2,2,2,2,2},6)==2);
}
~~~

## 正当性と計算量

任意の詰め方は、袋ごとに並べた品物の追加順として表せる。使用済み集合に対して (既に開いた袋数, 最後の袋の使用量) の辞書順最小を持てば、どの次の品の追加でも劣らない。空きがあれば最後に入れ、無ければ新袋に入れる。2 個限定のボート用貪欲とは異なり袋内個数を制限しない。

品数 $N$ として時間 $O(N2^N)$、追加空間 $O(2^N)$。
