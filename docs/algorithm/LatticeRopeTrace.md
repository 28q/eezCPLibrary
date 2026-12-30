---
title: チェビシェフ距離制約を保つ点列の移動追従と末尾軌跡
documentation_of: ../../daily/algorithm/LatticeRopeTrace.hpp
---

すべて原点にあるK個の結び目の先頭を命令に従い上下左右に一歩ずつ進める。後続は前の結び目とチェビシェフ距離2以上なら、各座標で前の結び目へ一歩近づく。末尾が訪れた格子点を求める。

## API

`lattice_rope_trace(knots,commands,step_limit=10000000)`。命令は {UDLRの文字,回数}。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/LatticeRopeTrace.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto v=lattice_rope_trace(2,{{'R',4}}); assert(v.tail.size()==4 && v.knots.back().c==3);
}
~~~
{% endraw %}

## 正当性

一歩後の頭から末尾へ順に処理すると、各後続の更新が参照する直前の結び目はその時刻の確定位置である。各単位ステップの後と初期時刻に末尾の座標を集合へ追加する。

## 計算量・制約

歩数 $T$、結び目数 $K$、異なる訪問数 $V$ 。時間 $O(T(K+\log(V+2))+K)$、空間 $O(K+V)$。
