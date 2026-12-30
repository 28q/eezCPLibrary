---
title: 目標条件を満たす並べ替えの構成と最適化
documentation_of: ../../daily/algorithm/ConstrainedArrangementGoals.hpp
---

名前空間 `eez::daily::arrangement`。位置は0始まり、区間は半開。

~~~cpp
#include "daily/algorithm/ConstrainedArrangementGoals.hpp"
#include <cassert>
using namespace eez::daily::arrangement;
int main() {
    auto a=permutation_with_interval_sum(5,1,3,7); assert(a && (*a)[1]+(*a)[2]==7);
    assert(count_all_winning_assignments({3,4},{1,2})==2);
}
~~~

<a id="alternate-parity-by-adjacent-swaps"></a>

## 隣接交換で偶奇が交互の列を作る

整数列の偶数・奇数が交互になるまでの最小隣接交換数を求める。

`minimum_adjacent_swaps_to_alternate_parity(a)`：最小費用と元IDの並び。無理なら nullopt。

先頭の偶奇を決めると各種類の目標位置が定まる。同種を交差させても利益がないので出現順に割り当てる。各操作は奇数を1位置だけ動かすため、奇数の変位絶対値の和が下界。安定に左へ引き出せば下界どおりにできる。[LC3587](https://leetcode.com/problems/minimum-adjacent-swaps-to-alternate-parity/)。時間・空間 $O(N)$。

<a id="permute-to-prescribed-interval-sum"></a>

## 指定区間の和がちょうど S になる置換

1,…,N を並べ替え、半開区間 [l,r) にちょうど指定した和を作る。

`permutation_with_interval_sum(n,l,r,s)`：可能なら実際の1始まりラベル列。空区間も可。

$K=r-l$ 個の最小集合 $1,\ldots,K$ から始め、最も大きい要素から $N-K$ ずつ予算分を増す。途中で止めても狭義増加は保たれるため、最小和から最大和の**全整数**が達成できる。残りを外側に入れる。[CF1512 E](https://codeforces.com/problemset/problem/1512/E)。時間・空間 $O(N)$。

<a id="rotation-costs-of-circular-seat-assignment"></a>

## 円環上の全要素の同時巡回シフト後の目標添字との距離和

各要素の目標添字に対し、全要素を同じ量だけ円環上で右巡回シフトした後の距離和を全シフト量について求める。

`circular_assignment_rotation_costs(target)`：各回転量の距離和。希望位置の重複可。

位置 $i$ の人の最適回転を $d_i=(t_i-i)\bmod N$ とする。回転 $r$ の費用は $r$ と各 $d_i$ の円周距離の和。各 $d_i$ を2周分に複製し、区間 $[r,r+N)$ を半周ずつに分けると、個数と添字和の累積和だけで求まる。[ABC268 E](https://atcoder.jp/contests/abc268/tasks/abc268_e) の総距離版。時間・空間 $O(N)$。

<a id="order-blocks-for-cross-pair-score"></a>

## 二つの値 L,R を持つ要素を並べ替えて Σ_{i<j} L[i]R[j] を最大化

各ブロックに2種類の非負量 L,R がある。i を j より前に置いた得点 L[i]R[j] の総和を最大化する。

`order_blocks_by_cross_score(a)`：得点が最大となるブロックID順。得点自体の桁あふれは起こさない。

隣の2ブロックを交換して変わるのはその対の寄与だけ。$L_iR_j>L_jR_i$ となる方を先にし、同率はID順。これは非負の比の順序で、両方0の中立ブロックは最後へ分ける。32ビットの入力同士の積を64ビットで正確に比較する。[ABC268 F](https://atcoder.jp/contests/abc268/tasks/abc268_f) は内部得点が順序と独立の場合。時間 $O(N\log N)$、空間 $O(N)$。

<a id="arrange-exact-interior-peak-valley-counts"></a>

## 山・谷の個数を指定して置換を作る

置換の内側の局所極大が A 個、局所極小が B 個になるように並べる。

`arrange_peak_valley_counts(n,a,b)`：可能なら0始まりの置換。端点は数えない。

隣接差の符号が変わる場所が極値であり、山と谷は交互になる。従って総数が内点数以下で差が高々1が必要。反転する符号を最初に並べ、残りを同じ符号にした後、降順 run を連続したラベルの逆順で実現するので十分でもある。[CF1608 B](https://codeforces.com/problemset/problem/1608/B)。時間・空間 $O(N)$。

<a id="take-suffix-blocks-for-largest-deck"></a>

## 接尾辞を順次削除して連結した列の辞書順最大化

置換の末尾から好きな長さの束を順序を変えず出力末尾に付ける。最終の辞書順を最大化する。

`lexicographically_largest_suffix_packets(p)`：最適手順を元列上の半開区間で返す。

最初に出したいのは残り最大のラベルであり、そこから残列の末尾までを1束で取るしかない。残った接頭辞へ繰り返す。ラベル降順と逆位置表で次の最大を1回ずつ検査する。[CF1492 B](https://codeforces.com/problemset/problem/1492/B)。時間・空間 $O(N)$。

<a id="forced-alternating-odd-even-sort-phases"></a>

## 奇偶の隣接比較を交互に同時実行する整列

各相で指定偶奇を左端とする全隣接対を比較し、逆転は必ず交換する。整列までの全ラウンドを求める。

`forced_odd_even_sort_rounds(a,first=0)`：各相の交換左端。待機相も空列として残る。

同じ相の対は互いに素なので順序に依存しない。毎回の比較を直接再生し、初めて整列した時点で止める。奇偶転置ソート網は $N$ 相で整列し（逆の相から開始しても左右対称、または高々1相の待機）、時間・出力込み空間 $O(N^2)$。比較同値は交換しない。[CF1561 A](https://codeforces.com/problemset/problem/1561/A)。

<a id="restore-unspecified-priority-queue-insertions"></a>

## 最小値取り出し記録に合う挿入値を復元

未記入の挿入と、値が指定された最小値取り出しの時系列から、空で始まり空で終わるキューへの挿入値を復元する。

`recover_priority_queue_insertions(events)`：適合する挿入値を時刻順に返す。重複可。

逆時間で未対応の削除をスタックに積み、挿入には最も近い未対応削除の値を割り当てる。実現解でその値が古い挿入に対応するなら、2つの挿入値を交換しても途中の強制最小値を変えない（先に出る値以下の要素だけが途中で出る）。事後に正方向の最小ヒープで検算する。[CF1435 D](https://codeforces.com/problemset/problem/1435/D)。時間 $O(N\log N)$、空間 $O(N)$。

<a id="count-reorders-winning-at-every-position"></a>

## A[P[i]]>B[i] を全位置で満たす順列数

列 A の要素IDを並べ替え、すべての i で A[order[i]]>B[i] となる置換を数える。

`count_all_winning_assignments(a,b,mod)`：IDを区別した総数を任意の正32ビット法で返す。

大きい閾値の位置から割り当てる。過去に使った値はすべて現在の閾値を超えるので、「今の閾値より大きい総数 − 既使用数」が選択肢。選ぶIDにかかわらず残りの選択肢数は等しく、各段の個数を掛ける。[CF1827 A](https://codeforces.com/problemset/problem/1827/A)。時間 $O(N\log N)$、空間 $O(N)$。

<a id="arrange-avoiding-intermediate-averages"></a>

## 両端の平均値がその間に現れない置換

任意の i<k<j について 2P[k]≠P[i]+P[j] となる 0,…,N−1 の一列を構成する。

`nonaveraging_permutation(n)`：条件を同時に満たす置換。

偶数を全て先、奇数を全て後ろにまとめる。両端の偶奇が異なれば平均は整数でない。同じ偶奇なら間の要素もそのブロックに属するので、要素を2で割った小さい問題に帰着する。公差・開始値を持つ再帰で直接出力し、各節点を一度だけ処理する。[LC932](https://leetcode.com/problems/beautiful-array/)。時間 $O(N)$、出力を除く追加空間 $O(\log N)$。
