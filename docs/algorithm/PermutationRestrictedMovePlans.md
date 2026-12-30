---
title: 制約付き交換・区間ソート・回転による順列変換
documentation_of: ../../daily/algorithm/PermutationRestrictedMovePlans.hpp
---

名前空間 `eez::daily::arrangement`。添字・置換の値は $0$ 始まり（$0,\ldots,N-1$）。公式問題が1始まりなら値・添字を変換する。区間は半開区間。固定の操作条件ごとに別のAPIを提供する。欲しい問題を以下から選ぶ。

~~~cpp
#include "daily/algorithm/PermutationRestrictedMovePlans.hpp"
#include <cassert>
using namespace eez::daily::arrangement;
int main() {
    auto plan = minimum_proper_subarray_sorts({2,1,0});
    assert(plan && plan->size()==3);
    auto equal = simultaneous_center_swap_plan({0,1,2},{1,2,0});
    assert(equal);
    auto drift = minimum_drifting_adjacent_swaps({3,1,4},{6,2,0});
    assert(drift && drift->swaps==2);
}
~~~

<a id="sort-by-proper-subarray-sorts"></a>

## 真部分区間の昇順ソートで順列を整列する最小回数

置換 P に対して、列全体ではない1区間を1手で昇順に整列できる。全体を昇順にする最小手数を求める。

`minimum_proper_subarray_sorts(p)`：最小手数の半開区間列、または nullopt。

既に整列済みなら0。片端が正しければその端を除いた区間ソート1回で十分。そうでない場合は両端が最小・最大の逆位置でなければ、片端の正値を1回で確定して残りをソートする2手でよい。両端が逆位置のとき1手で正しい端を作れないので3手必要、prefix・suffix・prefix の順で達成する。$N<3$ の未整列は不可。[CF1525 B](https://codeforces.com/problemset/problem/1525/B) の任意並べ替えを許す操作でもこの下界は変わらない。時間 $O(N\log N)$、空間 $O(N)$、手順は高々3区間。

<a id="named-neighbor-swap-process"></a>

## 値指定の右隣交換を一括処理

置換 P と値の指定列 X に対し、順に値 X[i] を右隣と交換する。右端なら左隣と交換する。

`run_named_neighbor_swaps(p,queries)`：全指定を処理した最終置換。N=1の交換は何もしない。

値の現在位置と各位置の現在値を逆写像として保持する。1回の交換で2位置と2値の写像だけを更新すればよい。現在値によって交換の位置が変わるため、固定の交換位置列とは異なる。[ABC250 C](https://atcoder.jp/contests/abc250/tasks/abc250_c)。時間 $O(N+Q)$、空間 $O(N)$。

<a id="three-index-simultaneous-array-swaps"></a>

## 共通添字を持つ2種類の同時交換による二列の一致判定・構成

整数列 A,B が与えられる。相異なる i,j,k を選び、A の (i,j) と B の (i,k) を同時に交換する操作で一致させる。

`simultaneous_center_swap_plan(a,b)`：可否と各手の3添字。最小手数は要求しない。

多重集合が等しいことが必要。出現を対応づけた相対置換 $P$ は各手で左右から奇置換を掛けるので偶奇が不変。重複値があれば対応先2個の入替で偶置換を選べる。長さ3以上のサイクルで $j=P_i,k=P_j$ を使うと2位置を確定できる。残った2サイクルは偶数個。2個の2サイクルを1回の操作で3サイクル1個にして消す。従って偶置換なら高々 $N$ 手。$N<3$ は最初から一致する場合のみ可。[ABC296 F](https://atcoder.jp/contests/abc296/tasks/abc296_f)。時間 $O(N\log N)$、空間 $O(N)$。

<a id="adjacent-swaps-to-pair-mates"></a>

## 各ペアを隣接させる最小隣接交換

各ラベルがちょうど2回現れる列に対し、任意の隣接交換で同じラベルの2要素をすべて隣り合わせる。

`minimum_pair_adjacent_swaps(a)`：最小交換回数と、各ペアの元位置・後側を前側の隣に移す回数。

未確定の最左項とその相方を隣接させるには、他の各ペアについて両位置が内側なら2回、1位置だけ内側なら1回の交差が必要。相方を左に移せばこの下界を同時達成し、他の未確定項の相対順は不変。残存位置の Fenwick 木で交差数を数える。時間 $O(N\log N)$、空間 $O(N)$。

<a id="position-drift-adjacent-swaps"></a>

## 隣接対 (x,y)→(y+h,x−h) による列変換の最小回数

整数列 A,B と整数 h に対し、隣接対 (x,y) を (y+h,x−h) に置換する操作の最小回数を求める。

`minimum_drifting_adjacent_swaps(a,b,h=1)`：最小回数と元位置から目標位置への対応、または nullopt。

時点の値に $h\cdot i$ を足した列ではこの操作が普通の隣接交換となる。変換後の同値出現は出現順に対応づければ不要交差がない。その対応置換の転倒数が最小回数。[ARC120 C](https://atcoder.jp/contests/arc120/tasks/arc120_c) は $h=1$。変換値は64ビット、途中値の非負制約はない。時間 $O(N\log N)$、空間 $O(N)$。

<a id="min-inversions-after-one-reversal"></a>

## 区間反転1回後の転倒数最小

整数列の任意区間を高々1回反転し、転倒数の最小値を求める。

`minimum_inversions_after_reversal(a,quadratic_limit=20000)`：最小転倒数と選ぶ区間（空区間は操作なし）、既定N≤20000。

区間内2項の大小が反転し、区間外との転倒の総数は変化しない。各対の転倒改善量は、以前が逆順なら1、昇順なら−1、同値なら0。区間の改善量は短い2区間の改善量の和から重複部分を引き、両端の寄与を足すDP。最大改善を選び、1行の配列に圧縮する。時間 $O(N^2)$、空間 $O(N)$。

<a id="min-inversions-after-single-reinsertion"></a>

## 1要素抜き挿し1回後の転倒数最小

任意の1要素を1回だけ抜き挿しし、転倒数を最小化する。移動方向を右に限定するモードもある。

`minimum_inversions_after_reinsertion(a,only_right=false,quadratic_limit=20000)`：最小転倒数・抜く位置 from と挿入後位置 to。操作なしは両者−1、既定N≤20000。

移動要素がまたぐ対以外の相対順は不変。右へまたぐ小さい値は改善1、大きい値は改善−1、左向きは符号逆。同値の寄与は0。元位置を固定して両端を伸ばし最大改善を求める。[CF2072 D](https://codeforces.com/contest/2072/problem/D) では `only_right=true` とし、操作なしなら長さ1の区間を出力できる。時間 $O(N^2)$、転倒数集計込み空間 $O(N)$。

<a id="sort-by-unlocking-adjacent-indices"></a>

## 交換可能にする添字数を K 以下に制限した隣接交換整列

置換と交換を禁止する位置の集合が与えられる。この集合から高々 K 個の位置を永久に除き、禁止されていない2隣接位置間の交換だけで昇順にする最小交換回数を求める。

`minimum_unlock_adjacent_sort(p,locked,k)`：最少隣接交換回数と必要な解除位置、または nullopt。総手数は交換数＋解除位置数。

境界 $i$ を一度も交換できないと、その左側の集合は不変。接頭辞最大値が $i$ より大きい境界では必ず交換が必要で両端解除は必須。必須のロック位置だけ解除すれば、未交換境界で分けた各区間は正しい値集合を持つ。挿入ソートのように各区間を隣接整列すると全転倒数の回数で達成できる。[LC4099](https://leetcode.com/problems/minimum-operations-to-sort-with-locked-indices/)。時間 $O(N\log N)$、空間 $O(N)$。

<a id="pack-prescribed-extreme-words"></a>

## 両端の指定列を作る最小隣接交換

整数列に対して、指定の接頭辞 F と接尾辞 B が得られるまで隣接交換する。間に残る列の順番は自由。

`minimum_prefix_suffix_pack(a,front,back)`：最小交換数と元位置から目標位置への対応、または nullopt。

同値出現の最短交換では順序が保たれるため、接頭辞は左から必要な最初の出現、接尾辞は右から必要な最後の出現で対応づけてよい。残る中央項の前後を変える必要はなく相対順を保つ。こうして定まる置換の転倒数が最少手数である。時間 $O(N\log N)$、空間 $O(N)$。

<a id="max-and-threshold-permutation-sort"></a>

## 値のANDがKの交換で整列できる最大K

置換 P に対して、現在の2値のビットANDが K と等しい場合にだけ交換できる。昇順にできる最大の K を求める。

`maximum_and_swap_sort(p)`：最大 K と合法交換手順（最小手数は未保証）。既に整列済みなら規約で0。

不一致の全値 $x$ は移動が必要なので、$K$ の全ビットを含む必要がある。従って最大候補は不一致値のAND。候補 $K$ 自身も置換中に存在し、必要な各値と必ず交換できる。この値を一時バッファとして、任意の2必要値の交換を高々3手で実現できる。[LC3644](https://leetcode.com/problems/maximum-k-to-sort-a-permutation/)。時間・空間 $O(N)$、手順は高々 $3(N-1)$。

<a id="count-sequences-after-one-transposition"></a>

## 任意交換1回で得られる異なる列の数

重複を許す整数列から異なる2位置を1回だけ交換し、得られる相異なる列の個数を求める。

`count_distinct_single_swap_results(a)`：64ビットの個数。N<2 は合法操作がないので0。

異なる値の2位置を交換した場合、元列との不一致位置がその2位置なので別の交換の結果と同じにならない。同値交換は全て元の列を生成する。従って全位置対数から同値対数を引き、同値対があれば1を足す。[ABC345 C](https://atcoder.jp/contests/abc345/tasks/abc345_c) の文字は整数ラベルに変換できる。時間 $O(N\log N)$、空間 $O(N)$。

<a id="least-order-under-arbitrary-swap-budget"></a>

## 任意交換高々 K 回で得られる辞書順最小置換

置換 P を任意の2位置の交換で高々 K 回変更し、辞書順最小の置換を得る。

`least_permutation_by_bounded_arbitrary_swaps(p,k)`：辞書順最小置換とそれを実現する交換列（予算内）。

最初の未確定位置 $i$ で未使用最小値 $i$ を置くことが辞書順では最優先。この位置が未一致なら値 $i$ との交換1手が必要十分であり、既確定prefixを壊さない。位置の逆写像を維持しながら繰り返す。隣接交換予算の問題とは距離が異なる。時間・空間 $O(N)$。
