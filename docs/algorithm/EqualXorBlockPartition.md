---
title: 全ブロックのXORが等しい連続分割を構成する
documentation_of: ../../daily/algorithm/EqualXorBlockPartition.hpp
---

符号なし32ビットの列を2個以上の非空連続区間に切り、区間ごとのXORがすべて同じになる分割を求める。

## API

`eez::daily::equal_xor_block_partition(a)`

各区間の排他的な右端。不能なら `nullopt`。 返す分割は存在証明用であり、最多ブロック数ではない。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間・$O(1)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/EqualXorBlockPartition.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto x=equal_xor_block_partition({5,5,5});
    assert(x && x->size()==3 && !equal_xor_block_partition({1,2}));
}
~~~

## 成立する理由

総XORが0かつ長さが2以上ならどの2分割でも両側が等しい。総XORが非零のとき、解の区間数は奇数で、各区間のXORは総XORに等しい。初めの2区間を残して以後を束ねれば3分割になるので、累積XORが総値、次に0となる内部境界を順に探せばよい。

**関連問題：** [CF1516B](https://codeforces.com/problemset/problem/1516/B)
