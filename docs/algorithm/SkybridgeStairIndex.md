---
title: 隣接列間の同高さ移動費 0・列内の垂直移動費 1 の最短距離クエリ
documentation_of: ../../daily/algorithm/SkybridgeStairIndex.hpp
---

各区画に指定階数の建物があり、隣の建物の同じ階へは無料で渡れる。建物内の上下には一階につき1かかる。出発階・到着階を含む各問い合わせに対する最少の階段段数を求める。

## API

`SkybridgeStairIndex index(heights); index.stairs(from,level1,to,level2)`。階は1始まり。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/SkybridgeStairIndex.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    SkybridgeStairIndex q({{8,2,7}}); assert(q.stairs({0,0},8,{0,2},7)==11);
}
~~~
{% endraw %}

## 正当性

二点を水平に結べる最高階は、各隣接辺に低い側の高さを与えたときの最大ボトルネック。最大全域木上でもこの値は保存される。両端の階とその値の最小まで下がって渡り、必要分だけ上るのが最適。

## 計算量・制約

$S=HW$。前処理時間・空間 $O(S\log(S+1))$、問い合わせ $O(\log(S+1))$。
