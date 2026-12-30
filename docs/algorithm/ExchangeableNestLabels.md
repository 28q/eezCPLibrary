---
title: 要素の所属移動・二集合の全要素交換・所属照会
documentation_of: ../../daily/algorithm/ExchangeableNestLabels.hpp
---

初期状態で要素 $i$ は集合 $i$ に属する。一要素の所属移動と、二つの集合の全要素の交換を繰り返す。 指定要素の現在の所属番号を定数時間で返す。

## API

`ExchangeableNests(n)`。0始まりで `move(pigeon,nest)`、`swap_contents(a,b)`、`nest_of(pigeon)`。同じ巣同士の交換も可。不正番号は `out_of_range`。

~~~cpp
#include "daily/algorithm/ExchangeableNestLabels.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    ExchangeableNests x(3); x.move(0,1); x.swap_contents(1,2); assert(x.nest_of(0)==2 && x.nest_of(2)==1);
}
~~~

## 正当性と計算量

巣名と実際の集合に別のIDを与える。各鳩には属する集合IDだけを持たせ、巣名から集合IDとその逆の二つの置換を持つ。巣の入れ替えは名前対応の二か所を変えるだけで、所属する全ての鳩を走査する必要がない。

初期化時間・空間 $O(N)$、移動・交換・照会は各 $O(1)$。
