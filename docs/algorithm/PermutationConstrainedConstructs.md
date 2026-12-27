---
title: 指定条件からの置換構成・局所交換計画
documentation_of: ../../daily/algorithm/PermutationConstrainedConstructs.hpp
---

名前空間 `eez::daily::arrangement`。添字・置換の値は $0$ 始まり（$0,\ldots,N-1$）。公式問題が1始まりなら値・添字を変換する。区間は半開区間。固定の操作条件ごとに別のAPIを提供する。欲しい問題を以下から選ぶ。

~~~cpp
#include "daily/algorithm/PermutationConstrainedConstructs.hpp"
#include <cassert>
using namespace eez::daily::arrangement;
int main() {
    auto p=least_permutation_avoiding_contiguous_low_sets(3,{2});
    assert(p && *p==std::vector<int>({0,2,1}));
    auto s=one_sided_add_neighbor_sort({3,1},1);
    assert(s && s->count==1);
    assert(count_permutations_from_previous_smaller({-1,0})->count==1);
}
~~~

<a id="avoid-contiguous-smallest-label-sets"></a>

## 指定の小さい値集合が連続しない辞書順最小置換

N と禁止サイズの集合 K が与えられる。各 k∈K について最小 k 値のすべてが連続区間に収まることを禁止し、辞書順最小の置換を求める。

`least_permutation_avoiding_contiguous_low_sets(n,forbidden)`：辞書順最小置換、または nullopt。

サイズ1またはNは禁止できない。他の場合は最小値を先頭に置けるので、禁止される連続区間は必ず接頭辞になる。位置 $i$ までの値の集合が最小 $i$ 個で完結しないように、使用可能な最小値か、その次の値を貪欲に選ぶ。実装では整列列の各禁止境界で左から隣接交換する。時間・空間 $O(N+M)$（禁止数 $M$）。[ARC178 A](https://atcoder.jp/contests/arc178/tasks/arc178_a)。

<a id="sort-by-one-sided-additive-neighbor-swaps"></a>

## 右値へ定数加算して左に移す隣接交換整列

整数列 A と正整数 K が与えられる。隣接2値 (x,y) を (y+K,x) に変える操作で非減少列にできるか判定する。

`one_sided_add_neighbor_sort(a,k)`：可否と圧縮交換手順（同位置の連続回数、総回数）。N≥3 の手数は最小とは限らない。

2項の場合は2操作で両値に同じ K を加えるだけなので0回と1回を確認する。3項以上なら値域差をKで割った切り上げ+1を $M$ とし、左から第 $i$ 境界で $2iM+1$ 回操作すれば、左から順に元の右隣を十分増やして確定し、元先頭は最後へ運ばれて最大になる。圧縮計画は時間・空間 $O(N)$、展開は手数に比例。総回数の64ビット超過は overflow_error。[ARC187 A](https://atcoder.jp/contests/arc187/tasks/arc187_a)。

<a id="recolor-to-allow-different-color-adjacent-sort"></a>

## 異色隣接交換で整列可能にする最小再着色費用

置換 P と各位置の色 C（1,…,N）が与えられる。異なる色の隣接項だけを交換して整列できるように、一部の色を変更する。元の色の値を費用として総費用を最小化する。

`minimum_recolor_cost_for_adjacent_sort(p,color)`：最小費用と各項の新色。

残す同色項の相対順序は交換できないため、各色で元の値の増加部分列を残す必要がある。同色内の着色費用は等しいのでLISを残せば最適。変更する項には使用されていない色を1個ずつ割り当てる（色の種類数Nなので十分）。時間 $O(N\log N)$、空間 $O(N)$。[ARC206 B](https://atcoder.jp/contests/arc206/tasks/arc206_b)。

<a id="count-permutations-from-previous-smaller-positions"></a>

## すべての直前小要素位置から置換を数える

各位置 i について、その左側で値が P[i] より小さい最大の添字 prev[i] を指定する（存在しない場合−1）。この条件を満たす置換の個数を求める。

`count_permutations_from_previous_smaller(previous)`：可否、個数 mod 998244353、具体例。

最小Cartesian木を単調スタックで構成する。新しい位置 i を挿入する際、指定の直前小位置までスタックをpopし、その位置の右子をi、最後にpopされた頂点をiの左子にする。指定がスタック上に無ければ不可能。構成木の親値<子値のラベル付けは必要十分であり、部分木サイズ $s_v$ によるフック長公式 $N!/\prod_v s_v$ で個数、根からの順番で一例を作る。時間・空間 $O(N)$。[ARC186 B](https://atcoder.jp/contests/arc186/tasks/arc186_b)。

<a id="sort-via-prefix-extrema-swaps"></a>

## 接頭辞記録最大/最小だけを交換して整列

置換 P で自身までの接頭辞の最大値または最小値となっている2位置だけを任意交換できる。昇順にできるか判定し手順を求める。

`prefix_extrema_swap_sort(p,limit=300)`：可否と高々 N(N−1)/2 回の交換列。既定 N≤300、最大1000。

0始まり位置 i で $i>\max(P_i,N-1-P_i)$ ならその値は記録値になれず永久に動けないため不可。条件を満たす場合、末尾が最小か最大なので反対端の極値を対応する記録列に沿って先頭へ運ぶ。両極値を両端に置き中央 $N-2$ 項を再帰的に処理し、各記録最小（最大）交換前に両端を必要なら反転して中央を全体の記録にする。操作数 $O(N^2)$、実装は各深さで手順を写すため時間 $O(N^3)$、空間 $O(N^2)$。[AGC080 C](https://atcoder.jp/contests/agc080/tasks/agc080_c)。

<a id="recover-brackets-from-extreme-balanced-reading-orders"></a>

## 正しい括弧列を読む辞書順両端順列から原括弧列復元

偶数長の2置換 P,Q が与えられる。未知括弧列 S を添字の順に読むと正しい括弧列となる置換のうち、P が辞書式最小、Q が辞書式最大となるような S を求める。

`brackets_from_extreme_reading_orders(least,greatest)`：条件を満たす括弧列、または nullopt。

P の奇偶位置の対で前の添字が大きければ、その順を選ぶには開き括弧・閉じ括弧が強制される。Q の対で前が小さい場合も同様。解が存在すれば全括弧がこの2種の強制条件で確定する。候補の開・閉の添字列を保持し、残高0では開きのみ、それ以外は選べる小さい（大きい）添字を貪欲に読むことで両極端の置換が一致するか最終検査する。時間・空間 $O(N)$。[ARC141 C](https://atcoder.jp/contests/arc141/tasks/arc141_c)。

<a id="minimum-fixed-cardinality-modular-increments-to-permutation"></a>

## 指定個数ずつ剰余加算して置換化する最小回数

長さ N の剰余列 A に対し、毎回ちょうど M 個の相異なる位置を選んで1 mod Nを加える。全剰余が相異なる置換になる最小回数を求める。

`minimum_modular_increments_to_permutation(a,m)`：最小ラウンド数と各元位置の加算総回数、または nullopt。N≤1000000、1≤M<N。

整数として巻き戻さずに加算すると、最適解の一つはソート後 $B_i=x+i$（全剰余が相異なる連続整数列）にできる。$d_i=i-A_i$、$S=\sum_i d_i$ とすると非負増分・ラウンド内最大増分の制約は $x\ge-\min d_i$、$(N-M)x\ge M\max d_i-S$。総増分がMの倍数となる合同 $Nx\equiv-S\pmod M$ を満たす最小のxを取る。各項の増分はラウンド数以下なので毎回M位置の割当が存在する。時間 $O(N\log N)$、空間 $O(N)$。[ARC169 D](https://atcoder.jp/contests/arc169/tasks/arc169_d)。
