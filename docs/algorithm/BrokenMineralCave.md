---
title: 行方向の先頭セル削除と非支持四連結成分の落下
documentation_of: ../../daily/algorithm/BrokenMineralCave.hpp
---

床に支えられた鉱石の洞窟に、指定された行へ左・右交互に棒を投げる。最初の鉱石を砕き、床と四連結でなくなった一つの塊を形のまま垂直に落とす。全投擲後の盤面を求める。

## API

`broken_mineral_cave(g,rows)`。1が鉱石、最初は左から投げる。rowsは上から数えた0始まりの行。初期鉱石はすべて床に連結し、各投擲で浮く四連結成分は高々一つとする。満たさなければ例外。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/BrokenMineralCave.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto a=broken_mineral_cave({"011","010","010"},{1});
    assert((a==Bits{"000","011","010"}));
}
~~~
{% endraw %}

## 正当性

床から洪水探索して支えられた鉱石を残す。浮いた塊だけを一旦取り出し、列を下から走査すると各構成セルの下端・直近の支持物までの落下可能距離が分かる。その全セルの最小値が、最初の衝突まで剛体として落ちる距離である。

## 計算量・制約

セル数 $N=HW$、投擲数 $K$。時間 $O(N+KN)$、領域 $O(N)$。
