---
title: 行・列・対角線の点存在照会と八近傍・自身の点削除
documentation_of: ../../daily/algorithm/SparseQueenLampBoard.hpp
---

巨大な正方形盤面で点灯中のランプは同じ行・列・二方向の斜線を照らす。あるセルが照らされているかを調べた直後、その周囲八マスと自身を一斉に消灯する操作を扱う。

## API

`SparseQueenLampBoard(n)`（名前空間 `eez::daily::board`）

`enable(cell),disable(cell)` は状態が変わったかを返す。`lit(cell)` は非破壊。`query_and_extinguish(cell)` は消灯**前**の判定値。点灯重複を数えない。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/SparseQueenLampBoard.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    SparseQueenLampBoard g(1000000000);
    g.enable({3,4});
    assert(g.query_and_extinguish({4,5}) && !g.lit({3,4}));
}
~~~
{% endraw %}

## 判定の根拠

点灯セル集合に加え、行番号・列番号・座標和・座標差ごとに点灯個数を管理する。対象線のどれかの個数が正なら点灯状態。周囲の高々九セルのみを集合から引く。盤面全体を確保しない。

## 計算量と契約

点灯数 $L\ge2$ で各操作 $O(\log L)$、空間 $O(L)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
