---
title: 単色になった行・列を同時に消す過程
documentation_of: ../../daily/algorithm/SimultaneousLineErosion.hpp
---

整数ラベル行列に対し、残存セルが二個以上で全て同じ値である行・列を同時に削除する。この操作を削除対象がなくなるまで繰り返す。 反復ごとの削除行・削除列と残存行・列の添字を返す。

## API

`simultaneous_line_erosion(p)`（名前空間 `eez::daily::board`）

`ErosionResult` の `rounds` はラウンド別の元の行・列番号。`rows,columns` は最後に残る元の添字（昇順）。逐次削除ではなく、消去条件の判定はラウンド開始時の盤面で行う。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/SimultaneousLineErosion.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto p=simultaneous_line_erosion({{1,1},{1,2}});
    assert(p.rounds.size()==1 && p.rows[0]==1 && p.columns[0]==1);
}
~~~
{% endraw %}

## 判定の根拠

各線に残る色の個数を管理する。同一ラウンドで消える線をまず確定し、残る線だけの頻度を減らす。二種類以上から一種類に変わった線は次ラウンドの候補になる。ただし残存長が二以上のときに限る。色の種類は減るだけなので同じ線を何度も予約しない。

## 計算量と契約

$L=\max(H,W)$ として $L\ge2$ なら時間 $O(HW\log L)$、空間 $O(HW+H+W)$。 幅ゼロの入力も行数に比例する形状検査を行う。行長が不揃いなら `invalid_argument`。各辺とセル数は `INT_MAX-1` 以下。
