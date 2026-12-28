---
title: セル既定の相対旋回を上書きしてゴールへ進む最安経路を求める
documentation_of: ../../daily/algorithm/RelativeTurnOverrideRoute.hpp
---

各セルには直進・右・反転・左・停止の命令がある。既定なら無料、上書きすると選んだ旋回の費用を支払い、隣へ進む。初期向きと始終点に対して最小費用を求める。

## API

`relative_turn_override_route(a,s,t,dir,cost)`。旋回0..3は直進右反転左、4は停止。向き0..3は北東南西。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/RelativeTurnOverrideRoute.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    Matrix a(1,std::vector<int>{4,4});assert(relative_turn_override_route(a,{0,0},{0,1},1,{3,4,5,6})==3);
}
~~~
{% endraw %}

## 正当性

位置と向きの組から次の絶対方向は相対旋回で決まる。上書きは一回限りなので、同セル再訪も独立の辺として扱える。

## 計算量・制約

時間 $O(HW\log(HW))$、空間 $O(HW)$。
