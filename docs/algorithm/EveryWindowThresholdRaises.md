---
title: 全ての長さ W の窓にしきい値以上の要素を作る
documentation_of: ../../daily/algorithm/EveryWindowThresholdRaises.hpp
---

整数列の点に 1 ずつ加え、長さ W の各区間がしきい値 T 以上の要素を少なくとも一つ含むようにする。 最小単位手数と T まで持ち上げる添字。

## API

`eez::daily::every_window_threshold_raises(p,w,threshold)`

W>長さなら条件は空で 0 手。W=0 は std::nullopt。変更不要な点は raised に含まない。N≤INT_MAX。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/EveryWindowThresholdRaises.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{0,0,0,0};
    auto a=every_window_threshold_raises(p,3,5);
    assert(a && a->units==5 && a->raised.size()==1);
}
~~~

## 成立する理由

条件を満たす選択点を並べ、列外の仮想点 −1,N を加えると隣の差が全て W 以下であることと同値。点 i を次に選ぶ費用は $\max(0,T-P_i)$ で、遷移元は直前 W 個の点。スライド最小値の単調デックで最安値と前駆を得る。
