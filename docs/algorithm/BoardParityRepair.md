---
title: 各行・各列の偶奇を最少のセル反転で合わせる
documentation_of: ../../daily/algorithm/BoardParityRepair.hpp
---

二値盤面と各行・各列に要求する 1 の個数の偶奇に対し、一セルずつ反転して同時に満たす最小手数を求める。

## API

`board_parity_repair(p,row,col)`（名前空間 `eez::daily::board`）

`row,col` は軸に対応する長さの `0,1` の文字列。`optional<vector<Cell>>` に最小反転列を返す。不能なら `nullopt`。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/BoardParityRepair.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto p=board_parity_repair({"00","00"},"11","00");
    assert(p && p->size()==2);
}
~~~
{% endraw %}

## 判定の根拠

不一致行数 $R$ と不一致列数 $C$ の偶奇は同じでなければならない。双方の不一致をまず一対ずつ交点で消す。残る側は偶数本だから、もう一方の同じ一本を経由してペアずつ消せる。長さは $\max(R,C)$ で、一手で各軸の不一致を一つしか直せない下界に一致する。

## 計算量と契約

時間 $O(HW+H+W)$、追加空間 $O(H+W)$。 幅ゼロの入力も行数に比例する形状検査を行う。行長が不揃いなら `invalid_argument`。各辺とセル数は `INT_MAX-1` 以下。
