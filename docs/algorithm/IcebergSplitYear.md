---
title: 正セルの値を零近傍数だけ減らす反復の初回成分分裂時刻
documentation_of: ../../daily/algorithm/IcebergSplitYear.hpp
---

各セルに氷山の高さがあり、0は海で盤外も海とする。毎年、年初に四近傍に接する海セル数だけ高さを減らし、0未満を0にする。正のセルが初めて二成分以上になる年、または分裂しないまま消えることを求める。

## API

`iceberg_split_year(a)`。初期高さは非負32ビット。既に二成分以上なら0。巨大な高さに対しても空白年をまとめて飛ばす。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/IcebergSplitYear.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(iceberg_split_year({{6,1,6}})==1);
}
~~~
{% endraw %}

## 正当性

高さが正のセルの集合が変わるまでは各セルの年間の減少量が一定。露出セルの高さを減少量で割って切り上げた最少年数だけまとめて進める。この間に消えるセルは無いため連結性が変化せず、次の事象時刻のみ調べれば十分。

## 計算量・制約

セル数 $N=HW$、消失が起きる異なる年数 $E\leq N$ として時間 $O(N+EN)$、領域 $O(N)$。
