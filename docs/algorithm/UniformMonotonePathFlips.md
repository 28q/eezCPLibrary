---
title: 行列反転で単色の右下経路を最小費用で作る
documentation_of: ../../daily/algorithm/UniformMonotonePathFlips.hpp
---

二値盤面と行・列ごとの非負費用に対し、行全体または列全体を反転し、左上から右下まで右・下だけで進む単色経路を一本作る最小費用を求める。

## API

`uniform_monotone_path_flips(p,row,col)`（名前空間 `eez::daily::board`）

行・列の費用は `vector<uint32_t>`。`optional<UniformPathPlan>` の `cost`、`rows`、`columns`、`path` に最適解を返す。セルのない盤面は `nullopt`。経路の始点・終点も含む。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/UniformMonotonePathFlips.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto s=uniform_monotone_path_flips({"01"},{100},{3,2});
    assert(s && s->cost==2 && s->columns[0]==1);
}
~~~
{% endraw %}

## 判定の根拠

経路を右に進む際、その列を初めて訪れる。前のセルと色を合わせるため新しい列の反転有無は、現在列の反転有無と二セルの元の色から一意。下も同様。各セルで現在行・列の反転有無四状態の最小値を持てばよく、通り抜けた線に戻らないため二重課金しない。

## 計算量と契約

時間・空間 $O(HW)$。費用は `uint64_t`。 幅ゼロの入力も行数に比例する形状検査を行う。行長が不揃いなら `invalid_argument`。各辺とセル数は `INT_MAX-1` 以下。
