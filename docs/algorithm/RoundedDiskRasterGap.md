---
title: 円盤を距離丸めと円周の重ね描きで描いたときの差分画素数
documentation_of: ../../daily/algorithm/RoundedDiskRasterGap.hpp
---

半径Rの円盤を「原点距離を最寄り整数に丸めてR以下」とする描画と、整数半径0からRまで各円周の一方の座標を丸めて対称点を塗る描画で比較する。色の異なる格子点の数を求める。

## API

`rounded_disk_raster_gap(r)`。0≤r≤10⁵。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/RoundedDiskRasterGap.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(rounded_disk_raster_gap(2)==4);
}
~~~
{% endraw %}

## 正当性

正しい円盤の不等式は x²+y²≤R²+R。各円周の点は真の半径からの差が1/2未満なので異なる半径どうしは交わらない。円周の1/8領域で x≤丸めた y を満たす x を数え、軸は4点、対角線は4点、それ以外は8対称点に展開する。大きい座標を固定して生成する点は、小さい座標を固定した生成にも現れる（交換すると丸め誤差は増えない）。境界の走査位置は単調に変わる。

## 計算量・制約

時間 $O(R)$、追加空間 $O(1)$。
