---
title: 経路全体のXORが指定値になる右下歩行を半分ずつ数える
documentation_of: ../../daily/algorithm/MitmGridXorPaths.hpp
---

20×20以下の整数盤で左上から右下へ右または下に移動する。通った全セルの32bit XORが指定値に等しい経路の総数を求める。

## API

`mitm_grid_xor_paths(a,target)`。セル値のビット表現を uint32 として扱う。開始と終了を含む。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/MitmGridXorPaths.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(mitm_grid_xor_paths({{1,2},{3,4}},7)==1);
}
~~~
{% endraw %}

## 正当性

総歩数の中点の反対角線で経路を分ける。前半は中点を含むXORで分類し、後半の照会では中点を含めない。中点が同じで前半XOR＝target XOR 後半XORとなる前半の個数を加えれば各完全経路が一意に数えられる。

## 計算量・制約

$L=H+W-2$ としてハッシュの期待時間 $O(2^{\lceil L/2\rceil})$、領域 $O(2^{\lfloor L/2\rfloor}+L)$。
