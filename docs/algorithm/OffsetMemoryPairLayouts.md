---
title: 指定相対位置を満たす神経衰弱のペア配置数を求める
documentation_of: ../../daily/algorithm/OffsetMemoryPairLayouts.hpp
---

長方形盤に同じ札の組を並べる。各組の2マスの差が許可された変位またはその逆であるとき、札名の付け替えを同一視した全マスのペア分割数を求める。

## API

`offset_memory_pair_layouts(h,w,offsets)`。20セルまで、重複や逆向きの変位は二重に数えない。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/OffsetMemoryPairLayouts.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(offset_memory_pair_layouts(2,2,{{0,1},{1,0}})==2);
}
~~~
{% endraw %}

## 正当性

未使用の最小位置を常に先に取り、その相手だけを全探索する。各無名分割にはその選択列が一意で、未使用マスクに対する答えを再利用できる。

## 計算量・制約

セル数 $V$、入力変位数 $D$ に対し時間 $O(VD+V2^V)$、空間 $O(2^V+V)$。
