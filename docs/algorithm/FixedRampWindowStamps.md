---
title: 固定幅の区間に 1,2,…,K を足す
documentation_of: ../../daily/algorithm/FixedRampWindowStamps.hpp
---

長さ K の窓に左から 1,2,…,K を足し、各位置を指定値に一致させるか、指定値以上にする。 最小回数と開始位置ごとの使用回数。

## API

`eez::daily::fixed_ramp_window_stamps(p,q,k,goal)`

既定 goal=RampGoal::exact。at_least は超過を許す。正の K が N を越えると使用できる窓はない。非正の幅・長さ違い・不能は `std::nullopt`。 N が INT_MAX を超えると `std::length_error`。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/FixedRampWindowStamps.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p(4), q{1,3,3,2};
    auto a=fixed_ramp_window_stamps(p,q,2);
    assert(a && a->moves==3);
}
~~~

## 成立する理由

一致版は左から走査すると、現在位置の不足はこの位置を始点とする窓でしか補えず、使用数が一意に決まる。以上版は右から見て、位置 $i$ を補う窓を可能な限り左から開始させる。この移動は未処理の全位置で寄与を減らさず、処理済みの右側は貪欲法が既に保証済み。必要数を切り上げて使い、窓の本数と傾きから次の寄与を更新する。
