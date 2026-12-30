---
title: 各行・各列に重複値を含まない行列への最少変更
documentation_of: ../../daily/algorithm/CostumeConflictRecolor.hpp
---

整数色の行列に対し、セルを任意の新色へ変更し、各行・各列が同色を二度含まないようにする最少変更数を求める。

## API

`costume_conflict_recolor(p)`（名前空間 `eez::daily::board`）

`vector<CostumeEdit>` の `{cell,new_value}` が最適変更。新色には元の 32 bit ラベルと衝突しない相異なる 64 bit 値を使用する。使用可能色数を制限する問題ではない。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/CostumeConflictRecolor.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto p=costume_conflict_recolor({{5,5},{5,5}});
    assert(p.size()==2 && p[0].new_value>INT32_MAX);
}
~~~
{% endraw %}

## 判定の根拠

各元色について残してよい位置は、行と列を頂点とする二部グラフのマッチングになる。同じ色の最大マッチングを残した数が上限で、他のセルには全て別の新色を使えば各色の上限を同時に達成できる。

## 計算量と契約

$N=HW\ge2$ として、時間 $O(N\log N+N\sqrt{H+W})$、空間 $O(N)$。各色の未使用の行列番号は圧縮する。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
