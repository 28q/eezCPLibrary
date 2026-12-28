---
title: 短い二本の長さ差の二乗を費用とし、予備を含む三本組の総費用を最小化する
documentation_of: ../../daily/algorithm/SpareChopstickTripleCost.hpp
---

棒の長さが与えられる。異なる三本 $a\le b\le c$ を一組にし、費用を $(a-b)^2$ とする。棒を重複させず指定組数を作る。 余る棒は自由として、合計費用の最小値を返す。三本組が不足する場合は解なし。

## API

`spare_chopstick_triple_cost(lengths,sets)`。長さは非負100万以下、本数5000以下。

~~~cpp
#include "daily/algorithm/SpareChopstickTripleCost.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>a{1,3,6,8};assert(spare_chopstick_triple_cost(a,1)==4);
}
~~~

## 正当性と計算量

最短の使用棒はすぐ隣の長さと組にできる。隣が未使用なら交換し、別の短い対に属するなら二対の四本を短い順の隣接二対とする方が二乗差の和が増えない。予備棒は長い順に対応し直せる。長い順の接頭辞で対数をDPし、直前の二本で新しい対を閉じる際に先行する予備を一つ確保できる条件が処理本数 $i\ge3j$。

本数 $N$、必要組数 $K$ に対し時間 $O(N\log N+NK)$、空間 $O(N+K)$。
