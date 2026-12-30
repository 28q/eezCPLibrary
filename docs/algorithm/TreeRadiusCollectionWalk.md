---
title: 木の指定点を距離制約内から回収する閉歩道最短距離
documentation_of: ../../daily/algorithm/TreeRadiusCollectionWalk.hpp
---

## 問題

木上の印と半径 $R$ が与えられる。任意の頂点から出発し、訪れた頂点から距離 $R$ 以内の印を回収して出発点に戻る最短の歩道を求める。

## API

`tree_radius_collection_walk(parent,marked,radius)` は最短の閉じた歩道（移動回数は長さ−1）を返す。

marked は0/1、radius は非負。印がない場合も始点を1個返す。始点を固定する問題や最後に帰還しなくてよい問題とは異なる。

親配列は0始まりで、根だけ `-1` とする。空の木、閉路、範囲外の親は `invalid_argument`。

## 計算量

$N$ は頂点数。 時間 $O(N)$、補助領域 $O(N)$。

## なぜ正しいか

印の最小連結部分木を、印のない葉を繰り返し除去して作る。次に葉を同時に R 層除く。残った辺は両側に半径以上離れた印があるため通行必須。残る木を往復すれば全て回収できる。辺が残らなければ中央で動かずに取れる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/TreeRadiusCollectionWalk.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> parent{-1,0,1,2,3}, marked{1,0,0,0,1};
    auto walk=tree_radius_collection_walk(parent,marked,1);
    assert(walk.size()==5 && walk.front()==walk.back());
}
~~~
{% endraw %}
