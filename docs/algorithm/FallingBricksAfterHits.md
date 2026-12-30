---
title: セル削除クエリによる上辺からの非連結化セル数
documentation_of: ../../daily/algorithm/FallingBricksAfterHits.hpp
---

天井（最上段）と上下左右でつながったレンガだけが保持される。安定な初期盤面と打撃位置の列に対し、各打撃で直接取り除いたレンガ以外に何個落ちるか、最後に何が残るかを求める。

## API

`falling_bricks_after_hits(p,hits)`（名前空間 `eez::daily::board`）

`BrickHitResult{fell,final}`。レンガは `1`。すでにないレンガを打っても零個。重複打撃はそのまま渡せる。初期盤面に浮いたレンガ、盤外座標は `invalid_argument`。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/FallingBricksAfterHits.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto r=falling_bricks_after_hits({"10","11"},{{0,0}});
    assert(r.fell[0]==2);
}
~~~
{% endraw %}

## 判定の根拠

全指定セルを先に消し、打撃を逆順に正のセルの追加に直す。天井につながる成分の大きさが増えたとき、追加したセル以外の増分が前向きの落下数。逆順でまだ浮いているセルは、前向きには既に落ちたセルに対応し、天井成分に入るまで数えない。

## 計算量と契約

打撃数 $K$、セル数 $N=HW$ として時間 $O((N+K)\alpha(N))$、空間 $O(N+K)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
