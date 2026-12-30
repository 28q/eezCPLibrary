---
title: 行・列の接頭辞の最初の 0 を 1 にする操作による行列構成
documentation_of: ../../daily/algorithm/PrefixEntryBallPushes.hpp
---

空の長方形に、行の左端か列の上端から球を押し込む。既に球があるセルでは元の球を奥へ押し、最初の空きセルまで進んで停止する。指定の二値盤を作る押し込み列を求める。

## API

`prefix_entry_ball_pushes(g)`。返値の各要素は `{row,index}`（rowなら左から、列なら上から）。0/1盤。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/PrefixEntryBallPushes.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=prefix_entry_ball_pushes({"10","11"});
    assert(p&&p->size()==3);
}
~~~
{% endraw %}

## 正当性

各1セルでは、その左側すべてまたは上側すべてが最終形でも1でなければ、そこまで押せない。この条件が成り立つなら行優先順に1セルを埋める。選んだ側の手前のセルは既にすべて1なので、このセルがちょうど最初の空きになる。

## 計算量・制約

時間 $O(HW)$、出力を除く領域 $O(W)$。幅0では行検査 $O(H)$。
