---
title: 固定二分トーナメントにおける各要素の勝利数別到達確率
documentation_of: ../../daily/algorithm/FixedBracketRatingProbabilities.hpp
---

強さが整数レーティングの選手が、並び順を固定した二分トーナメントで争う。選手ごとに、各ラウンドを生き残る確率を求める。

## API

`eez::daily::fixed_bracket_rating_probabilities(rating)`

結果 [r][i] は選手 i が r 回勝つ確率。最終行は優勝確率。 人数は正の 2 冪。対戦勝率は $1/(1+10^{(R_j-R_i)/400})$。各対戦の結果は独立。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N^2)$ 時間、結果を含む空間 $O(N\log N)$。

## 使用例

~~~cpp
#include "daily/algorithm/FixedBracketRatingProbabilities.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=fixed_bracket_rating_probabilities({1200,1200,1200,1200}); assert(q.back()[0]==0.25L);
}
~~~

## 成立する理由

同一ラウンドで初めて同じ山に入る左右の選手対を各一回だけ計算する。左右がそれぞれ自分の山を勝ち上がる確率の積に直接対戦の勝率を掛け、勝者候補へ足す。

**関連問題：** [TDPC C](https://atcoder.jp/contests/tdpc/tasks/tdpc_tournament)
