---
title: 一定額を超すと還元される店で満足度を最大にする
documentation_of: ../../daily/algorithm/TriggeredRebateShopping.hpp
---

各品を高々一度買う。値札総計がしきい値を厳密に超えたときだけ一定額の還元を受け、それ以外は値札通り支払う。 精算後の負担が予算以下になる購入の最大満足度と、その値札総計を求める。

## API

`triggered_rebate_shopping(items,budget,threshold,rebate,cap_limit=2000000)`。各品は（価格,満足度）で非負32ビット。還元で支払が負になるときの実支払は0。満足度同点なら安い値札総計を選ぶ。値札総計DPの上限超過は `length_error`。

~~~cpp
#include "daily/algorithm/TriggeredRebateShopping.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::uint32_t,std::uint32_t>> p{ {1900,8},{150,7} }; auto r=triggered_rebate_shopping(p,1900,2000,200); assert(r.value==15 && r.listed==2050);
}
~~~

## 正当性と計算量

還元の有無を決めるには値札総計が厳密に必要。予算と還元額の和を超す総計は採用不能。それ以下の各総計について単回選択DPを作り、最後に精算後の支払額を判定する。未到達を0点の到達状態と区別し、途中で予算を超えていても消さない。

到達しうる総計上限 $C=\min(\sum p_i,B+R)$ として時間 $O(N(C+1))$、空間 $O(C+1)$。
