---
title: トーラス二値格子の反転・値に応じた旋回・移動の反復（Langton のアリ）
documentation_of: ../../daily/algorithm/ToroidalTurningAnt.hpp
---

二値盤の指定位置・向きから始め、白なら右折、黒なら左折し、そのセルを反転して一歩進む。端から反対側へ回るとき、指定手数後の盤・位置・向きを求める。

## API

`toroidal_turning_ant(g,start,direction,steps)`。盤は `0` が白、`1` が黒。向きは0,1,2,3が上,右,下,左。steps は uint64_t、時間は手数に比例。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ToroidalTurningAnt.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto a=toroidal_turning_ant({"00"},{0,0},0,1);
    assert((a.board==Bits{"10"}&&a.position==Cell{0,1}&&a.direction==1));
}
~~~
{% endraw %}

## 正当性

各手で読むのは移動前のセルのみなので、反転前のビットで回転方向を選び、反転後に一歩進む直接シミュレーションと定義が一致する。座標ごとに端の一歩だけを折り返す。

## 計算量・制約

時間 $O(HW+T)$、領域 $O(HW)$（返す盤込み）。周期短縮は仮定しない。
