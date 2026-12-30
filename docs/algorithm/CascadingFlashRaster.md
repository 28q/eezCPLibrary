---
title: 八近傍への連鎖加算・閾値リセットの反復回数と全点同期時刻
documentation_of: ../../daily/algorithm/CascadingFlashRaster.hpp
---

各セルに0〜9の値を与える。各反復で全セルを1増やし、9を超えたセルはその反復で一度だけ八近傍を1増やす。その反復で閾値を超えたセルを最後に0にする。 指定回数後の盤面・総リセット数・全セルが同時リセットする最初の反復番号（存在しなければ nullopt）。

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
