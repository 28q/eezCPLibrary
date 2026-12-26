---
title: 渦巻きに進む砂の分配パターンを回転し盤外流出を求める
documentation_of: ../../daily/algorithm/RotatingSandStencil.hpp
---

奇数辺の砂量盤の中心から左・下・右・上と渦巻きに歩く。踏み入れたセルの砂を、進行方向に回転した固定の割合配置に分配し、端から出た砂量を求める。

## API

`rotating_sand_stencil(a)`。前方を f、直交方向を s とし −f±s は1%ずつ、±s は7%ずつ、±2s は2%ずつ、f±s は10%ずつ、2f は5%。各量を個別切捨て、残りは f へ。初期の中心は踏まず、その上の砂も保持する。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/RotatingSandStencil.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto z=rotating_sand_stencil({{0,0,0},{100,0,0},{0,0,0}});
    assert(z.lost>0 && z.lost<=100);
}
~~~
{% endraw %}

## 正当性

各ステップで出発量を確定し、整数比の各行き先を同じ基底で回転する。残余を別に運ぶため、各回で盤内・盤外を合わせた砂の総量は厳密に保存される。中心からの歩長を1,1,2,2,…と増やせば全ての対象セルを一度ずつ処理できる。

## 計算量・制約

時間・領域 $O(N^2)$。
