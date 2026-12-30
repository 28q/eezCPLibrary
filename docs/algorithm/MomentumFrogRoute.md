---
title: 前回跳躍距離±1の遷移制約付き一次元点間到達
documentation_of: ../../daily/algorithm/MomentumFrogRoute.hpp
---

## 問題

0から始まる整列済みの石の座標が与えられる。最初は1、以後は前回の距離から高々1変えて右へ跳ぶとき、最後の石への最少手順を求める。

## API

`momentum_frog_route(stones)` は最少跳躍回数の石番号列、または不可能を返す。

石は int32_t 座標の狭義昇順列。戻り値は始点と終点を含む入力添字列。1つだけなら {0}。空列・0以外の始点・重複座標は invalid_argument。

## 計算量

$N$ は石数、$S$ は実際に訪れる（石・直前距離）の状態数。最悪 $S=O(N^2)$。 時間 $O((N+S)\log N)$、領域 $O(N+S)$。

## なぜ正しいか

次の候補は現在の石と直前の距離だけで決まり、高々3個。右向きに着地できる状態を幅優先探索し、初めて終点に着いた手順を親から復元する。到達しない石と速度を直積で確保しない。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/MomentumFrogRoute.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::int32_t> p{0,1,3,5,8};
    auto s=momentum_frog_route(p);assert(s && s->size()==5);
}
~~~
{% endraw %}
