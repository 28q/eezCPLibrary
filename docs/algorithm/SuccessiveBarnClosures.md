---
title: 順番に農場を閉鎖したとき開いている道路網の連結を追跡する
documentation_of: ../../daily/algorithm/SuccessiveBarnClosures.hpp
---

## 問題

無向道路と頂点の閉鎖順に対し、各閉鎖直前に残りの頂点同士が行き来できるかの列を返す。

## API

`successive_barn_closures(n, roads, order)`。`order` は全頂点の順列。返す $N$ 要素は順に 0 個、1 個、…、$N-1$ 個を閉めた時点の結果。空なら空列。

## 計算量

$N$ 頂点、$M$ 道路に対し時間 $O((N+M)\alpha(N))$、空間 $O(N+M)$。

## なぜ正しいか

閉鎖を逆から見て頂点を開設すれば、使える連結成分は増設・併合だけで更新できる。頂点開設時に成分を一つ増やし、開設済みの隣接駅との併合が成功するたび一つ減らす。現在の成分数が 1 なら、ちょうどその時点の全駅が往来できる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/SuccessiveBarnClosures.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert((successive_barn_closures(3,{{0,1},{1,2}},{1,0,2})==std::vector<bool>{true,false,true}));
}
~~~
{% endraw %}
