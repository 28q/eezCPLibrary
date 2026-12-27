---
title: 環状目盛の全ダイヤルを一つの目盛にそろえる最少ステップ数を求める
documentation_of: ../../daily/algorithm/CyclicDialConsensus.hpp
---

各ダイヤルは $0$ から $M-1$ の整数を円周順に並べている。一手で任意のダイヤル一個を左右いずれかに一目盛進める。 全ダイヤルをそろえる最少ステップ数と実現する目盛を返す。

## API

`cyclic_dial_consensus(modulus,positions)`。$1\le M\le 10^9$、個数100万以下。空入力では目盛0、費用0。

~~~cpp
#include "daily/algorithm/CyclicDialConsensus.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto z=cyclic_dial_consensus(10,{0,1,9}); assert(z.steps==2 && z.position==0);
}
~~~

## 正当性と計算量

目盛を連続な円周に拡張すると、各距離の傾きが増すのは入力位置、減るのはその対蹠点だけ。入力点間では距離和は凹で、端点の少なくとも一方が最小候補になる。円周の列を二周並べ、各入力位置から半周以内を順方向、残りを逆方向に取り、座標の累積和で合計する。

個数 $N$ に対し時間 $O(N\log N)$、空間 $O(N)$。
