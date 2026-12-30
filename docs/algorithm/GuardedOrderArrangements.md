---
title: GCD・素数長・偶奇条件付き交換による整列
documentation_of: ../../daily/algorithm/GuardedOrderArrangements.hpp
---

名前空間は `eez::daily::arrangement`。添字は0始まり。特記しない列の値は負数・重複も可。

~~~cpp
#include "daily/algorithm/GuardedOrderArrangements.hpp"
#include <cassert>
using namespace eez::daily::arrangement;
int main() {
    assert(permute_even_sum_triples({1,2,3},{3,1,2}));
    assert(position_cost_avoid_equal({2,2,2,1,3},{1,2,2,3,3})==10);
}
~~~

<a id="permute-even-sum-triples"></a>

## 和が偶数の連続3項だけを並べ替える

整数列 P,Q に対し、和が偶数の連続3項を任意順に並べ替える操作で一致するか判定する。

`permute_even_sum_triples(p,q)`：必要十分な到達判定。

奇数2個・偶数1個の窓がなければ奇数は固定。偶数 run は長さ3以上だけ内部順を自由にできる。窓があれば2奇数を並べて偶数を運搬し、奇数を片側へ寄せられる。この偶数を仲介に奇数同士を隣接交換できる。残る偶数は3個以上なら自由、2個なら相対順が固定。両入力で窓の有無・対応する正規形を比較する。[ARC155 C 解説](https://atcoder.jp/contests/arc155/editorial/5649)。時間 $O(N\log N)$、空間 $O(N)$。

<a id="swap-equal-prefix-and-suffix"></a>

## 同長の先頭ブロックと末尾ブロックを交換

長さ K を毎回選び、重ならない先頭・末尾 K 項の順序を保って交換する。2列を一致させられるか求める。

`swap_equal_ends(p,q)`：重複可の到達判定。

鏡位置の対は順序なしの対として保存され、奇数長の中央も固定。各対を外から1枚の向き付きカードと見れば、操作は先頭 $K$ 枚を逆順にして全向きを反転する。先頭長1で向きを変え、長い接頭辞の反転でカードを運べるので任意の並べ替え・向きに到達可能。[CF1365F](https://codeforces.com/problemset/problem/1365/F)。時間 $O(N\log N)$、空間 $O(N)$。

<a id="swap-pair-with-gcd-equal-global-min"></a>

## gcd(A[i],A[j])=min(A) のときに限る交換の到達判定

正整数列の2項の最大公約数が列全体の最小値なら交換できる。目標列への到達可否を求める。

`swap_when_gcd_is_minimum(p,q)`：整列目標に限らない判定。

最小値 $m$ の倍数でない項は動けない。倍数の項は、値 $m$ をもつ要素を仲介すれば任意に入れ替えられる。固定位置と全要素の多重集合の一致が必要十分。[CF1401C](https://codeforces.com/problemset/problem/1401/C)。時間 $O(N\log N)$、空間 $O(N)$。

<a id="sort-with-prime-interval-lengths"></a>

## j−i+1 が素数の添字対の交換による置換整列

置換に対し、j−i+1 が素数の位置 i,j の交換だけで整列する。

`sort_with_prime_lengths(p)`：実行可能な交換列。最短・5N 回以下を約束するAPIではない。

ラベルを小さい順に確定する。距離 $d$ を縮めるとき $d+1$ 以下最大の素数 $p$ を選ぶと、$p-1$ 位置だけ左へ進んで確定済み区間に入らない。ベルトランの仮説より残距離は概ね半分以下で、各ラベルにつき $O(\log N)$ 回で足りる。篩と最大素数の前計算込み時間 $O(N\log N)$、補助空間 $O(N)$（返す交換列は別）。[CF432C](https://codeforces.com/problemset/problem/432/C)の固定操作。

<a id="minimum-column-flips-into-two-permutations"></a>

## 上下を交換して各行に全種類を1つずつ配置

2行のラベル列に対し、列の上下交換で各行を同一集合の置換にする。交換列数を最小化する。

`flip_into_two_permutations(a,b)`：最小個数の列ID。任意の整数ラベルに対応。

どのラベルも全体に2個必要。二つの出現の最終行が異なるという条件は、その列の採否の等値または不等値になる。連結成分を2色塗りし、矛盾がなければ採否を成分ごとに反転できるので小さい側を取る。同じ列の同じ値も処理する。[CF1385G](https://codeforces.com/problemset/problem/1385/G)。時間 $O(N\log N)$、空間 $O(N)$。

<a id="choose-swap-minimizing-inversion-count"></a>

## ちょうど1交換後の転倒数を最小化する

重複可の整数列に対し、相異なる2位置をちょうど1度交換して転倒数を最小化する。

`best_inversion_swap(a)`：転倒数の最小変化量・最適組数・一例。2位置がなければ nullopt。

区間端 $x>y$ を交換すると転倒数は $1+2s+e$ 減る。$s$ は中間の項で厳密に両端の間にある数、$e$ はどちらかの端と等しい中間項数。向きが逆なら同量増加し、同値なら変化しない。左端ごとに右端を進め、中間値の Fenwick 木で集計。等しい値の別位置も別の組に数える。[CF362 C](https://codeforces.com/problemset/problem/362/C) の重複可版。時間 $O(N^2\log N)$、空間 $O(N)$。

<a id="avoid-all-equalities-with-index-price"></a>

## i+j を費用とする交換で全位置を不一致にする最小費用

列 A の位置 i,j を費用 i+j で交換し、すべての位置で A と禁止列 B が異なる最小費用を求める。

`position_cost_avoid_equal(a,b)`：最小費用。存在しない場合は nullopt。

一致位置は必ず一度動かす。各ラベルの頻度が一致数の半分以下なら異種を対にでき、奇数個の余りは費用0の添字を仲介して総額を維持する。過半数値 $v$ のある場合、他の一致位置をすべて使っても残る $2f-M$ 個に対し、$A_i,B_i$ ともに $v$ でない一致済みでない位置が必要。添字が小さい順に補えば下界を達成する。[LC2499](https://leetcode.com/problems/minimum-total-cost-to-make-arrays-unequal/)。時間 $O(N\log N)$、空間 $O(N)$。

<a id="nearest-permutation-with-one-swap"></a>

## ちょうど1交換で得られる直前・直後の列

重複可の列に対し、1交換で厳密に小さくなる最大の列、または厳密に大きくなる最小の列を求める。

`nearest_by_one_swap(a,smaller=true)`：最適な交換位置。元列と等しい結果は含めない。

減少させる場合、右から最初の下降位置が最優先で維持できる接頭辞を決める。そこより右は非減少なので、元値未満で最大の値を選ぶ。同値が複数なら最左出現と交換し、大きな値をできるだけ左に残す。増加方向は不等号を反転。[LC1053](https://leetcode.com/problems/previous-permutation-with-one-swap/)。時間 $O(N)$、追加空間 $O(1)$。

<a id="reconstruct-timeline-indexed-insertions"></a>

## 時系列で指定される位置挿入をまとめて復元

空列から時刻 t ごとに値を現在の at[t] 番に挿した最終列を求める。

`reconstruct_indexed_insertions(value,at)`：重複可能な完成列。不正な挿入位置は例外。

逆時間では未確定位置が当時の列に対応し、当時の添字は空き位置中の順位である。高い時刻から順位木で空きを消せば、各要素の最終位置を一度だけ決められる。[LC1389](https://leetcode.com/problems/create-target-array-in-the-given-order/)。時間 $O(N\log N)$、空間 $O(N)$。

<a id="reconstruct-queue-by-taller-predecessors"></a>

## 各要素以上の先行要素数から順序を復元

各要素の値と、自身の値以上の先行要素数が与えられる。全条件を満たす並べ替えを求める。

`queue_from_taller_counts(height,before)`：IDを並べた適合順序。矛盾すれば nullopt。

低い人から置けば、未確定位置が自分以上の人の位置になる。同身長内では前方人数が多い人を先に置き、その空きを削除する。これで同身長の既配置者はすべて右におり順位に干渉しない。同じ高さ・人数の重複は実現できない。[LC406](https://leetcode.com/problems/queue-reconstruction-by-height/)。時間 $O(N\log N)$、空間 $O(N)$。
