---
title: 複数スタックの指定要素上の接尾辞移動と元スタックへの返却
documentation_of: ../../daily/algorithm/UnstackAndPileCubes.hpp
---

一個ずつ床に置かれた積木に対し、選んだ積木より上の物を床に戻し、選んだ積木を指定先の山頂または床へ移す。同じ山で既に選んだ積木が指定先より上なら無視する。

## API

`UnstackAndPileCubes(n)` の `move(a,b)`（b=-1は床）と `piles()`。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/UnstackAndPileCubes.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    UnstackAndPileCubes s(3);s.move(1,0);assert(s.piles().size()==2);
}
~~~
{% endraw %}

## 正当性

積木の所属山と高さを保持する。無視する指示を先に除外し、選んだ物の上を各々床へ戻してから指定先の現在の山に追加する。

## 計算量・制約

1手および全山取り出し $O(N)$、空間 $O(N)$。
