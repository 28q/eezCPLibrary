---
title: 正負のセル積が最大になる単調路を剰余の大小と混同せず選ぶ
documentation_of: ../../daily/algorithm/MaxSignedPathProduct.hpp
---

1..15行・列、絶対値4以下の整数盤で、左上から右下へ右・下移動する。訪問値の積について、非負を達成する最大のものを求める。

## API

`max_signed_path_product(a)`。値そのものを比較する。剰余出力が必要なら、最大値を選び終わった後で呼出し側が還元する。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/MaxSignedPathProduct.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(max_signed_path_product({{-1,-2},{-3,-1}})==std::nullopt);
    assert(max_signed_path_product({{-1,0},{2,-1}})==2);
}
~~~
{% endraw %}

## 正当性

同じセルで最大の接頭積と最小の接頭積を保持する。次セル値が負なら大小は逆転し、正なら順序不変、0ならすべて0になる。両極値の遷移だけで最終極値を失わない。

## 計算量・制約

時間 $O(HW)$、領域 $O(W)$。全中間積の絶対値は $4^{29}$ 以下で int64 に収まる。
