---
title: 円周を一周未満進んで所定の剰余になる終点を始点別に数える
documentation_of: ../../daily/algorithm/CircularResidueDestinations.hpp
---

円周順の各辺の整数重みと法 $M$ が与えられる。各始点から向きを変えずに別の頂点へ進み、和が指定剰余になる終点数を求める。

## API

`eez::daily::circular_residue_destinations(legs,mod,residue=0)`

出力 [s] は始点 s の件数。空移動および一周ちょうどの移動は数えない。 法は正、辺・指定剰余は負でもよい。$N\le\lfloor\mathrm{INT\_MAX}/4\rfloor$。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/CircularResidueDestinations.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert((circular_residue_destinations({1,2,3},3)==std::vector<int>{1,0,1}));
}
~~~

## 成立する理由

二周分の接頭和を法で正規化する。始点 s の候補終点は次の N−1 個で、接頭剰余が始点の剰余と目標の和ならよい。始点を進めてこの固定長窓の頻度を更新する。

**関連問題：** [ABC367D](https://atcoder.jp/contests/abc367/tasks/abc367_d)
