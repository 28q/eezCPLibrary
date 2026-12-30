---
title: 各組サイズ 2 以下の分割で組和と平均の絶対差総和を最小化
documentation_of: ../../daily/algorithm/BalancedTwoSlotChambers.hpp
---

質量のある品を、各室に高々二品ずつ全て割り当てる。室内の総質量と全室平均との絶対差を各室で取る。 絶対差の総和を最小にする部屋割りと、最小値の厳密な分子を返す。

## API

`balanced_two_slot_chambers(mass,c)`。1..100万室、非負32ビット質量、品数は $2C$ 以下。結果の `rooms` は元添字、`numerator/C` が偏差総和。分子が64ビットを超すと `overflow_error`。

~~~cpp
#include "daily/algorithm/BalancedTwoSlotChambers.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> m{8,7,5}; auto r=balanced_two_slot_chambers(m,2); assert(r.numerator==8 && r.rooms.size()==2);
}
~~~

## 正当性と計算量

空き枠を質量0の仮想品として補う。最軽と最重を組ませると、別々の相手と組む場合に比べ二つの組の重さが同じ総量のまま近づく。平均からの絶対差は凸なので両組の偏差和は増えない。繰り返して軽い側と重い側から一個ずつ取る組が最適となる。

時間 $O(C\log C)$、空間 $O(C)$。
