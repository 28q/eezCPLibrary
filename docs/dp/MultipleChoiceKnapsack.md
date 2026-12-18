---
title: 各グループからちょうど1個選ぶナップサック
documentation_of: ../../daily/dp/MultipleChoiceKnapsack.hpp
---

品物のグループ列と容量に対して、各グループからちょうど1個選び、容量条件を満たす最大価値と選んだ品物を求める。

## API

- `eez::daily::multiple_choice_knapsack(groups,capacity,exact=false)`：品物は `GroupedKnapsackItem{weight,value}`。
- `value` が最大価値、`weight` が選んだ総重量、`item[i]` がグループ $i$ 内の0始まりの選択番号。容量以下のモードでは、同価値なら総重量が最小の選び方を返す。
- 通常は容量以下、`exact=true` で総重量を容量と一致させる。選べない場合は `nullopt`。空グループを含む入力は選べない。グループが0個なら空の選び方のみを候補とする。

## 制約（適用条件）

- 重さは非負、価値は負も可。DP で評価する途中の価値の和が `int64_t` を超えれば `overflow_error`。最大の `size_t` を容量に渡すと `length_error`。

## 計算量

グループ数 $G$、全候補数 $N$、容量 $W$ とする。$G>0$ なら時間 $O((N+G)(W+1))$、空間 $O(G(W+1))$。$G=0$ では容量表の確保と初期化に時間・空間 $O(W+1)$。

検索例：カテゴリごとに一つ選ぶ予算配分、ちょうど1品のグループDP、multiple choice knapsack exact capacity.

## 使用例

~~~cpp
#include "daily/dp/MultipleChoiceKnapsack.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const std::vector<std::vector<GroupedKnapsackItem>> groups{
        { {0, -1}, {2, 3}}, { {1, 4}}
    };
    const auto small = multiple_choice_knapsack(groups, 2);
    assert(small && small->value == 3 && small->weight == 1 && small->item[0] == 0);
    assert(!multiple_choice_knapsack(groups, 2, true));
}
~~~
