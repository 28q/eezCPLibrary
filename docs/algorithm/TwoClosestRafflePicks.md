---
title: 整数くじの番号を二つ選び、既販番号に厳密距離で勝つ抽選結果を最大化する
documentation_of: ../../daily/algorithm/TwoClosestRafflePicks.hpp
---

区間 $[1,K]$ の既販番号が与えられる。番号を二つ追加し、抽選値と追加番号の最小距離が既販番号との最小距離より小さいと当選する。同じ番号も選べる。 当選する抽選値の最大個数と、それを実現する二番号を返す。

## API

`two_closest_raffle_picks(k,sold)`。$1\le K\le 10^9$。既販が空なら全結果に勝つ。同点は勝ちに数えない。

~~~cpp
#include "daily/algorithm/TwoClosestRafflePicks.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto z=two_closest_raffle_picks(10,{1,10}); assert(z.covered==8 && z.first==2 && z.second==9);
}
~~~

## 正当性と計算量

既販間の空白長を $g$ とする。一番号だけなら隣の既販番号の直近に置いて $\lceil g/2\rceil$ 個を覆え、二番号なら両端に置き全 $g$ 個を覆える。外端の空白は一番号で全体を覆える。二つの異なる空白の一番号利得上位2件と、一つの空白に二番号を置く利得を比較する。

既販数 $N$ に対し時間 $O(N\log N)$、空間 $O(N)$。
