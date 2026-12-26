---
title: 根へ向かう路線で全要点検辺を覆う最少の終点を選ぶ
documentation_of: ../../daily/algorithm/CoverMarkedTreeRoads.hpp
---

## 問題

木の指定辺をすべて通るよう、根から選んだ頂点までの経路を取る。選ぶ頂点数が最少の集合を返す。

## API

`cover_marked_tree_roads(parent, marked_parent_edge)` は終点の 0 始まり番号列。辺フラグは子の添字を使い、根に対応する値は 0。対象辺なしなら空。

## 計算量

時間・空間 $O(N)$。

## なぜ正しいか

指定された辺へ、根からの経路を通すには、子側の部分木に少なくとも一つの終点が必要。帰りがけで子孫に終点がなく、親辺が指定なら現在頂点を一つ選ぶ。ここで必要な一つをどこに置いても祖先の指定辺を覆う効果は同じで、各追加の下界に重複はない。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/CoverMarkedTreeRoads.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert((cover_marked_tree_roads({-1,0,1,0},{0,1,1,0})==std::vector<int>{2}));
}
~~~
{% endraw %}
