---
title: 色付き立方体の指示された面だけを順に回転する
documentation_of: ../../daily/algorithm/FaceTurnCube.hpp
---

完成状態の3×3×3立方体と既知の面回転列を与える。各手をその面の外から見た向きに適用した後の6面の色を求める。

## API

`face_turn_cube(moves)`。各手は U,D,F,B,L,R と +（時計回り）または - の2文字。戻り値の同名キーは外から見た各面の行列。初期色は順に w,y,r,o,g,b。U の上は背面、D の上は正面、側面の上は上面。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/FaceTurnCube.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto a=face_turn_cube({"L-"});
    assert((a.at('U')==Bits{"rww","rww","rww"}));
}
~~~
{% endraw %}

## 正当性

各シールの位置と外向き法線を3次元整数ベクトルで保持する。回転軸上の座標が1の層のみ、軸への射影と外積で90度回転する。位置と法線を同時に変換するので、隣接面に渡る列も正しい向きになる。

## 計算量・制約

$K$ 手の時間 $O(K)$、補助領域 $O(1)$（54枚固定）。
