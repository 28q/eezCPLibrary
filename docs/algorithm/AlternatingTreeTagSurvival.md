---
title: 交互一歩の木上追跡ゲームの最大生存時間
documentation_of: ../../daily/algorithm/AlternatingTreeTagSurvival.hpp
---

## 問題

木の異なる初期駅から逃走側と追跡側が交互に必ず一歩動く。最適に行動した場合、捕まるまでに追跡側が移動する回数を求める。

## API

`alternating_tree_tag_survival(parent, runner, pursuer)`。異なる初期駅を指定。逃走が先手で、両者は停止不可、どちらの手で同じ頂点に来ても終了。

## 計算量

時間・空間ともに $O(N)$。

## なぜ正しいか

追跡者が常に一意の道を詰めると、逃走者が先着できる領域から外へは逃げられない。逃走側はこの領域内で追跡開始地点から最遠の葉を目指すことで上限に達する。葉では停止できず、距離の偶奇に応じて捕まるのは追跡手中またはその次の逃走手中になる。いずれも追跡側の移動回数は最遠距離から 1 引いた値。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/AlternatingTreeTagSurvival.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(alternating_tree_tag_survival({-1,0,1,2},2,0)==2);
}
~~~
{% endraw %}
