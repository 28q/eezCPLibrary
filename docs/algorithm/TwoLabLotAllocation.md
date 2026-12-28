---
title: ロット別の非線形検査料の下で二つの検査所の正確な処理個数を満たす
documentation_of: ../../daily/algorithm/TwoLabLotAllocation.hpp
---

各現場の検体を二つの検査所に振り分ける。各現場・各検査所では、検体個数ごとの合計検査料が表で与えられる。 第一検査所へちょうど指定個数を送り残りを第二へ送る最小費用と、現場別の個数を返す。

## API

`two_lab_lot_allocation(lots,first_quota)`。各lotは第一・第二料金表で、同じ長さの添字0からロット個数まで（0個料金も表どおり）。総検体数3000以下、現場数1000以下。

~~~cpp
#include "daily/algorithm/TwoLabLotAllocation.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<LaboratoryLot>a{ { {0,5,6},{0,8,9} },{ {0,2},{0,3} } };auto z=two_lab_lot_allocation(a,2);assert(z->price==9);
}
~~~

## 正当性と計算量

これまで第一へ送った個数が同じ配分からは同じ残りメニューを使える。現場の全分け方を試す個数DPを行い、最安の分岐を保存して現場別内訳を逆算する。

総検体数 $T$、現場数 $N$、第一定員 $Q$ として時間 $O((T+N)(Q+1))$、証人を含む空間 $O(N(Q+1))$。
