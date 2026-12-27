---
title: 左上を共有する全矩形のXOR値から第K位と座標を求める
documentation_of: ../../daily/algorithm/AnchoredXorOrderStatistic.hpp
---

符号なし32ビット盤について、左上から各セルまでの矩形に含まれる全要素のXORを列挙したときの、大きい方からK番目とその終端を一つ求める。同値も別セルとして数える。

## API

`anchored_xor_order_statistic(values,k)`。K は1始まり、比較は符号なし。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/AnchoredXorOrderStatistic.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    std::vector<std::vector<std::uint32_t>> a{{5,2},{1,6}}; auto p=anchored_xor_order_statistic(a,2); assert(p.first==5 && (p.second==Cell{0,0}));
}
~~~
{% endraw %}

## 正当性

行の接頭XORと直上までの矩形XORから各候補を作る。上位ビットから既に選んだ接頭部に従う候補の1の個数を数える。Kがその個数を超えるときは0を取り、その個数をKから引く。

## 計算量・制約

32ビット固定で時間 $O(HW)$、空間 $O(HW)$。
