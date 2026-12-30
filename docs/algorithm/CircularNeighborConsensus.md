---
title: 円環上の左右隣接値の同時コピーによる等値化の最小回数（値別）
documentation_of: ../../daily/algorithm/CircularNeighborConsensus.hpp
---

整数の円環が与えられる。各操作で全点が同時に自分または左右隣の直前の値を選ぶ。各出現値について円環全体をその値にする最小操作回数を求める。

## API

`eez::daily::circular_neighbor_consensus(a)`

値の昇順で (value, rounds) を返す。 未出現の値にすることはできない。空列では空の結果。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/CircularNeighborConsensus.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto t=circular_neighbor_consensus({1,2,2,1,2}); assert(t.size()==2 && t[0].value==1 && t[0].rounds==1);
}
~~~

## 成立する理由

最初に目標値を持つ各点から、目標値を保ちつつ左右に毎回一歩ずつ広げる。連続する初期点の円周上の距離が $g$ なら、その間の最遠点まで $\lfloor g/2\rfloor$ ラウンドが必要かつ十分。

**関連問題：** [LC2808](https://leetcode.com/problems/minimum-seconds-to-equalize-a-circular-array/)
