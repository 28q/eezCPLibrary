---
title: 各要素を一様に選んで正なら 1 減らす全零化の期待回数
documentation_of: ../../daily/algorithm/UniformPlateDepletion.hpp
---

各値は 0〜3 の整数である。毎回、全位置から一様に一位置を選び、正なら 1 減らす。 全要素が 0 になるまでの期待操作回数を求める。

## API

`expected_plate_draws(plates,max_nonempty=350)` は `long double` の近似値。全皿が空のとき 0。初期非空数の上限超過は `length_error`、4 個以上は不正。

~~~cpp
#include "daily/algorithm/UniformPlateDepletion.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint8_t> a{1,1,1}; auto e=expected_plate_draws(a); assert(e>5.499999L && e<5.500001L);
}
~~~

## 正当性と計算量

1～3 個載った皿の枚数を $(a,b,c)$ とすれば、その中のどの皿も交換可能。空皿を選ぶ自己ループの項を左辺に移すと $(a+b+c)E=N+aE(a-1,b,c)+bE(a+1,b-1,c)+cE(a,b+1,c-1)$。$c,b,a$ の順に昇順で埋められ、$c$ の層は二枚で足りる。

全皿数 $N$・初期非空数 $M$ に対し時間 $O(N+M^3)$、空間 $O(M^2)$。
