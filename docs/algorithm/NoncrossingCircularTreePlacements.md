---
title: 固定円周席に無交差で木を配置する通り数
documentation_of: ../../daily/algorithm/NoncrossingCircularTreePlacements.hpp
---

## 問題

ラベル付きの木の全駅を固定した円周上の席に配置する。辺の弦同士が内部で交わらない配置数を求める。

## API

`count(parent,mod)`。席は区別し回転・反転も別に数える。正の法は素数でなくてもよい。

## 計算量

時間・空間 $O(N)$。

## なぜ正しいか

各子の部分木は円周順の連続区間となる。根では子の順を選び、非根では子の順に加えて自身を置く間を選ぶ。各頂点の選択肢はその次数の階乗であり、根の席の $N$ 通りを掛ける。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/NoncrossingCircularTreePlacements.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(NoncrossingCircularTreePlacements::count({-1,0,0,0},100)==24);
}
~~~
{% endraw %}
