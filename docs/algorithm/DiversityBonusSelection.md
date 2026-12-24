---
title: K 個の価値と種類数の二乗ボーナスを最大化する
documentation_of: ../../daily/algorithm/DiversityBonusSelection.hpp
---

ラベルと価値を持つ品からちょうど $K$ 個を選ぶ。価値和に、選んだラベル種類数の二乗を加える。 最大得点を求める。

## API

名前空間は `eez::daily`。`maximum_diversity_square_score(labels,values,k)`。個数不一致は `invalid_argument`、$K>N$ は `nullopt`、最適値の 64 bit 超過は `overflow_error`。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/DiversityBonusSelection.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(maximum_diversity_square_score(A{1,1,2},A{5,4,3},2)==12);
}
~~~

## 正当性と計算量

まず価値だけで上位 $K$ 品を取る。これ以上の種類数を達成するには、既存の重複品を新しい種類の品に入れ替える。既存各色の最高価値を残し、余る重複を安い順、未選択種類の最高価値を高い順に交換する。追加種類数を固定した最良の価値和がこれで得られる。初期より種類の少ない解はボーナス・価値和の両方で初期解に勝てない。

品数 $N$ として時間 $O(N\log N)$、追加空間 $O(N)$。
