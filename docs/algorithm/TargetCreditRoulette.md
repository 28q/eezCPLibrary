---
title: 複数の一様分布から選択する閾値到達の最小期待費用
documentation_of: ../../daily/algorithm/TargetCreditRoulette.hpp
---

各くじには正の購入費と等確率の非負整数の出目列がある。各回、過去の得点を見て購入するくじを選べる。 目標以上を得る最小期待費用と残り点数別の購入先を求める。

## API

`target_credit_roulette(wheels,target)` は残り点数 $0$ から $T$ までの期待値と最適な添字を返す。正目が一つもなく正目標なら `nullopt`。残り0の添字は未設定。期待値は long double の近似。

~~~cpp
#include "daily/algorithm/TargetCreditRoulette.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<TargetCreditWheel> w{ {2,{0,2}},{3,{1}} }; auto p=target_credit_roulette(w,2); assert(p && p->cost[2]==4 && p->wheel[2]==0);
}
~~~

## 正当性と計算量

残り $r$ で外れなら状態は同じ。出目数 $p$、外れ数 $z$、費用 $c$ のくじを、正目が出るまで同じ状態で反復する費用は $(pc+\sum_{g>0}E(\max(0,r-g)))/(p-z)$。この値の最小を選ぶ方策がベルマン式を満たす。正目で残量が厳密に減るので小さい順に確定できる。

全出目数 $S$ として時間 $O(TS+S)$、空間 $O(T)$（入力を除く）。
