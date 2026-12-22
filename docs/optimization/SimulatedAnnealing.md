---
title: 反復予算と再始動を指定する焼きなまし
documentation_of: ../../daily/optimization/SimulatedAnnealing.hpp
---

## 問題

初期状態、評価、候補生成と適用方法が与えられる。固定の反復予算で探索し、訪れた中で最良の状態を返す。

## API

`simulated_annealing(make,score,propose,candidate_score,apply[,options])`

`make(restart,rng)` は初期状態、`score(state)` は初期評価、`propose(state,rng)` は `optional<Move>` を返す。
`candidate_score(state,move,current)` は差分ではなく候補の絶対評価。`apply(state,move)` は受理されたときだけ呼ぶ。実装は適用後の評価を取り直さないため、`candidate_score` は適用後の状態と一致させる。
最大化が既定。温度を両方 0 にすると、改悪を受理しない。同点の候補は受理するが、既にある最良解は置き換えない。温度は $0<\texttt{cold}\le\texttt{hot}$ か、両方 $0$。正の温度では対数温度を線形補間する。
$$R$$ は再始動回数、$$I$$ は各反復数。再始動数は1以上。反復数0なら初期状態同士だけを比べる。戻り値は `best,score,attempted,accepted`。
`attempted` は候補なしの反復も数える。初期評価が非有限なら `std::invalid_argument`、候補評価が非有限なら `std::domain_error`。
同じ環境・決定的なコールバック・シードなら再現可能。大域最適性は保証しない。

## 計算量

候補試行 $$O(RI)$$ 回と、候補作成・評価・適用・状態コピーの時間。追加領域は定数個の状態。

## 使用例

~~~cpp
#include "daily/optimization/SimulatedAnnealing.hpp"
#include <cassert>
#include <cmath>
#include <vector>
int main() {
    eez::daily::SimulatedAnnealingOptions o;
    o.hot=o.cold=0; o.iterations=3;
    const auto r=eez::daily::simulated_annealing(
        [](auto,auto&){return 0;},[](int x){return x;},
        [](int,auto&){return std::optional<int>(1);},
        [](int x,int d,long double){return x+d;},
        [](int& x,int d){x+=d;},o);
    assert(r.best==3 && r.accepted==3);
}
~~~
