---
title: 材料ベクトルの定量消費と追加購入による最大操作回数
documentation_of: ../../daily/algorithm/SingleRecipeProduction.hpp
---

材料別の 1 回分の必要量・初期在庫・購入単価と総予算がある。同じレシピを繰り返す。 作成可能な最大回数を求める。

## API

名前空間は `eez::daily`。`maximum_affordable_recipe_copies(recipe,stock,price,budget)`。必要な材料がすべて無料の場合は無限を表す `nullopt`。長さ不一致は `invalid_argument`。予算は 32 bit。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/SingleRecipeProduction.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(maximum_affordable_recipe_copies(A{2,1},A{3,1},A{4,2},10)==2);
}
~~~

## 正当性と計算量

候補 $t$ 回に足りない分だけ買うのが最安。必要な有料材料を 1 種選べば、その在庫と予算で買える分から有限の上限が得られる。各材料について予算残額から買える量を先に割り算で調べ、64 bit を超える積を作らずに可否判定して二分探索する。

材料数 $D$、有限の探索上限 $U$ として時間 $O(D\log U)$、追加空間 $O(1)$。 対数の引数は計算量表記では最低 2 とする。
