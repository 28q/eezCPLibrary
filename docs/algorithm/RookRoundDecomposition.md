---
title: 各行・列に一個ずつ置く操作に分解する
documentation_of: ../../daily/algorithm/RookRoundDecomposition.hpp
---

非負整数の正方行列に対し、一手で各行・各列にちょうど一個ずつ駒を置いて、各セルの個数を指定どおりにできるかを判定する。

## API

`rook_round_decomposition(target)`（名前空間 `eez::daily::board`）

`optional<RookRoundPlan>` の `rounds` が必要な手数。各 `runs` の `repeat` 回、行 `i` の `column[i]` 列に一個ずつ置く。非正方なら `nullopt`、負数は `invalid_argument`。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/RookRoundDecomposition.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto p=rook_round_decomposition({{2,1},{1,2}});
    assert(p && p->rounds==3 && p->runs.size()==2);
}
~~~
{% endraw %}

## 判定の根拠

全行・全列の和が同じであることが必要。共通和を $K>0$ とすると、$s$ 行分の駒 $sK$ 個を収めるには少なくとも $s$ 列の正のセルと接続しなければならない。Hall の定理で正のセルに完全マッチングがある。選んだセルの最小残量をまとめて差し引くと、行和・列和の一致を保ちながら正のセルが一つ以上減る。

## 計算量と契約

$N$ 次、初期の正のセル数 $E$、出力バッチ数 $R\le E$。時間 $O(R(N^2+E\sqrt N)+N^2)$、出力を除く空間 $O(N^2)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
