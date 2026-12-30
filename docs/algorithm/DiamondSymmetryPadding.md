---
title: 既存ラベル配置を保存する上下・左右対称菱形への最少セル追加
documentation_of: ../../daily/algorithm/DiamondSymmetryPadding.hpp
---

段ごとのセル数が1,2,…,K,…,2,1の菱形と整数ラベルに対し、既存部分をそのまま含む上下・左右対称な菱形へ拡張するのに必要な追加セル数を最小化する。

## API

`diamond_symmetry_padding(rows)`。行は詰めたラベル列で渡す。返す中心は元の 2K−1 正方格子内の座標。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/DiamondSymmetryPadding.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto d=diamond_symmetry_padding({{1},{1,2},{1}}); assert(d.added==5);
}
~~~
{% endraw %}

## 正当性

候補中心の水平軸・垂直軸に関して、反射先も入力内なら値が一致する必要がある。両軸を反射した対も、菱形のマンハッタン距離条件から二つの中間点の少なくとも一方が入力内にあるので、一軸検査で十分。中心をずらす距離の和が必要半径の増分。各軸について最短の整合するずれを独立に選ぶ。

## 計算量・制約

時間 $O(K^3)$、空間 $O(K^2)$。$1\le K\le500$。
