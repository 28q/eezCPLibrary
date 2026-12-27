---
title: 余分な購入を許して各必要個数以上を入手する最安価格表を作る
documentation_of: ../../daily/algorithm/AtLeastPackagePriceTable.hpp
---

各パックの個数と価格があり、どれも無制限に買える。購入量が需要を超えてもよく、余った品は捨てられる。 0から指定最大需要までの各最小費用を返す。パックがない場合の正需要は解なし。

## API

`at_least_package_price_table(offers,limit)`。パック個数は正32ビット、価格は非負32ビット、limitは100万以下。一品売りも一個のパックに含める。

~~~cpp
#include "daily/algorithm/AtLeastPackagePriceTable.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::uint32_t,std::uint32_t>>a{ {1,22},{2,22},{4,40} };auto z=at_least_package_price_table(a,3);assert(z[3]==40);
}
~~~

## 正当性と計算量

残り需要 $r$ で一パック $a$ を選ぶと残りは $\max(0,r-a)$。全てのパックが正個数なので正需要から必ず小さな状態に移り、需要昇順の最小費用DPが全ての購入列を含む。厳密な個数制約の支払いとは異なる。

需要上限 $Q$、パック数 $N$ に対し時間 $O(Q(N+1))$、空間 $O(Q)$。
