---
title: 時刻ごとの増加量を有料で変更して目標値に到達する最小回数
documentation_of: ../../daily/algorithm/LinearPromotionSavings.hpp
---

初期資金零から各日、現在の等級の賃金を得るか、費用を払って次の等級へ昇る。賃金が非減少の列で、目標額を貯める最少日数を求める。

## API

`eez::daily::linear_promotion_savings(wages,fees,target)`

最小日数、最終等級、各等級で働く日数。昇格そのものに各一日かかる。 賃金は正の非減少列、費用と目標額は非負の int。最終等級は0始まり。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/LinearPromotionSavings.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=linear_promotion_savings({1,3,10,11},{1,2,7},15); assert(p.days==6);
}
~~~

## 成立する理由

先の等級ほど同じ一日の収入が下がらない。ある等級を通過するなら、研修費の不足分だけをその場で稼ぎ、余分な労働は次へ送って損がない。等級ごとにここを最終地点とした必要日数を比較する。

**関連問題：** [CF1512F](https://codeforces.com/contest/1512/problem/F)
