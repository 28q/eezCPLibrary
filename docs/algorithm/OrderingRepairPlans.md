---
title: 固定点を含む列の修復と置換制約の分解
documentation_of: ../../daily/algorithm/OrderingRepairPlans.hpp
---

名前空間 `eez::daily::arrangement`。区間は半開、添字は0始まり。値の上限を必要とする API は該当節に明記する。

~~~cpp
#include "daily/algorithm/OrderingRepairPlans.hpp"
#include <cassert>
using namespace eez::daily::arrangement;
int main() {
    assert(count_exact_preserved_adjacencies(3,2)==1);
    assert(decompose_into_pointwise_max_permutations({1,1,2}));
}
~~~

<a id="strict-order-replacements-with-fixed-positions"></a>

## 固定位置を保って整数列を狭義増加に直す

固定位置以外を任意の整数に置き換えられる。元の列を狭義増加にする最小変更個数を求める。

`strict_replacements_with_anchors(a,fixed)`：不可能なら nullopt。変更後の値域は数学的な整数全体。

$B_i=A_i-i$ に変換すると、残す項の値が非減少であれば、隙間を整数で埋められる。固定点が逆転すれば不可能。固定点で挟んだ各区間で、両端の範囲にある $B_i$ の最長非減少部分列を残す。値バンクからしか取れない置き換えではない。[CF1437 E](https://codeforces.com/problemset/problem/1437/E)。時間 $O(N\log N)$、空間 $O(N)$。

<a id="reverse-one-interval-for-maximum-dot-product"></a>

## 1区間反転後の内積を最大化

等長の2列に対し、片方の高々1つの区間を反転した後の内積を最大化する。

`maximize_dot_after_reversal(a,b)`：最適な内積と半開区間。無操作は空区間。

奇・偶の中心から区間を広げる。両端 $l,r$ を追加したときの増分は $(A_r-A_l)(B_l-B_r)$ で、各区間を定数時間で評価できる。$N\le6000$、入力各項の絶対値は $10^6$ 以下を検査し、全積・内積を64ビット符号付きで正確に表す。[CF1519 D](https://codeforces.com/problemset/problem/1519/D)。時間 $O(N^2)$、追加空間 $O(1)$。

<a id="assign-directed-values-to-permutation-slots"></a>

## 各項を片側にだけ動かして置換へ割り当てる

各要素を減らすだけ、または増やすだけに許したとき、全体を1,…,Nの置換にできるか求める。

`one_sided_permutation_slots(a,may_decrease)`：可否と元位置ごとの割当値。元の値は任意の int。

減少のみの要素が大きい目標を、増加のみの要素が小さい目標を受け取っていれば、両者を入れ替えても制約を壊さない。従って小さい目標を前者が一括で取ってよい。各集合内の目標も元値の昇順に割り当てられるので、構成結果の境界を調べれば必要十分。[CF1607 D](https://codeforces.com/problemset/problem/1607/D)。時間 $O(N\log N)$、空間 $O(N)$。

<a id="all-shortest-contiguous-erasures-for-sorting"></a>

## 1区間を消して非減少にする最短区間を列挙

重複可の列に対し、ある区間を除くと残りが非減少になる最短区間をすべて求める。

`shortest_erasures_for_sorted_remainder(a)`：最短の半開区間列。既に整列済みなら代表 [0,0) のみ。

残す形は非減少な接頭辞・接尾辞の連結だけ。接頭辞を徐々に長くすると、末尾と矛盾しない最小の接尾辞開始位置は左に戻らない。2ポインタで各左端の最短削除を調べ、全体最短のみ残す。[LC1574](https://leetcode.com/problems/shortest-subarray-to-be-removed-to-make-array-sorted/)。時間 $O(N)$、出力を除く空間 $O(1)$。

<a id="maximize-satisfied-gift-wishes-without-self"></a>

## 固定点を禁止した順列で指定写像との一致数を最大化

各添字 i の希望値 A[i] に対し、P[i]≠i の順列 P を割り当て、P[i]=A[i] となる添字数を最大化する。

`maximize_receiving_preferences(wish)`：達成人数と実際の完全順列。自分希望・重複希望も許す。

希望を満たせる異なる宛先ごとに1人を採用する。余った送り手・受け手が2人以上なら、それぞれをID順に並べ、自己一致を起こさない巡回シフトを取る。集合が違えば禁止シフト数は人数未満、同じなら0以外のシフトが使える。最後1人が自己一致なら、その人の希望を取った人と交換して得点を保つ。希望も自分なら他の採用1件を譲る必要があり、その1件だけを犠牲にする。[CF1530 D](https://codeforces.com/problemset/problem/1530/D)。時間・空間 $O(N)$。

<a id="count-exact-preserved-successions"></a>

## P[i+1]=P[i]+1 となる箇所がちょうど K 個の順列数

0,…,N−1 を並べ替え、x の直後が x+1 になる x の個数がちょうど K となる置換を数える。

`count_exact_preserved_adjacencies(n,k)`：1,000,000,007 を法とする総数。逆向き隣接は数えない。

$j$ 本の隣接を必須とすると、連続した必須辺は1ブロックに縮まり並べ方は $(N-j)!$。必須辺の選択後、二項反転により $\sum_{j=K}^{N-1}(-1)^{j-K}\binom{j}{K}\binom{N-1}{j}(N-j)!$。時間・空間 $O(N)$（法は固定）。空置換は $K=0$ に1通り。

<a id="initial-credit-of-each-cyclic-event-order"></a>

## 円環上の各始点で全接頭辞和を非負にする最小初期値

符号付き整数列を任意の始点から一周読み込む。各始点で途中の累積和が負にならない最小の非負初期値を求める。

`starting_credit_for_all_rotations(delta)`：全開始位置の必要残高。0の位置は手持ちなしで完走可能。

列を2周に展開して累積和 $S$ を作る。開始 $i$ の不足分は $\max(0,S_i-\min_{i<j\le i+N}S_j)$。長さ $N$ の窓の最小値を単調両端キューで保つ。各添字は1回ずつ入出するため時間・空間 $O(N)$。

<a id="count-preimages-of-optimal-single-reversal"></a>

## 辞書順最小の1反転で指定置換になる元列を数える

元置換で辞書順最小となる1区間反転を選んだ結果が P になるような元置換を数える。

`count_preimages_of_best_reversal(p)`：法を取らない正確な64ビット総数。空列は恒等1通りとする。

整列済みでなければ最初の不一致位置 $i$ にラベル $i$ を持ってくる反転が唯一最良。逆に目標の固定接頭辞の位置 $i$ と任意の右端 $r>i$ を反転すると、最良1手で元に戻る異なる前状態になる。恒等置換自身も一度だけ足す。従って固定接頭辞を走査するだけでよい。[ARC219 B 解説](https://atcoder.jp/contests/arc219/editorial/20148)。時間 $O(N)$、置換検査込み空間 $O(N)$。

<a id="decompose-pointwise-maximum-of-permutations"></a>

## 指定列を2置換の位置ごとの最大値に分解

整数列 A について、max(P[i],Q[i])=A[i] を満たす2つの0始まり置換を求める。

`decompose_into_pointwise_max_permutations(a)`：P,Q の1組。存在しなければ nullopt。

同値の出現は2個まで。1つ目では上の行、2つ目では下の行へその値を確定する。1回だけの値はどちらに置いても、2行に共通して残る欠番と組み合わせる条件は変わらない。各行の空位置には元値以下の未使用値が必要。上限の小さい位置から処理し、上限以下の最大未使用値を割り当てる（可行割当からの交換で貪欲を維持できる）。[CF1768 C](https://codeforces.com/problemset/problem/1768/C)。時間 $O(N\log N)$、空間 $O(N)$。
