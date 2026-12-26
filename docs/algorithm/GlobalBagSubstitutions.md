---
title: 袋の同じ値を一括で置き換え総和を更新する
documentation_of: ../../daily/algorithm/GlobalBagSubstitutions.hpp
---

非負整数の袋に対し、値 $x$ の品を全て同時に $y$ に変える操作を繰り返す。 操作後の値の総和と、任意の指定値の個数を返す。

## API

`GlobalBagSubstitutions(a)`、`replace_all(x,y)` は更新後の総和、`count(x)`、`sum()`。全値と品数は非負32ビット。

~~~cpp
#include "daily/algorithm/GlobalBagSubstitutions.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>a{2,2,3}; GlobalBagSubstitutions b(a); assert(b.replace_all(2,3)==9 && b.count(3)==3);
}
~~~

## 正当性と計算量

置換時は $x$ の個数を $y$ の個数に移すだけでよい。総和から古い値の寄与を引いて新しい寄与を加える。$x=y$ は重複して加算せず何もしない。

種類数 $D$ として初期化 $O(N\log(D+2))$、更新・個数照会 $O(\log(D+2))$、総和 $O(1)$、空間 $O(D)$。
