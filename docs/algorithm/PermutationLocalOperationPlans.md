---
title: 局所交換・値変化・接頭辞消去
documentation_of: ../../daily/algorithm/PermutationLocalOperationPlans.hpp
---

名前空間 `eez::daily::arrangement`。添字・置換の値は $0$ 始まり（$0,\ldots,N-1$）。公式問題が1始まりなら値・添字を変換する。区間は半開区間。固定の操作条件ごとに別のAPIを提供する。欲しい問題を以下から選ぶ。

~~~cpp
#include "daily/algorithm/PermutationLocalOperationPlans.hpp"
#include <cassert>
using namespace eez::daily::arrangement;
int main() {
    auto p = adjacent_triple_right_rotation_sort({2,0,1});
    assert(p && !p->empty());
    assert(minimum_exact_k_adjacent_swap_packages({0,1},{1,0},3)==1);
    assert(minimum_adjacent_swaps_and_equal_prefix_erasures({1,1,2,1,2}).count()==3);
}
~~~

<a id="error-drift-arbitrary-swaps"></a>

## 値差1を伴う任意順序付き交換で一致

2整数列 A,B が与えられる。任意 i<j について (A[i],A[j]) を (A[j]−1,A[i]+1) に変える操作だけで一致できるか判定し、可能なら操作例を構成する。

`error_drift_arbitrary_swap_plan(a,b,witness_limit=1000000)`：操作列または証明済み不可の nullopt。既定1000000手の出力予算超過は length_error、最短保証なし。

各操作は総和を保つ。3位置 $i<j<k$ で $T_{ij},T_{jk},T_{ij},T_{ik}$ をこの順に行うと、両端間の単位移送ができる。逆順で逆方向。隣接位置への移送は3番目の位置との交換による共役で作れ、最大6手。従って N≥3 では総和一致が必要十分。N=2 は1つの反転操作と恒等だけ。総不足量 $D=\sum_i\max(B_i-A_i,0)$ なら時間・出力 $O(N+D)$、高々 $6D$ 手。64ビットの中間値で検証できる。[ARC198 C](https://atcoder.jp/contests/arc198/tasks/arc198_c)。

<a id="adjacent-triple-right-rotation-sort"></a>

## 隣接3項の右回転だけで整列

このAPIは [AdjacentTripleRotation.hpp](../../daily/algorithm/AdjacentTripleRotation.hpp.html) の目標列を昇順列に固定した便利版。独立操作としては重複するため、検索一覧は一般版へ統合している。旧API・旧アンカーは互換性のため維持する。

整数列 A が与えられる。連続する3項だけを右へ単位回転できるとき、昇順に整列可能か判定し、操作例を構成する。

`adjacent_triple_right_rotation_sort(a,witness_limit=10000000)`：各回の左端位置、または不可の nullopt。手数上限は既定10000000、超過は length_error。最短保証なし。

連続3回転は偶置換。重複値があればラベルの対応を同値内で交換し偶置換にできる。先頭から一つずつ確定し、目的ラベルを右回転1手で2位置左へ、2手で1位置左へ進める。最後の2項は偶奇条件で必ず整列済み。時間 $O(N\log N+K)$、操作数 $K\le N^2$、補助空間 $O(N)$（操作列を除く）。[CF1374 F](https://codeforces.com/problemset/problem/1374/F)。

<a id="four-symbol-optimal-arbitrary-swaps"></a>

## 4種類の値の列を任意交換で最短変換

たかだか4種類の値でできた2列 A,B が与えられる。任意の2位置交換で一致させる最短手順を求める。

`four_symbol_minimum_swap_plan(a,b)`：最短交換位置対列または多重集合不一致の nullopt。A が5種類以上なら例外。

不一致位置を元の値から目標値への有向辺として集める。長さ $c$ の循環は $c-1$ 交換で直り、最適化は辺を最大数の循環へ分割することと同じ。逆向き辺同士を優先して2循環として使っても最適性を失わない。残りは4頂点以下の一方向グラフで、三角形は高々2種類、2種類なら共通辺1本のみを共有。従って三角形を使えるだけ使えば最大個数となり、残りは全て4循環。時間 $O(N\log N)$、空間 $O(N)$。 [ABC302 G](https://atcoder.jp/contests/abc302/tasks/abc302_g)。

<a id="minimum-exact-k-adjacent-swap-packages"></a>

## 隣接交換を K 回ずつまとめて行う列変換の最小操作回数

2整数列 A,B と正整数 K が与えられる。1手ごとに必ず K 回の隣接交換（等値も可）を行うとき、A を B に一致させる最少手数を求める。

`minimum_exact_k_adjacent_swap_packages(a,b,k)`：最少パッケージ数または nullopt。64ビット K。

同値を安定に対応させたときの転倒数 $D$ が全対応の最少。対応の偶奇を逆にする最少追加転倒数は、元列内で連続する同値出現2個の対応を交換する費用の最小。非安定対応を同値内で逆転解消すると転倒数が単調減少し、最後の交換は安定対応の隣接出現1組なのでこの最小値が下界かつ達成可能。追加費用は2位置の対応値間にある中間位置の個数の2倍+1。各偶奇の最短長以上で同じ偶奇の長さは往復交換で実現できるため、Kの倍数を選ぶ。Wavelet Matrixで追加費用を照会。時間・空間 $O(N\log N)$。[ARC214 E](https://atcoder.jp/contests/arc214/tasks/arc214_e)。

<a id="minimum-adjacent-swaps-and-prefix-erasure"></a>

## 隣接交換と同値接頭辞一括消去の最小手

整数列を隣接交換する操作と、同値だけでできた非空の接頭辞を一括消去する操作で空列にする。合計操作数を最小化する。

`minimum_adjacent_swaps_and_equal_prefix_erasures(a)`：最短手順の交換左端 swaps、続く接頭辞消去長 erased_lengths、合計 count()。

交換をすべて消去前に移せる。交換に使用した辺の連結成分が長さ $C\ge3$ なら、元に戻して増えるrun数は高々 $C$、交換は少なくとも $C-1$ 手。差が最大のときだけ2値の完全交互列になっており、端の隣接交換1回でrunを2減らせる。従って最適な解の中に互いに重ならない交換だけを使う解がある。長さ1の未交換ブロック・長さ2の反転ブロックで敷き詰め、区間の末尾値を状態としたDPで交換数+run数を最小化する。時間・空間 $O(N)$。[ARC195 D](https://atcoder.jp/contests/arc195/tasks/arc195_d)・[構造の証明](https://atcoder.jp/contests/arc195/editorial/12528)。

<a id="minimum-paid-adjacent-swaps-with-free-distance-two"></a>

## 距離2の交換の費用0・隣接交換の費用1での最小変換費用

2置換 A,B が与えられる。距離2の位置交換は無料、隣接位置交換は費用1とするとき、A を B にする最小費用を求める。

`minimum_paid_adjacent_swaps_with_free_distance_two(a,b)`：最少有料交換数。すべての無料交換については手順を出力しない。

無料交換で各添字偶奇の内部は自由に整列できる。偶奇が目標と異なる値は、隣接交換1回につき高々2個直せる。偶数側と奇数側の誤り数は等しい。無料交換でそれらを隣に置いて有料交換し、全値を正しい側へ移してから内部を無料整列すれば下界を達成。時間・空間 $O(N)$。[AGC003 C](https://atcoder.jp/contests/agc003/tasks/agc003_c)。
