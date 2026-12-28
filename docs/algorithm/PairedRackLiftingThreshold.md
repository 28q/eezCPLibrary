---
title: 同重量を同じ棚の隣同士にするため、持ち上げる最大重量を最小化する
documentation_of: ../../daily/algorithm/PairedRackLiftingThreshold.hpp
---

各重量の物が二個ずつ複数の棚にある。棚での前後順を保つ横移動は無料、持ち上げた物は任意の棚・位置へ移せる。 全ての同重量ペアを隣接させる最小の持ち上げ上限を返す。

## API

`paired_rack_lifting_threshold(racks)`。各重量は正で総数が二個ちょうど。

~~~cpp
#include "daily/algorithm/PairedRackLiftingThreshold.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::vector<std::uint32_t>>r{ {2,1,2},{1} };assert(paired_rack_lifting_threshold(r)==1);
}
~~~

## 正当性と計算量

軽い物を全て除くと、重い物の棚と相対順は不変。その列が全て隣接同重ペアなら軽い物は各棚末尾へペアで置ける。持ち上げ可能重量について単調なので二分探索する。

品総数 $N$、棚数 $R$、最大重量 $V$ に対して時間 $O(N\log(N+2)+(N+R)\log(V+2))$、空間 $O(N)$。
