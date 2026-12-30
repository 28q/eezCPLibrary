---
title: 複数スタックの先頭の同値ペアを削除する全空化判定
documentation_of: ../../daily/algorithm/TubePairUnload.hpp
---

## 問題

各色がちょうど2個ある筒の列に対し、異なる筒の先頭が同色なら同時に取り出し、全て空にできるか求める。

## API

`tube_pair_unload(tubes,colors)` は取り出す筒番号のペア列、不能なら `nullopt`を返す。

筒は上から順、色は0始まり。

## 計算量

N は色数、K は筒数。 時間 $O(N+K)$、領域 $O(N+K)$。

## なぜ正しいか

出そろった色の2球は他の色の操作に使えず、取り出しを先に行っても解を失わない。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/TubePairUnload.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto p=tube_pair_unload({ {0,1},{0,1} },2); assert(p && p->size()==2);
}
~~~
{% endraw %}
