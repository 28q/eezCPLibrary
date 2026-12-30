---
title: 頂点での残量増加・有料辺移動による右下単調路の最少手数
documentation_of: ../../daily/algorithm/MonotoneWageJourney.hpp
---

各マスの日給、右・下の辺ごとの通行料が与えられる。所持金0から、その場で1日働くか通行料を払って1日で次のマスに進む。左上から右下に達する最少日数を求める。

## API

`monotone_wage_journey(wage, right, down)`。日給は正、通行料は非負。right は H×(W−1)、down は (H−1)×W。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/MonotoneWageJourney.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(monotone_wage_journey({{3,1,1}},{{2,5}},{})==5);
}
~~~
{% endraw %}

## 正当性

固定経路で追加の労働が必要なとき、それまでの最高日給の地点で必要分だけ働けばよい。残金は最高日給未満。地点と最高日給が同じなら、日数が少ない状態は必要なら過去の最高日給で1日多く働いて他方の残金を追い越せる。日数が同じ場合だけ残金が多い状態を採用する。

## 計算量・制約

異なる日給の個数を $R$ として時間 $O(HW(R+\log(HW)))$、空間 $O(HW+WR)$。
