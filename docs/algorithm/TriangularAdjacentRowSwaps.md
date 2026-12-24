---
title: 隣接行交換で上三角部分を零にする
documentation_of: ../../daily/algorithm/TriangularAdjacentRowSwaps.hpp
---

二値正方行列に対し、隣り合う二行の交換だけで、主対角線より厳密に上のすべてのセルを 0 にする最小交換数を求める。

## API

`triangular_adjacent_row_swaps(p)`（名前空間 `eez::daily::board`）

`optional<TriangleRowPlan>`。`swaps` に最小回数。`lifts` の `{from,to}` は**現在の行番号** `from` を隣接交換で `to` まで浮上させる一括命令。非正方・不能なら `nullopt`。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/TriangularAdjacentRowSwaps.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto p=triangular_adjacent_row_swaps({"01","10"});
    assert(p && p->swaps==1);
}
~~~
{% endraw %}

## 判定の根拠

位置 $i$ へ置ける行は、最後の 1 の列番号が $i$ 以下のものだけ。上から処理し、まだ残る中で最初に置ける行を引き上げる。より後の適格行を先に選ぶ解では、二つの適格行の最終位置を交換しても後方の条件は緩いので合法で、現在順と逆の交差を取り除ける。これを繰り返せば貪欲順が最小。

## 計算量と契約

時間 $O(N^2)$、追加空間 $O(N)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
