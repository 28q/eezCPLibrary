---
title: Markov 連鎖の到達確率と条件付き到達時間
documentation_of: ../../daily/math/AbsorbingMarkovChain.hpp
---

## 問題

重み付き遷移と停止状態の集合が与えられる。各状態から停止集合へ到達する確率と、到達する条件での平均ステップ数を求める。

## API

`absorbing_markov_chain(edges,targets[,pivot_tolerance])`

同じ状態からの非負重みを正規化して遷移確率とする。停止状態からの遷移は使わないが、辺の入力検査はそこからの遷移にも行う。停止状態での到達確率は1、時間は0。
停止状態でなく、正の出辺がなければ停止集合に到達しない行き止まりとなる。ゼロ重みの辺は到達可能性に影響しない。
`probability` は到達確率、`almost_sure` は確率 1 で止まるかの構造的判定。到達不能なら `probability=0`、`almost_sure=false`、`conditional_steps=nullopt`。
`almost_sure` は正の重みの辺の構造から判定する。丸めで `probability` が1になっても `almost_sure` が偽の場合がある。
条件付き平均時間は成功した経路だけの平均。到達確率が 1 のときに通常の平均到達時間と一致する。
$$A$$ は停止集合へ到達可能な非停止状態の数。確率と時間は `long double` の近似で、極端なスケールでは `std::overflow_error`、ピボットや結果の信頼性検査に失敗すると `std::domain_error` になり得る。

## 計算量

状態数 $N$、辺数 $E$、重複を含む停止状態リスト長 $L$ で、時間 $O(N+E+L+A^3)$、追加領域 $O(N+E+A^2)$。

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
