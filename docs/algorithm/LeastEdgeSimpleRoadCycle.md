---
title: 全単純閉路における最小辺重みの最小化と閉路復元
documentation_of: ../../daily/algorithm/LeastEdgeSimpleRoadCycle.hpp
---

## 問題

重み付き単純無向網が与えられる。全ての単純閉路を対象に、閉路上の最小辺重みが可能な限り小さい閉路を一つ求める。

## API

`find(n, roads)`。`Road{u,v,weight}`。0 始まりの単純無向グラフ（自己辺・平行辺なし）を渡す。閉路がない場合は `nullopt`。閉路は同じ始点を末尾に再掲しない。

## 計算量

入力の単純性検査を含め時間 $O(N+M\log M)$、空間 $O(N+M)$。

## なぜ正しいか

辺が単純閉路の一部になれることと、橋でないことは同値。橋でない辺の中から最も軽いものを選ぶ。この一辺を禁止して両端間を BFS すれば単純な迂回路が必ずあり、元の辺で閉じた周回が目標値を達成する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/LeastEdgeSimpleRoadCycle.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using P=LeastEdgeSimpleRoadCycle;std::vector<P::Road>e{{0,1,9},{1,2,4},{2,0,7},{0,3,1}};
    auto a=P::find(4,e);assert(a && a->weight==4 && a->vertices.size()==3);
}
~~~
{% endraw %}
