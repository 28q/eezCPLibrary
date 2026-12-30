---
title: 順列の逆構成・合意順位・距離制約
documentation_of: ../../daily/algorithm/PermutationConstructionPuzzles.hpp
---

名前空間 `eez::daily::arrangement`。問題ごとに使う操作を固定しており、任意操作の探索器ではない。添字は0始まり。

~~~cpp
#include "daily/algorithm/PermutationConstructionPuzzles.hpp"
#include <cassert>
using namespace eez::daily::arrangement;
int main() {
    assert(stack_sort_preimages({0,1,2})==5);
    assert(count_divisible_position_permutations(3)==3);
}
~~~

<a id="count-west-stack-sort-preimages"></a>

## 指定出力を持つ単一スタックの強制整列の元順列数

左から読み、トップが次値より小さい間に必ず取り出してから挿入する。最後にすべて取り出した出力 Q を生む置換を数える。

`stack_sort_preimages(q,mod,limit)`：指定の正32ビット法での総数。任意時刻に取り出せる鉄道スタックとは別。

元順列を最大値 $m$ の左右 $L,R$ で分けると出力は $s(L),s(R),m$。したがって出力区間の最後が最大でない場合は0、そうでなければ左・右の分割点ごとに各逆像数の積を足す。区間に現れるラベルはすべて異なるため、各分割を重複なく数える。時間 $O(N^3)$、空間 $O(N^2)$。既定上限320を超えると `length_error`。空出力の元は空置換1通り。

<a id="count-orders-preserving-insertion-bst"></a>

## 同じ二分探索木を作る挿入順を数える

相異なるラベルを順に通常の二分探索木に挿入する。元と同じラベル付き木を作る全挿入順を数える。

`same_bst_insertion_orders(p)`：元順も含む総数を 1,000,000,007 で割った余り。

新しいキーの親は既挿入の直前・直後キーのうち後から挿された方。逆挿入順で部分木サイズを集計する。左右部分木の挿入順は独立、子孫は親より後なので、二項係数で混ぜる再帰から総数は $N!/\prod_v s_v$（$s_v$ は部分木サイズ）。$N\le10^8$ のため分母は法の倍数でない。[LC1569](https://leetcode.com/problems/number-of-ways-to-reorder-array-to-get-same-bst/) の別の並べ方だけなら答えから1を引く。時間 $O(N\log N)$、空間 $O(N)$。

<a id="realize-partial-next-greater-indices"></a>

## 右側の最初の大きい位置を実現する置換

各位置について、右側で初めて自身より大きくなる位置を一部または全部指定する。条件を満たす置換を構成する。

`realize_next_greater_positions(next)`：1例または nullopt。N は該当なし、−1は指定なし。

指定先 $j$ が実在すれば $P_j>P_i$。間の全位置には $P_i>P_k$ が必要かつ十分。「区間の全てより大きい」を区間木の被覆ノードへの辺にまとめ、木は親から子へ向ける。大小の制約が閉路を持たなければトポロジカル順に葉へ大きいラベルから置ける。[CF1158 C](https://codeforces.com/problemset/problem/1158/C)。時間・空間 $O(N\log N)$。

<a id="greatest-distanced-double-occurrences"></a>

## 各ラベルの2出現をちょうど指定距離に置く

1は1個、2,…,N は2個ずつ置き、値 k の2出現の位置差が k となる辞書順最大列を求める。

`greatest_distanced_sequence(n,budget=10000000)`：最大列または訪問上限。上限を「不可能」としない。

最初の空き位置へ、大きい未使用値から2枠同時（1のみ単独）に置く。任意の解のその位置はこの選択肢のどれかに一意に属するため、最初の完解が辞書順最大。状態数 $S$、時間 $O(NS)$、空間 $O(N)$。$1\le N\le20$、訪問予算に達した時は `limit` を返し、枝を尽くした時だけ `impossible`。[LC1718](https://leetcode.com/problems/construct-the-lexicographically-largest-valid-sequence/)。

<a id="count-divisibility-position-arrangements"></a>

## 各 i で i|P[i] または P[i]|i を満たす順列数

1,…,N の置換のうち、各位置 i の値が i の約数または倍数になるものを数える。

`count_divisible_position_permutations(n)`：N≤20 の範囲で正確な64ビット総数。

使用済みラベル集合 $S$ だけで次の位置 $\lvert S\rvert+1$ が決まる。事前に位置ごとの許可ラベルをビット集合にし、未使用かつ許された各値を追加して数を足す。$20!$ が64ビットに収まるため中間・答えとも正確。[LC526](https://leetcode.com/problems/beautiful-arrangement/)。時間 $O(N2^N)$、空間 $O(2^N)$。

<a id="prescribe-number-of-neighbor-gaps"></a>

## 隣接差の種類数をちょうど K にする置換

0,…,N−1 の置換に対し、隣り合う値の絶対差がちょうど K 種類になる1例を求める。

`permutation_with_k_neighbor_distances(n,k)`：可否とその置換。空列・1項では K=0 のみ。

$N\ge2$ の必要条件は $1\le K<N$。先頭に小さい値を昇順で置き、残り $K+1$ 項は最小・最大を交互に取る。後者で差 $K,K-1,\ldots,1$ が現れ、前との接続も差1なので十分。[LC667](https://leetcode.com/problems/beautiful-arrangement-ii/)。時間・出力込み空間 $O(N)$。

<a id="complete-chords-for-maximum-crossings"></a>

## 円周上の未割当点を組にして交差を最大化

円周上の2N個の端点に既存の互いに素なペアがある。残りをペアにして、円内の交差数を最大化する。

`maximize_completed_chord_crossings(n,fixed)`：新規ペアと最大交差数。端点の重複は例外。

残る $2M$ 点を円周順に並べ、$i$ と $i+M$ を結ぶ。全新規弦は相互に交差する。既存弦の片側に未割当点が $t$ 個なら交差可能数は高々 $\min(t,2M-t)$。少ない側は半周以下の連続位置なので各点の相方は別側にあり、この上限も全既存弦で同時達成。交差数は開いている弦の左端を Fenwick 木で数える。[CF1552 C](https://codeforces.com/problemset/problem/1552/C)。時間 $O(N\log N)$、空間 $O(N)$。

<a id="minimize-total-adjacent-distance-to-rankings"></a>

## 複数順位への隣接交換距離和を最小化

同じラベルの複数の順位表に対し、各表からの最小隣接交換数の和が最小となる1本の順位を作る。

`minimum_total_adjacent_consensus(n,ballots)`：最小距離和と1つの最適合意順位。N≤20。

順位表の各2ラベルの相対順を数える。合意順序と逆になる全対の総数が隣接交換距離和である。部分集合 DP で末尾に $x$ を選べば、先行集合 $S$ への追加費用は各表で $x$ が $S$ のラベルより先だった回数の和。候補の最小を取り、最後の追加ラベルから復元する。票数 $B$、時間 $O(BN^2+N^2 2^N)$、空間 $O(N^2+2^N)$。

<a id="alternate-extrema-to-ends-by-adjacent-swaps"></a>

## 未固定列の最小・最大を交互に両端へ送る

置換 P から、未固定部分の最小値を左端、最大値を右端へ交互に隣接交換で送って固定する。各段階の交換数を求める。

`alternating_extrema_adjacent_plan(p,minimum_first=true)`：各段階の値・元位置・方向・最小交換数と合計。最大から始める指定も可。

未固定の他要素の相対順は変わらない。最小を左へ送るときは残る先行要素すべてとちょうど1回ずつ交換する必要があり、最大を右へ送るときは後続要素について同様。元位置ごとの生存数を Fenwick 木で管理し、順位を数えてからその位置を消す。手順は各段階の隣接交換の向きと回数に圧縮できる。[Kattis Turbo](https://open.kattis.com/problems/turbo) は最小から開始する。時間 $O(N\log N)$、空間 $O(N)$。
