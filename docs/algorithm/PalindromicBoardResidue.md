---
title: 全行・全列が回文になるようにビットを反転する
documentation_of: ../../daily/algorithm/PalindromicBoardResidue.hpp
---

二値盤面に対し、個々のセルを反転し、すべての行と列を回文にする。同時に盤面中の 1 の総数を指定の剰余（法 4）にする。

## API

`palindromic_board_residue(p,residue=0)`（名前空間 `eez::daily::board`）

`optional<vector<Cell>>`。最短で反転するセルの列、不能なら `nullopt`。`residue` は $0,1,2,3$。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/PalindromicBoardResidue.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto s=palindromic_board_residue({"10","00"});
    assert(s && s->size()==1);
}
~~~
{% endraw %}

## 判定の根拠

上下・左右の鏡映で同じ値を取るべきセルは大きさ $1,2,4$ の独立な軌道になる。各軌道を全 $0$ または全 $1$ にする費用を数え、処理済みの $1$ の個数を法 $4$ で持つ DP を行う。最後に一つの最短経路を逆にたどる。

## 計算量と契約

時間・空間 $O(HW)$。 幅ゼロの入力も行数に比例する形状検査を行う。行長が不揃いなら `invalid_argument`。各辺とセル数は `INT_MAX-1` 以下。
