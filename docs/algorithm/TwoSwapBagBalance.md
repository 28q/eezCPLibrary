---
title: 二袋間を高々二回交換して、袋ごとの総和の差を最小化する
documentation_of: ../../daily/algorithm/TwoSwapBagBalance.hpp
---

整数を持つ二袋があり、一手で両方から一個ずつ選び交換できる。各袋の個数を変えず、交換は高々二回とする。 最小の絶対総和差と、それを実現する交換元の添字対を返す。

## API

`two_swap_bag_balance(a,b)`。各袋2000要素以下の符号付き32ビット整数。0始まりの添字、空袋も可。

~~~cpp
#include "daily/algorithm/TwoSwapBagBalance.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::int32_t>a{5,4,3,2,1},b{1,1,1,1}; assert(two_swap_bag_balance(a,b).gap==1);
}
~~~

## 正当性と計算量

最終的に所属袋が変わる元要素は各袋で同じ数で、高々二個。重複添字の交換は同じ所属を持つ0回か1回に置換できる。一方の二個和を整列し、もう一方の二個和から理想の差に最も近い左右の候補を試す。

二袋の大きさ $N,M$ として時間 $O(NM+(N^2+M^2)\log(M+2))$、空間 $O(M^2)$。
