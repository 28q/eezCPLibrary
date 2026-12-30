---
title: 同時隣接交換・隣接コピー・重み付き整列
documentation_of: ../../daily/algorithm/PermutationRoundAndWeightedTransforms.hpp
---

名前空間 `eez::daily::arrangement`。添字・通常の置換は $0$ 始まり。算術述語 API では明記された値開始番号に従う。区間は半開区間。操作規則を以下から選ぶ。

~~~cpp
#include "daily/algorithm/PermutationRoundAndWeightedTransforms.hpp"
#include <cassert>
using namespace eez::daily::arrangement;
int main() {
    assert(minimize_variation_one_adjacent_round({1,4,2}).cost==3);
    assert(permutation_can_generate_by_bilateral_neighbor_copy({0,1,2},{0,1,1}));
    assert(queue_front_reinsert_sort_rounds({3,1,2})==1);
}
~~~

<a id="minimum-variation-under-one-adjacent-swap-round"></a>

## 一斉隣接交換1回後の隣接絶対差和最小

整数列Aの隣接要素を、添字が重複しないように何組か選び一斉に交換する。操作後の隣接絶対差和を最小化する。

`minimize_variation_one_adjacent_round(a)`：最小値 `cost` と交換対列 `swaps`。

各要素は単独または隣接対のタイルを形成する。接頭部の最後のタイル幅を1または2として区間DPすると、次タイルとの境界および内部の差を一意に加えられる。直前状態で交換列を復元する。時間・空間 $O(N)$。 [CF 2303 C](https://codeforces.com/problemset/problem/2303/C)。

<a id="permutation-target-reachable-by-bilateral-neighbor-copy"></a>

## 隣接要素の相互コピーだけで順列から目標整数列への到達判定

置換Pと同長の整数列Aが与えられる。隣接する2要素のどちらかを他方へ上書きする操作を繰り返し、PをAにできるか判定する。

`permutation_can_generate_by_bilateral_neighbor_copy(p,a)`：可否。目標値は $0,\ldots,N-1$。重複可。

初期値は全て相異なるため、各値は常に一つの連続runに現れ、runの相対順は保たれる。消滅した値は復活しない。逆に不要runを隣へコピーして消し、残った隣接run境界を動かせば長さを任意の正の組へ調整できる。よって目標runラベルを縮約したものがPの部分列であることが必要十分。時間・空間 $O(N)$。 [CF 2197 B](https://codeforces.com/problemset/problem/2197/B)。

<a id="maximize-sort-window-length-by-partial-permutation-completion"></a>

## 一部分未知の置換を補い最短整列区間長を最大化

一部の位置が未知の置換Pを補完する。補完後、連続区間一つを昇順にソートするだけで全体を昇順化できる最短区間の長さを最大にする補完を求める。

`maximize_sort_window_by_completion(p)`：最適補完と最短整列区間 `window`。未知値は−1、既知値は重複不可。

非固定点すべてを含む最小連続区間が必要最短幅。未指定位置が2個以上なら任意に未使用値を割り当て、固定された箇所が複数ならその値を巡回交換、1個だけなら他の未指定位置と交換すれば全未指定位置を非固定にできる。1個だけの未指定は強制。時間・空間 $O(N)$。 [CF 2144 B](https://codeforces.com/problemset/problem/2144/B)。

<a id="minimum-deletion-before-descending-stalin-interval-sort"></a>

## 部分区間Stalinソートで降順化する事前最少削除

整数列から最少個の要素を先に削除する。以降は任意区間を左から見て、直前の残存値より小さい値を削除するStalinソートを反復し、全体を非増加列にしたい。

`minimum_deletion_before_descending_stalin(a)`：事前に削除する元添字列と最初の残存位置。空列可。

先頭はStalin操作で消せず、全体最大値も消せない。従って事前削除後の先頭が全体最大であることが必要。十分性は全体に1回適用すると先頭と同値の要素しか残らないことから従う。先頭候補iごとの費用はi＋右側の $A_j>A_i$ の個数。座標圧縮とFenwick木で右から判定。時間 $O(N\log N)$、空間 $O(N)$。 [CF 2027 B](https://codeforces.com/problemset/problem/2027/B)。

<a id="minimum-total-inversions-by-coupled-position-reordering"></a>

## 2置換の同時位置並べ替えで転倒数総和最小

2置換A,Bに対し、両列の同じ位置対を同時に任意回交換できる。2列の転倒数の和を最小にする共通位置順を求める。

`minimize_total_inversions_of_two_permutations(a,b)`：最小値 `inversions` と元位置の読む順 `source_order`。

任意の要素対についてA,Bの大小が逆なら必ず片側で1転倒、同方向なら両方で0転倒を達成可能。Aだけを昇順にする共通順序で全対の下界が同時に達成される。Bの転倒数はFenwick木で数える。時間 $O(N\log N)$、空間 $O(N)$。 [CF 1918 B](https://codeforces.com/problemset/problem/1918/B)。

<a id="queue-front-reinsert-by-backward-comparisons-sort"></a>

## 先頭要素を末尾に移して逆向き隣接交換する整列回数

整数列の先頭を末尾へ移し、その要素が直前の値以下である限り左へ隣接交換する操作を反復する。全体が非減少となるまでの最少回数を求める。

`queue_front_reinsert_sort_rounds(a)`：最少回数または nullopt（到達不能）。

最初の全体最小値の位置iに注目。前の要素は真に大きいため移送後にこの最小値を追い越せず、元の後続列の相対順も変わらない。i回で先頭に最小値が来ると操作は無変化。元の最小値以降の列が非減少なら、移送要素は整列済み部分へ挿入されi回で達成。そうでなければ不能。時間 $O(N)$、追加空間 $O(1)$。 [CF 1899 E](https://codeforces.com/problemset/problem/1899/E)。

<a id="minimum-batched-sorted-subsequence-move-to-end"></a>

## 固定K要素を抜き昇順末尾追加する最少整列回数

置換の任意のK個を抜き取り、そのK個を昇順にして列末尾へ追加する。恒等置換になるまでの最少操作列を求める。

`batched_sorted_move_to_end_plan(p,k)`：各操作で抜く値の昇順列。値は0始まり。出力配列数が最少手数。

操作されない要素は先頭に残り、元置換で1,…,tの順が保たれる最大tを越せないので下界は $\lceil(N-t)/K\rceil$。扱える個数がN以下なら残存接頭部より後ろの連続値をK個ずつ昇順に移送。Nを越す場合は最初の移送で低い余り集合に後で再移送する最大値側から補助値を加え、その後はK個ずつ。総出力長は高々2N。時間・空間 $O(N)$。 [CF 1768 B](https://codeforces.com/problemset/problem/1768/B)。
