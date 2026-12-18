---
title: Markov 連鎖の到達確率と条件付き到達時間
documentation_of: ../../daily/math/AbsorbingMarkovChain.hpp
---

## 問題

重み付き遷移と停止状態の集合が与えられる。各状態から停止集合へ到達する確率と、到達する条件での平均ステップ数を求める。

## API

`absorbing_markov_chain(edges,targets[,pivot_tolerance])`

同じ状態からの非負重みを正規化して遷移確率とする。停止状態からの遷移は使わない。停止状態での時間は 0。
`probability` は到達確率、`almost_sure` は確率 1 で止まるかの構造的判定。到達不能なら `conditional_steps` は `nullopt`。
条件付き平均時間は成功した経路だけの平均。到達確率が 1 のときに通常の平均到達時間と一致する。
\(A\) は停止集合へ到達可能な非停止状態の数。確率と時間は `long double` の近似で、極端なスケールや悪条件では例外になる。

## 計算量

時間 \(O(N+E+A^3)\)、領域 \(O(N+E+A^2)\)。

## 使用例

~~~cpp
#include "daily/math/AbsorbingMarkovChain.hpp"
#include <cassert>
#include <vector>
int main() {
    const std::vector<std::vector<eez::daily::MarkovTransition>> edges{ { {1,1},{2,1} },{},{} };
    const std::vector<std::size_t> stop{1};
    const auto h=eez::daily::absorbing_markov_chain(edges,stop);
    assert(h[0].probability==0.5L && !h[0].almost_sure && h[0].conditional_steps==1);
}
~~~
