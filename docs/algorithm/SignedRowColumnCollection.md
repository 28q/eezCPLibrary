---
title: 負のセルで交差せず行と列の和集合の得点を最大化する
documentation_of: ../../daily/algorithm/SignedRowColumnCollection.hpp
---

整数盤で任意の行と列を選び、その和集合に含まれる値を一度ずつ足す。負のセルの行と列を同時に選ぶことは禁止するとき、最大得点と選択を求める。

## API

`signed_row_column_collection(score)`。全く選ばないことも可。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/SignedRowColumnCollection.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto s=signed_row_column_collection({{4,-3},{-2,5}}); assert(s.score==4);
}
~~~
{% endraw %}

## 正当性

正のセルについて、行も列も取らなければその正点を失う。負のセルのペナルティは行を取った分と列を取った分に線形に分け、両方取る組合せには十分大きな罰を課す。行を選ぶ側と列を選ぶ側を逆側に置くとこれら全てをカットで表現できる。

## 計算量・制約

$V=H+W+2,E=O(HW+H+W)$ として時間 $O(V^2E)$、空間 $O(V+E)$。
