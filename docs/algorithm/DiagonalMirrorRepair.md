---
title: 斜線を最少枚数だけ入れ替えて格子頂点を接続
documentation_of: ../../daily/algorithm/DiagonalMirrorRepair.hpp
---

各セルに `/` または逆スラッシュの一本の斜線がある。指定した二つの格子頂点を斜線伝いにつなぐために、最少何枚を反転すべきか求める。

## API

`diagonal_mirror_repair(P,start,goal)`（名前空間 `eez::daily::board`）

座標はマスではなく $0\ldots H,0\ldots W$ の頂点。`changed` は変更するセル、`vertices` は変更後に通れる頂点列。`nullopt` は不可能。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/DiagonalMirrorRepair.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto r=diagonal_mirror_repair({"/"},{0,0},{1,1}); assert(r && r->changed.size()==1);
}
~~~
{% endraw %}

## 判定の根拠

四隅間の斜辺を、現状と同じなら0、変更が必要なら1とする。斜め移動は頂点の市松色を保ち、同じセルの二つの斜辺は違う色なので、復元路に矛盾する斜線はない。

## 計算量と契約

0–1 BFS の時間・領域は $O((H+1)(W+1))$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
