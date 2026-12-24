---
title: 初期モデルを保ったまま行・列・対角線の得点を最大化
documentation_of: ../../daily/algorithm/FashionModelUpgrades.hpp
---

正方形の各マスにルーク型 `x`、ビショップ型 `+`、両用型 `o` を置く。初期能力を消さず攻撃範囲が衝突しないように追加・昇格し、能力の総数を最大化する。

## API

`fashion_model_upgrades(P)`（名前空間 `eez::daily::board`）

`.` は空き。`o` は2点、他の二種は1点。`board` は完成盤、`edits` は変更マスと最終種、`score` は最大得点。初期盤が既に衝突するなら `nullopt`。変更マス数の最小化はしない。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/FashionModelUpgrades.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto p=fashion_model_upgrades({"..",".."}); assert(p && p->score==4);
}
~~~
{% endraw %}

## 判定の根拠

ルーク能力とビショップ能力は同じマスに重ねられるため独立に最大化できる。未使用の行・列は任意に組み、未使用の二種類の対角線は実在する交点を辺とする最大二部マッチングで組む。

## 計算量と契約

辺長 $N$ として時間 $O(N^2\sqrt N)$、領域 $O(N^2)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
