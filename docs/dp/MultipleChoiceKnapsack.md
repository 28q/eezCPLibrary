---
title: 各グループからちょうど1個選ぶナップサック
documentation_of: ../../daily/dp/MultipleChoiceKnapsack.hpp
---

グループに分かれた品物の重さと価値、容量が与えられる。各グループからちょうど1個を選んで価値の総和を最大にする。

## API

- `multiple_choice_knapsack(groups,capacity,exact=false)`：品物は `GroupedKnapsackItem{weight,value}`。
- `value` が最大価値、`weight` が選んだ総重量、`item[i]` がグループ $i$ 内の選択番号。
- 通常は容量以下、`exact=true` で総重量を容量と一致させる。選べない場合は `nullopt`。

## 制約（適用条件）

- 重さは非負、価値は負も可。DP 中に評価する価値の和は符号付き64ビットに収まること。
- グループ数 $G$、全候補数 $N$、容量 $W$ として、時間 $O((N+G)(W+1))$、空間 $O((G+1)(W+1))$。

検索例：カテゴリごとに一つ選ぶ予算配分、ちょうど1品のグループDP、multiple choice knapsack exact capacity.
