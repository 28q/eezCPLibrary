---
title: 外周と非連結な四連結成分を K 個残す最少セル削除
documentation_of: ../../daily/algorithm/RetainKInlandLakes.hpp
---

長方形の水・陸盤のうち、外周に接しない水の四連結成分を湖とする。湖を選んで成分全体を陸に変え、ちょうど K 湖を残すときの最少埋め立てセル数と完成盤を求める。

## API

`retain_k_inland_lakes(g,k)`。水は `.`、陸は `*`。Kは非負。海の分断・新しい湖の造成は操作に含めない。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/RetainKInlandLakes.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=retain_k_inland_lakes({"***","*.*","***"},0);
    assert(p&&p->filled==1&&p->board[1][1]=='*');
}
~~~
{% endraw %}

## 正当性

外周成分を除いて各湖の面積を数える。同じ湖を部分的に埋めても湖を1個なくせない。異なる湖は独立なので、消すべき個数だけ小さい順に埋めるのが最少。

## 計算量・制約

セル数 $N$、湖数 $L$。時間 $O(N+L\log L)$、領域 $O(N)$。
