---
title: 行・列のラベル数と最初の非空ラベル指定による配置構成
documentation_of: ../../daily/algorithm/VisibleABCBoard.hpp
---

$3\le N\le5$ の正方形に A,B,C を各行各列にちょうど一個ずつ配置する。左から見た各行、上から見た各列の最初の文字が指定どおりになる盤面を求める。

## API

`visible_abc_board(left,top)`（名前空間 `eez::daily::board`）

`optional<vector<string>>`。空きは `.`。文字・長さが契約外なら `invalid_argument`、有効な指定で解がなければ `nullopt`。任意サイズのラテン方陣ソルバーではない。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/VisibleABCBoard.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto p=visible_abc_board("ABC","ABC");
    assert(p && p->size()==3);
}
~~~
{% endraw %}

## 判定の根拠

各行で A,B,C を置く相異なる三マスを列挙し、左端の手掛かりで絞る。行を上から決めると各列の最初の文字と、既に使った色の集合だけで矛盾と残りマス数不足を判定できる。枝を捨てるのはこれらの必要条件を破ったときだけなので解を取りこぼさない。

## 計算量と契約

行ごとの候補上限は $B=N(N-1)(N-2)/3$。最悪時間 $O(N^2B^N)$、空間 $O(N^2 B)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
