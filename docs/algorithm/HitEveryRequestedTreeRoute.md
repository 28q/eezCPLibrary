---
title: 全指定木パスと交差する辺部分集合の個数
documentation_of: ../../daily/algorithm/HitEveryRequestedTreeRoute.hpp
---

## 問題

木と指定された複数の頂点対に対し、各指定路に少なくとも 1 本の検査辺があるような辺部分集合の個数を求める。

## API

`hit_every_requested_tree_route(parent, pairs)`。$1\le N\le64$、最大 24 制約（大きい入力は `length_error`）。同じ駅間の長さ 0 の路は被覆できない。

## 計算量

時間 $O(N+Q+2^Q)$、補助空間 $O(N+Q)$。

## なぜ正しいか

根から各頂点への辺マスクを用意すれば、両端のマスクの XOR が二駅間の辺集合。違反させる路を選んだとき、その和集合以外の辺は自由なので冪乗通りになる。包除原理で全てを満たす数を得る。途中の符号付き総和は $2^{64}$ を法として保持しても、正答は $2^{63}$ 以下なので正確に復元できる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/HitEveryRequestedTreeRoute.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(hit_every_requested_tree_route({-1,0,1},{{0,2}})==3);
    assert(hit_every_requested_tree_route({-1},{{0,0}})==0);
}
~~~
{% endraw %}
