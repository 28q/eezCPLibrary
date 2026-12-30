---
title: 奇数回は +1・偶数回は +2 の一点加算による等値化の最小回数
documentation_of: ../../daily/algorithm/AlternatingWaterEqualization.hpp
---

奇数日は選んだ一項を一、偶数日は二だけ増やせる。どの日も休んでよい。全ての高さを同じにする最少の日数を求める。

## API

`eez::daily::alternating_water_equalization(a)`

最少日数と達成可能な目標高さ。空入力は (0,0)。 高さは任意の int。最初の日を奇数日とする。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N+\log S)$ 時間、$O(1)$ 空間。$S$ は必要増分総和（零の場合は定数回の比較）。

## 使用例

~~~cpp
#include "daily/algorithm/AlternatingWaterEqualization.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=alternating_water_equalization({1,2,1}); assert(p.days==3);
}
~~~

## 成立する理由

目標が最大値より二以上高い計画は、各点から二回分の一増加または一回の二増加を外せば二低い目標に使える。二つの目標について必須の奇数日と二増加の組数を数え、余分な二増加を一増加二日へ置き換えて期間の可否を判定する。

**関連問題：** [CF1661C](https://codeforces.com/contest/1661/problem/C)
