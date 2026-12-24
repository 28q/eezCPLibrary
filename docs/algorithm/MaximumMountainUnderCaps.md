---
title: 単位減算で山型に直す総手数を最小化する
documentation_of: ../../daily/algorithm/MaximumMountainUnderCaps.hpp
---

整数列の一要素を 1 減らす操作で、非減少の後に非増加となる列を作る。 最小減少量、山頂、完成列。

## API

`eez::daily::maximum_mountain_under_caps(p)`

同じ高さの連続、負値、端が山頂の場合を含む。空列の peak=0 は番兵。N≤INT_MAX。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/MaximumMountainUnderCaps.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{5,3,4,1,1};
    auto a=maximum_mountain_under_caps(p);
    assert(a.decreases==1 && a.result[2]==3);
}
~~~

## 成立する理由

山頂を決めると、左右へ順に、前地点と元高さの小さい方まで下げた形が各点で最も高い。左側総和は山頂で終わる全区間の最小値の和、右側も同様。直前のより低い高さを単調スタックで探して、全山頂の左右総和を償却定数で計算する。
