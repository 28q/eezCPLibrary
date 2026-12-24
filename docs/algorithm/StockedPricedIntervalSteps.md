---
title: 在庫と価格のある区間 ±1 操作を購入する
documentation_of: ../../daily/algorithm/StockedPricedIntervalSteps.hpp
---

各道具の区間、固定方向、在庫、単価が与えられる。区間への単位加減算で指定列にする。 最小費用と道具別の使用回数。

## API

`eez::daily::stocked_priced_interval_steps(p,q,options)`

sign は +1 または −1。inventory と price は非負。道具は必ず区間全体に作用する。不正・在庫不足は `std::nullopt`。計算中の 64 ビット費用が表現できない場合は `std::overflow_error`。N≤INT_MAX−3。

**計算量：** 点数 $N$、道具数 $M$、増加路を送った回数 $A$ として $O((A+1)(N+M)\log(N+M+2))$ 時間、$O(N+M+A)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/StockedPricedIntervalSteps.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p(3),q{1,0,1};
    std::vector<StockedIntervalStep> g{ {0,3,1,1,2},{1,2,-1,1,1} };
    auto a=stocked_priced_interval_steps(p,q,g);
    assert(a && a->cost==3);
}
~~~

## 成立する理由

必要差分の境界変化を需給量とする。[l,r) の +1 は l の差分を増やし r を減らすので、l から r への流量 1 に対応する。−1 は逆向き。各辺容量を在庫、費用を単価として最小費用流を送れば、整数流量がそのまま道具の使用回数となる。符号が混ざっても最終差分が一致すればよく、中間値に制限はない。
