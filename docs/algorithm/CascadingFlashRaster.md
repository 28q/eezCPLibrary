---
title: 8近傍へ連鎖する発光盤の総発光数と初回同期を求める
documentation_of: ../../daily/algorithm/CascadingFlashRaster.hpp
---

各セルに0〜9の値を与える。毎ラウンドすべてを1増やし、9を超えたセルがそのラウンドに一度だけ発光して8近傍を1増やす。発光セルを最後に0にする。指定ラウンド後の値、合計発光数、全セル同時発光の初回を求める。

## API

`cascading_flash_raster(energy,rounds)`。入力は0〜9。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/CascadingFlashRaster.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto q=cascading_flash_raster({{9,9},{9,9}},1); assert(q.total==4 && q.first_sync==1 && q.energy[0][0]==0);
}
~~~
{% endraw %}

## 正当性

値が初めて10に達した瞬間だけキューへ入れる。各ラウンド中の値は非減少なので全ての発光セルが一度ずつ伝播し、処理順には依存しない。最後に10以上を0へ戻す。

## 計算量・制約

初期化 $O(HW)$、1ラウンド $O(HW)$、空間 $O(HW)$。
