---
title: 各期に倍増する在庫で指定消費を満たせるかを判定する
documentation_of: ../../daily/algorithm/DoublingDemandInventory.hpp
---

各期のはじめに在庫が2倍になり、次に指定数を消費する。非負の消費列と初期量、正の法を与える。 不足した最初の期を返す。最後まで足りれば、巨大な在庫を多倍長整数に展開せず指定法での残数を返す。

## API

<code>doubling_demand_inventory(use,initial,mod)</code>。需要と初期在庫は64ビット符号なし、法は正の32ビット。成功時は <code>first_shortage</code> が nullopt。

~~~cpp
#include "daily/algorithm/DoublingDemandInventory.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint64_t> u{0,3,3};auto r=doubling_demand_inventory(u,1,7);assert(r.first_shortage==2);
}
~~~

## 正当性と計算量

全期間最大需要を $H$ とする。在庫が $H$ 以上なら次期の消費後も $H$ 以上なので不足判定用には $H$ に切り詰められる。倍増判定は半分との比較で行い、剰余は別に更新する。

時間 $O(N)$、補助空間 $O(1)$。
