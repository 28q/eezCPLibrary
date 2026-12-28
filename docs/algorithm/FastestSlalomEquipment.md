---
title: 全ゲートを横移動制約内で通れる最速の滑走速度
documentation_of: ../../daily/algorithm/FastestSlalomEquipment.hpp
---

## 問題

高さ順に置かれた横向きゲートとスキーの速度候補がある。一定の下向き速度と水平速度の上限を保ち全部を通れる最大候補速度を求める。

## API

`choose(gates,width,horizontal,speeds)`。`Gate{left,height}` は高さの昇順。最初の横位置は自由。座標の絶対値・幅は $10^8$ 以下、横速度・候補速度は $10^6$ 以下。境界でちょうど触れても通過可。

## 計算量

ゲート数 $N$、候補数 $S$ に対し時間 $O(S\log S+N\log(S+1))$、空間 $O(S)$。

## なぜ正しいか

下向き速度を $v$ として横座標を $v$ 倍すると、ゲート間で動ける幅は高さ差×水平速度という整数になる。現在到達可能な区間を左右へ広げて次のゲートと交差させる。速い候補ほど可能集合は小さくなるので、速度順の二分探索で最大値を得る。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/FastestSlalomEquipment.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using A=FastestSlalomEquipment;
    assert(A::choose({{0,0},{3,1}},1,2,{1,2})==1);
}
~~~
{% endraw %}
