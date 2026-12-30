---
title: 二値列を単独セルと K 個の隣接ペアに分ける非零組数の最小・最大
documentation_of: ../../daily/algorithm/MixedApartmentLights.hpp
---

各行の窓の点灯状況が与えられる。横隣接2セルをまとめた部屋を行ごとにちょうど K 個、残りを単独の部屋にする。点灯セルを一つでも含む部屋の最少数と最多数を求める。

## API

`mixed_apartment_lights(g,k)`。0は消灯、1は点灯。$0\leq K\leq\lfloor W/4\rfloor$。CF原問題では $K=\lfloor W/4\rfloor$。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/MixedApartmentLights.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert((mixed_apartment_lights({"1100","1010"},1)==std::pair{3,4}));
}
~~~
{% endraw %}

## 正当性

点灯数から「両方とも点灯のペア」の数を引いたものが答え。両点灯ペア数を増やすときは11を、減らすときは11以外を左端から貪欲にペアにする。パス上では該当辺の終了が最も早いものを取ると最大本数が残る。K未満で終わるなら不足分は空いている隣接2セルで補える。実際、p個のペアを取り、残りに隣接セルがなければ未使用セルは高々 p+1 個で $W\leq 3p+1$。$p<K\leq W/4$ とは両立しない。

## 計算量・制約

時間 $O(HW)$、追加領域 $O(1)$。幅0のとき行検査 $O(H)$。
