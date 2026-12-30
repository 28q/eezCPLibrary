---
title: 障害物に隣接しないセルの再帰開示で全安全セルを覆う最少始点数
documentation_of: ../../daily/algorithm/MinesweeperRevealPlan.hpp
---

地雷の位置が既知の盤面に対し、地雷を押さずにすべての安全セルを開く最小クリック列を求める。周囲八マスに地雷がないセルを開くと、その八近傍が再帰的に開く。

## API

`minesweeper_reveal_plan(mines)`（名前空間 `eez::daily::board`）

`1` が地雷、`0` が安全。`vector<Cell>` に開始時に全セルを隠した状態からの最短クリック列を返す。地雷の推測や未知盤面の攻略ではない。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/MinesweeperRevealPlan.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto p=minesweeper_reveal_plan({"000","000"});
    assert(p.size()==1);
}
~~~
{% endraw %}

## 判定の根拠

周囲に地雷のないセルの八連結成分は一クリックで全体と境界の数字を開く。離れた零成分は他から自動で開かないので各成分に少なくとも一回必要。いずれの零成分にも接しない安全な数字セルは自身を一度クリックする以外にない。

## 計算量と契約

時間・空間 $O(HW)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
