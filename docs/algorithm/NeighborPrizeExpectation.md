---
title: 輪上の独立な整数抽選で、隣のどちらかに指定倍数が出る辺数の期待値を求める
documentation_of: ../../daily/algorithm/NeighborPrizeExpectation.hpp
---

各参加者が、自分の正整数閉区間から独立かつ一様に値を一つ選ぶ。円順に並ぶ各隣接辺に対し、端点の少なくとも一方が $K$ の倍数なら1点。 全辺の合計点の期待値を返す。二人なら円周の二辺を別に数える。

## API

`neighbor_prize_expectation(intervals,k)`。任意の正の $k$、正32ビット端点。原題は素数で、少なくとも片方が倍数という条件と積が倍数という条件が同値。

~~~cpp
#include "daily/algorithm/NeighborPrizeExpectation.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::uint32_t,std::uint32_t>>a{ {1,2},{1,2} }; assert(neighbor_prize_expectation(a,2)==1.5L);
}
~~~

## 正当性と計算量

各人の倍数当選確率は区間の倍数個数をその長さで割った値。異なる二人の辺は独立抽選なので、双方外れの確率を1から引く。辺同士の独立性は不要で、線形性により各辺の期待値を足せる。一人の自己辺だけは同一試行なので別扱いする。

時間 $O(N)$、空間 $O(1)$。
