---
title: テトロミノ落下・完成行削除による二値盤変換の逆算
documentation_of: ../../daily/algorithm/TetrominoHardDrop.hpp
---

固定済み二値盤面とテトロミノ一個に対し、向きと列を決めて真下に落とす。一度に完成行をすべて消した結果が目標盤面になる全配置を求める。

## API

`tetromino_hard_drops(p,q,kind)`（名前空間 `eez::daily::board`）

`kind` は `I,O,T,L,J,S,Z`。`quarter_turns,top,left`（時計回りの回転数と着地時の外接矩形左上）、`cleared_rows`（削除前の行番号）を返す。出現時は最上段から図形全体が盤内。途中の横移動・回転・隠し行はない。元盤面に既に完成行があれば不正。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/TetrominoHardDrop.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto p=tetromino_hard_drops({"0000"},{"0000"},'I');
    assert(p.size()==1 && p[0].cleared_rows.size()==1);
}
~~~
{% endraw %}

## 判定の根拠

各正規化形を時計回りに回し、相異なる向きごとに置ける開始列を列挙する。最上段から重ならずに連続して下げられる最後の高さのみが着地点。固定した後は全完成行を同時に消し、残る行の順序を保って下詰めする。初期形は I が水平、T は上段三個・中央の真下に一個、L は左に縦三個と右下、J は左右反転、S は上段右二個、Z は上段左二個。

## 計算量と契約

各配置で再構成・目標照合するため時間 $O(HW^2)$、出力を除く空間 $O(HW)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
