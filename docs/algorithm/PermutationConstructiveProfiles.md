---
title: 局所条件・辞書順・LIS/LDS による順列構成
documentation_of: ../../daily/algorithm/PermutationConstructiveProfiles.hpp
---

名前空間 `eez::daily::arrangement`。添字・置換の値は $0$ 始まり（$0,\ldots,N-1$）。公式問題が1始まりなら値・添字を変換する。区間は半開区間。固定の操作条件ごとに別のAPIを提供する。欲しい問題を以下から選ぶ。

~~~cpp
#include "daily/algorithm/PermutationConstructiveProfiles.hpp"
#include <cassert>
using namespace eez::daily::arrangement;
int main() {
    assert(permutation_from_smaller_predecessor_sums({0,0,1})==std::vector<int>({2,0,1}));
    assert(maximum_endpoint_difference_after_rotation({3,1,2}).difference==2);
    assert(maximize_gap_lis_permutation(5,2).front()==2);
}
~~~

<a id="restore-from-smaller-predecessor-value-sums"></a>

## 小さい先行値の総和から置換を復元

置換 P の各位置 i に対し、先行する値のうち P[i] より小さい値の1始まり値の総和が与えられる。符合する置換を求める。

`permutation_from_smaller_predecessor_sums(s)`：0始まり置換の一意の解、または nullopt。

右から P を確定する。未使用値の1始まり数値をFenwick木に持つと、その値より小さい未使用値の和は与えられた位置の総和そのもの。累積和が指定値を厳密に超える最初の使用可能値を選び、直前の和が正確に一致するか確認する。時間 $O(N\log N)$、空間 $O(N)$。 [CF1208 D](https://codeforces.com/problemset/problem/1208/D)。

<a id="minimum-two-row-adjacent-swaps-for-lex-comparison"></a>

## 互いに交差しない値集合の2列を隣接交換で辞書順比較

長さが等しく値集合が交差しない2列 A,B が与えられる。各列を独立に隣接交換し、A を B より辞書順で厳密に小さくする最小手数を求める。

`minimum_two_row_adjacent_swaps_for_lex_order(a,b)`：最小手数 count、各列で先頭へ移す元位置 first_index,second_index、実現不能なら nullopt。

どの位置同士も値が等しくならないので先頭の比較だけで決まる。元位置 i,j の値を先頭へ移す費用は i+j 以上で、直接左に引くことで達成する。B 側を値順にソートして、自分より大きい値の元位置最小をsuffix最小で照会する。時間 $O(N\log N)$、空間 $O(N)$。 [CF1573 B](https://codeforces.com/problemset/problem/1573/B)。

<a id="maximize-directed-gcd-pair-score"></a>

## gcd(A[i],2A[j])>1 となる i<j の個数を最大化する並べ替え

正整数列を自由に並べ替える。i<j について gcd(A[i],2A[j])>1 が成立する組数を最大化する。

`maximum_directed_gcd_pair_reorder(a,quadratic_limit=10000)`：最大組数 score と実現する列 values。既定 N≤10000。

偶数が前なら後ろの値に関係なく成立。両方奇数なら条件は通常のgcdに還元され順序に依存しない。奇数と偶数の対は常に偶数を先に置けば成立するため、偶数全体を前へ送ると同時に全対の上界を達成する。構成は安定分割、組数は全対を数える。時間 $O(N^2\log V)$（V は最大値）、空間 $O(N)$。[CF1535 B](https://codeforces.com/problemset/problem/1535/B)。

<a id="inverse-compose-permutation-recurrence"></a>

## 逆写像を含む二段階置換漸化式の第K項

初項 P,Q の2置換が与えられ、次項を A[t+2]=A[t+1]∘A[t]^{-1} とする。正整数 K 番目の置換を求める。

`inverse_compose_recurrence(p,q,k)`：0始まり置換。K は64ビット、合成は右写像を先に適用。

最初の6項を直接展開し、$C=QP^{-1}Q^{-1}P$ と置くと $A_7=CA_1C^{-1}$、$A_8=CA_2C^{-1}$ となる。漸化式は共役で不変なので $A_{6m+r}=C^mA_rC^{-m}$。置換のべきはサイクル内で指数の剰余だけ回せばよい。時間・空間 $O(N)$（64ビット K）。 [AGC031 D](https://atcoder.jp/contests/agc031/tasks/agc031_d)。

<a id="maximize-lis-of-gaps-with-fixed-first"></a>

## 先頭指定置換の隣接絶対差LIS最大構成

N と先頭の値 X が与えられる。P[0]=X を満たす N 項の置換に対し、隣接値の絶対差列の狭義LIS長を最大にする置換を構成する。

`maximize_gap_lis_permutation(n,first)`：最適な0始まり置換の一例。

LIS長 N−1 を実現するには差が $1,2,\ldots,N-1$ の順である必要がある。末尾から差 N−1,N−2,… を辿ると両端極値を交互に取る以外にないため、この2パターンの先頭だけが実現可能。他の先頭なら X を先に固定し、残りの値を両端から交互に取って逆順に置く。残り同士の差は区間が毎回広がるため狭義増加し、N−2 の上界を達成する。時間・空間 $O(N)$。[ARC140 C](https://atcoder.jp/contests/arc140/tasks/arc140_c)。

<a id="probability-sort-success-by-random-prefix-operations"></a>

## 確率付き接頭辞ソートの整列成功確率

置換 P と、各時点で指定長の接頭辞を独立な確率で昇順ソートする操作の列が与えられる。最終的に全列が昇順となる確率を求める。

`probability_sorted_after_prefix_sorts(p,steps)`：long double の確率。各長さ0〜N、各確率0〜1。

最後の不一致位置を含む接頭辞のソートが一度でも成功すれば全列が整列する。それより短いソートでは最後の不一致位置自体が変わらない。従って対象となる独立事象の和事象確率を $s\gets s+(1-s)p$ で更新すればよい。初期から整列なら1。時間 $O(N+Q)$、空間 $O(N)$（置換検査）。[CF1461 C](https://codeforces.com/problemset/problem/1461/C)。

<a id="maximum-endpoint-difference-after-one-segment-rotation"></a>

## 1区間の循環シフトで両端差最大

非空整数列に対し、連続区間を1つ選んで任意量循環シフトする操作を1回だけ行う。末尾値−先頭値を最大化する。

`maximum_endpoint_difference_after_rotation(a)`：最大64ビット差 difference、区間 interval、左回転量 left_shift（0も可、正の倍数回転と等価）。

区間が両端どちらにも触れなければ得点不変。接頭辞だけなら新しい先頭候補、接尾辞だけなら新しい末尾候補を全て検査できる。全体回転では元円環上で前後に並ぶ2値が新たな末尾・先頭の組。これらを全走査し最善の合法回転を記録する。時間 $O(N)$、補助空間 $O(1)$。[CF1726 A](https://codeforces.com/problemset/problem/1726/A)。

<a id="maximize-balanced-lis-lds-reordering"></a>

## LISとLDSの小さい方を並べ替えで最大化

重複可能整数列を任意に並べ替え、狭義LISと狭義LDSの長さのうち小さい方を最大化する。

`maximum_balanced_lis_lds_reorder(a)`：最大スコア score とそれを実現する並び values。

2本の狭義増加・減少部分列は位置の共通部分を高々1個しか持たず、各値をそれぞれ高々1回しか使えない。よって各値の出現を2個で切り詰めた総数に1を足した半分が上界。重複値は双方へ1個、単独値は同数ずつ分配し、単独値が奇数個なら余り1値を共有点にする。それぞれの共有点より前後に置くべき部分を組み合わせれば両単調列を保てる。残る余剰出現も追加でき、上界を達成。時間 $O(N\log N)$、空間 $O(N)$。[CF1682 C](https://codeforces.com/problemset/problem/1682/C)。

<a id="restore-circular-prefix-record-counts"></a>

## 巡回シフトごとの接頭辞最大値更新回数から順列を復元

0,…,N−1 回右循環させたそれぞれの接頭辞最大値更新数が与えられる。全更新数を実現する置換を求める。

`permutation_from_cyclic_record_counts(records)`：0始まり置換の構成例または nullopt。

最大値を先頭にする回転だけが記録数1。そこから元列を左へ1項ずつ眺め、次の先頭が加わると先頭からの記録最大列の小さい側がいくつか消え、新項が1個入る。従って連続する記録数は1を超えて増加できない。指定された個数になるよう単調スタックをpopし、新項を消えた項の親かつ残った先頭の子とした最大Cartesian木を構築する。親を子より大きくラベル付けすれば全指定を満たす。時間・空間 $O(N)$。[CF1658 C](https://codeforces.com/problemset/problem/1658/C)。

<a id="restore-path-from-unordered-adjacent-pairs"></a>

## 順不同の隣接2項情報から列を復元

相異なる値からなる列について、すべての隣接2値を順不同のペア集合として与える。これを満たす列の順序を求める。

`restore_distinct_path_from_adjacent_pairs(pairs)`：向きを除いて一意な復元列または nullopt。辺が0個なら空列を返す（単項のラベルは観測不能）。

ペアを無向辺とすれば、各ラベルは頂点、元列は単純なパスになる。自己ループ・重複辺・次数3以上を拒否し、端点2個のうち一方から前頂点でない隣接先を辿る。全頂点に到達したか検査する。時間 $O(N\log N)$、空間 $O(N)$。[LC1743](https://leetcode.com/problems/restore-the-array-from-adjacent-pairs/)。
