---
title: 通行料を順に零へ下げる格子の脱出費用
documentation_of: ../../daily/algorithm/DecrementalGridExitCosts.hpp
---

初めは全セルに入場料一がある長方形盤面に対し、指定セルの入場料を順次零にする。任意のセルから盤外へ逃げるために払う最小入場料を求める。始点自身の入場料は数えない。

## API

`DecrementalGridExitCosts(h,w)`（名前空間 `eez::daily::board`）

`cost(cell)` は現時点の最少額。`erase(cell)` は入場料を零にし、`{変更があったか,変更直前の脱出費用}` を返す。境界セルは一歩で盤外に出られ、常に零。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/DecrementalGridExitCosts.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    DecrementalGridExitCosts d(3,3);
    assert(d.cost({1,1})==1);
    d.erase({0,1});
    assert(d.cost({1,1})==0);
}
~~~
{% endraw %}

## 判定の根拠

初期費用は最寄り境界までの距離。セル $u$ の入場料だけが減った後、新しく安くなる経路はそこを通る。隣から $u$ に入り、$u$ の最適経路を使う費用が過去値を下回る場合だけ更新を伝播する。一回の変更で各セルの最適値は高々一しか減らない（単純経路で $u$ に入るのは一回以内）。

## 計算量と契約

構築 $O(HW)$、問い合わせ $O(1)$。更新総計は $K$ 回に対し $O(K+HW\min(H,W))$、空間 $O(HW)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
