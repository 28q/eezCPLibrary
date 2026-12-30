---
title: 接頭辞制約付き順列の個数・転倒数集計
documentation_of: ../../daily/algorithm/PermutationConstraintCounting.hpp
---

名前空間 `eez::daily::arrangement`。添字・置換の値は $0$ 始まり（$0,\ldots,N-1$）。公式問題が1始まりなら値・添字を変換する。区間は半開区間。固定の操作条件ごとに別のAPIを提供する。欲しい問題を以下から選ぶ。

~~~cpp
#include "daily/algorithm/PermutationConstraintCounting.hpp"
#include <cassert>
using namespace eez::daily::arrangement;
int main() {
    assert(count_prefix_threshold_permutations(3,{ {2,2,1,1} })==4);
}
~~~

<a id="count-permutations-with-prefix-threshold-bounds"></a>

## 接頭辞の閾値未満の個数制約を満たす置換数

N、各制約 (接頭辞長 L, 閾値 X, 下界 A, 上界 B) が与えられる。長さ L の接頭辞に X 未満の値を A 個以上 B 個以下含む置換の個数を求める。

`count_prefix_threshold_permutations(n,bounds,mod=998244353)`：正の法 mod での個数、または count_prefix_threshold_permutations_exact(n,bounds) による64ビット厳密個数。N≤20。制約の below は未満の閾値。

使った値集合 $S$ によるDP。接頭辞長は $|S|$、閾値条件は $|S\cap [0,X)|$ だけで判定でき、許可された状態から未使用値を追加する。上限だけの制約は下限0とすればよい。時間 $O((N+Q)2^N)$、空間 $O(2^N+Q)$。 [ABC199 E](https://atcoder.jp/contests/abc199/tasks/abc199_e)。

<a id="count-permutations-with-contiguous-smallest-flags"></a>

## 小さい K 個の値の位置が連続かを全 K で指定した順列数

長さ N の0/1フラグ F が与えられる。全 K=1,…,N について、小さい方から K 個の値の位置が連続することと F[K−1]=1 が同値になる置換数を求める。

`count_contiguous_smallest_flags(flags,mod=998244353,quadratic_limit=10000)`：正の法 mod での厳密個数。既定 N≤10000。

連続することが指定されたサイズ間の差を $d$ とする。前の連続区間を1要素に縮約すると $d+1$ 要素を並べる問題になる。中間で最小値集合が初めて連続する差を $j$ とすると、再び縮約できるので $(d+1)!=g_d+\sum_{j=1}^{d-1}g_j(d-j+1)!$。中間連続のない個数 $g_d$ を求め、全指定サイズ間の積を取る。最大差 $D$ に対し時間 $O(N+D^2)$、空間 $O(N+D)$。[ABC468 G](https://atcoder.jp/contests/abc468/tasks/abc468_g)。

<a id="count-partial-permutations-with-bounded-displacement"></a>

## |P[i]−i| の上限を満たす部分順列の補完数

未定値 −1 を含む長さ N の列 P と非負整数 D が与えられる。既知値を変えず、全位置 i の値と添字の距離を D 以下にする置換補完の個数を求める。

`count_banded_partial_permutations(partial,d,mod=998244353,work_limit=200000000)`：正の法 mod での個数。帯幅上限 D≤10（全幅許容時は階乗）、既定計算予算 200000000。

位置 $i$ では値 $i-D$ から $i+D$ までしか使えない。幅 $2D+1$ の使用済みビット集合を管理し、左端値を使った状態だけ次へ移す。固定値を他位置に使わず、指定位置ではその値だけを選ぶ。時間 $O(ND2^{2D+1})$（$D=0$ では $O(N)$）、空間 $O(2^{2D+1}+N)$。 [ARC132 C](https://atcoder.jp/contests/arc132/tasks/arc132_c)。

<a id="count-permutations-with-prefix-inversion-checkpoints"></a>

## 接頭辞の転倒数を複数指定した置換数

各接頭辞長 i=0,…,N の転倒数の指定（−1 は未指定）が与えられる。すべての指定値を満たす置換数を求める。

`count_prefix_inversion_checkpoints(exact,mod=998244353,work_limit=100000000)`：正の法 mod での個数。最後に指定された長さ L の転倒数 C に対し既定 L(C+1)≤100000000。

接頭辞長 $i$ へ値を1つ追加する際、既存 $i-1$ 項に対する相対順位は自由で、追加転倒数は $0,\ldots,i-1$ のいずれか。各追加順位列は最終置換と一対一。指定時点で異なる転倒数を消し、遷移の区間和は累積和で更新する。最後の制約以後は各追加順位が全て自由なので階乗比を掛ける。時間 $O(N+L(C+1))$、空間 $O(C+1)$。[LC3193](https://leetcode.com/problems/count-the-number-of-inversions/)。

<a id="roughly-sorted-inversion-cap-preimages"></a>

## 各値の大きい先行値数を制限する最短隣接整列の逆像数

置換 Q と非負整数 K が与えられる。すべての値についてそれより大きい先行値数が K 以下になるまで最短の隣接交換をした結果が Q となるような元置換の個数を求める。

`inversion_cap_sort_preimages(q,k,mod=998244353)`：正の法 mod での個数。Q 自体が上限条件を満たさなければ0。

値 $v$ の大きい先行値数 $L_v$ が置換を一意に決める。隣接逆転交換は小さい方の $L_v$ だけを1減らす。上限超過の値のうち最左位置では、直前が小さい値ならその値も上限超過となり矛盾する。従って必ず必要な減少操作ができ、最短終了時は全 $L'_v=\min(L_v,K)$。$L'_v=K$ のときのみ元の候補が $N-v-K$ 個。時間 $O(N\log N)$、空間 $O(N)$。[AGC054 C](https://atcoder.jp/contests/agc054/tasks/agc054_c)。

<a id="count-permutations-with-two-sided-records"></a>

## 左右から見える最大記録の個数を指定した置換数

N と左右の記録最大個数 L,R が与えられる。左から見てそれまでの最大値を更新する位置が L 個、右からも同様に R 個になる置換数を求める。

`count_two_sided_record_maxima(n,left,right,mod=998244353,work_limit=100000000)`：正の法 mod での個数。既定 DP 予算 N(L+1)(R+1)≤100000000。

最小値を消すと左右の他の最大記録は変わらない。最小値を左端に追加すれば L のみ1増え、右端なら R のみ1増える。内部ならどちらも変わらず $N-2$ 箇所。これをDPで数える。時間 $O(NLR)$、空間 $O(LR)$（不可能な端の条件は即答）。

<a id="random-window-shuffle-inversion-rational"></a>

## 一様乱択区間の一様ランダム並べ替え後の期待転倒数

置換 P と窓長 K が与えられる。長さ K の区間を一様ランダムに選び、その中を一様ランダムな置換で並べ替えた結果の期待転倒数を求める。

`inversion_expectation_after_window_shuffle(p,k,mod=998244353)`：分子・分母の正の法 mod での剰余 numerator, denominator。法の逆元があれば割ればよい（約分は行わない）。

窓外との転倒数は不変。窓内の転倒数の期待値は $K(K-1)/4$。各窓の元の内部転倒数の合計 $S$ をFenwick木の滑動更新で求め、初期転倒数 $I$ と窓数 $W$ に対して $[4WI-4S+WK(K-1)]/(4W)$ を返す。時間 $O(N\log N)$、空間 $O(N)$。[ABC380 G](https://atcoder.jp/contests/abc380/tasks/abc380_g)。

<a id="split-reversal-inversion-sum-index"></a>

## 1分割して両区間反転する操作を K 回行った転倒数の総和

置換 P に対し、各手で非空な2区間に分け、左右それぞれを反転する。この操作を K 回行う全操作列の最終転倒数の総和を求める。隣接交換で元置換を更新しながら繰り返し質問できる。

`SplitReversalInversionIndex(p,mod=998244353); swap_adjacent(i), total(k)`：SplitReversalInversionIndex(p,mod)。swap_adjacent(i)、total(k)。正の法 mod、N≥2。

分割左右反転は円環上の反射であり、全体反転を除いた $N-1$ 個の反射のいずれか。積は回転（偶数手）または反射（奇数手）。回転量0と各非零回転量の係数は一様性により2種類だけで、巡回群上の畳み込みを2係数で二分累乗する。全回転転倒数和と初期転倒数を持つ。隣接の値 $x<y$ が逆向きになると後者は1、前者は $N-2(y-x)$ 増える。奇数手では全反転による補数を取る。構築 $O(N\log N)$、更新 $O(1)$、質問 $O(\log K)$、空間 $O(N)$。[ARC218 E](https://atcoder.jp/contests/arc218/tasks/arc218_e)。
