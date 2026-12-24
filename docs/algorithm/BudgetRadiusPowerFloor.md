---
title: 容量付きの発電所増設で列の最小強度を最大化する
documentation_of: ../../daily/algorithm/BudgetRadiusPowerFloor.hpp
---

初期強度 P と場所別の増設上限が与えられる。増設一回で半径 R の全地点を 1 強め、予算内で最小強度を最大にする。 達成できる最大の下限と場所別増設数。

## API

`eez::daily::budget_radius_power_floor(p,radius,cap,budget)`

P はすでに各地点に届いている強度。既存発電所の数そのものではない。空列、長さ不一致、負の予算・容量・半径は std::nullopt。N≤INT_MAX。

**計算量：** 予算 $B$ として $O(N\log(N+2)\log(B+2))$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/BudgetRadiusPowerFloor.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{0,0,0},cap{0,2,0};
    auto a=budget_radius_power_floor(p,1,cap,2);
    assert(a && a->floor==2 && a->additions[1]==2);
}
~~~

## 成立する理由

下限候補を固定し、左から不足分を補う。いま必要な増設を現在地に届く中で最も右の空き地点へ寄せても、すでに確保した左側の強度は損なわず、今後の右側には少なくとも同じだけ届く。容量が尽きた地点を除き、効力の失効は差分カウンタで管理する。この判定で下限を二分探索する。
