---
title: 行列から行・列を消して一致させる
documentation_of: ../../daily/algorithm/OrderedSubmatrixDeletion.hpp
---

整数行列 $P,Q$ に対し、行全体・列全体を任意の順で削除して $P$ を $Q$ にできるかを判定する。残る行・列の相対順は保存する。

## API

`ordered_submatrix_deletion(p,q)`（名前空間 `eez::daily::board`）

`optional<SubmatrixEmbedding>`。可能なら残す `rows` と `columns`（元盤面上の昇順の添字）、不可能なら `nullopt`。軸の一方の組合せを列挙するため、少なくとも一方の選択肢数が小さい場合用。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/OrderedSubmatrixDeletion.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto v = ordered_submatrix_deletion({{1,2,3},{4,5,6}},{{4,6}});
    assert(v && v->rows[0]==1 && v->columns[1]==2);
}
~~~
{% endraw %}

## 判定の根拠

残る行の選び方を固定すると、列は選択済み行上の列ベクトルの部分列マッチになる。各列を左から貪欲に対応させても後の候補は失われない。行・列を入れ替えた探索も同じなので、列挙数を比較して方向を選ぶ。

## 計算量と契約

$P$ を $H\times W$、$Q$ を $R\times C$ とする。行列挙の場合 $O(\binom{H}{R}WR)$（$R,C,W>0$）、列列挙なら転置した式。形状チェックと軸選択で $O(H+W+R+C)$、追加空間 $O(R+C)$。 幅 $0$ の入力でも行長検査が必要。入力の `Bits` は文字 `0,1` の `vector<string>`、`Matrix` は `vector<vector<int32_t>>`。不揃いな行や不正なセル・操作寸法は `invalid_argument`。各辺と面積の上限は `INT_MAX-1` で、超過は `length_error`。

対応問題：[AtCoder ABC264 C: Matrix Reducing](https://atcoder.jp/contests/abc264/tasks/abc264_c)。
