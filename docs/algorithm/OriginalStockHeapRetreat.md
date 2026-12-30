---
title: 各 i の初期量3を i−1 に1、i−2 に2移す操作による最小値最大化
documentation_of: ../../daily/algorithm/OriginalStockHeapRetreat.hpp
---

非負整数列の位置 i の初期量のうち3を消費し、位置 i−1 に1、i−2 に2を加える。各点の初期量の使用上限を守り、最終列の最小値を最大化する。 最大下限と各山の三個組送出数。

## API

`eez::daily::original_stock_heap_retreat(p)`

右から後で受け取った石は再送不可。空列・負の入力は std::nullopt。左から順に出力回数を実行すればよい。

**計算量：** 最大山サイズ $V$ として $O(N\log(V+2))$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/OriginalStockHeapRetreat.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{0,0,9};
    auto a=original_stock_heap_retreat(p);
    assert(a && a->floor==2 && a->sends[2]==2);
}
~~~

## 成立する理由

目標下限 h を固定し、右から判定する。位置 i の右側は確定し、以後その値は左から回復できない。元の石の三個組と h を維持できる余りの小さい方まで送り切れば左側の供給は最大になり、可能性を失わない。この単調判定を二分探索する。
