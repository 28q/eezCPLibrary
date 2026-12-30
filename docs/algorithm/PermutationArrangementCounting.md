---
title: 任意交換・隣接交換・位置変位制約の順列数
documentation_of: ../../daily/algorithm/PermutationArrangementCounting.hpp
---

名前空間 `eez::daily::arrangement`。添字・置換の値は $0$ 始まり（$0,\ldots,N-1$）。公式問題が1始まりなら値・添字を変換する。区間は半開区間。固定の操作条件ごとに別のAPIを提供する。欲しい問題を以下から選ぶ。

~~~cpp
#include "daily/algorithm/PermutationArrangementCounting.hpp"
#include <cassert>
using namespace eez::daily::arrangement;
int main() {
    assert(count_lex_smaller_than_permutation_image({3,0,2,1},2)==6);
    assert(count_permutations_absolute_displacement(3,2)==2);
    assert(count_permutations_avoiding_two_permutations({0,1,2,3},{1,0,3,2})==4);
}
~~~

<a id="count-lex-smaller-than-permutation-image"></a>

## 置換適用後より辞書順で小さい列を数える

置換 P と値の種類数 M に対し、A が A[P] より辞書順で厳密に小さい M 種の値列 A の個数を求める。

`count_lex_smaller_than_permutation_image(p,alphabet,mod=998244353)`：正法 mod での個数。

全列 $M^N$ のうち置換像と等しいものは各置換サイクルで同値なので $M^c$ 個。値順を全て逆にする写像で狭義大小が入れ替わり、残る半分が答え。偶数法でも安全に半分を取るため法 $2\cdot mod$ で差を求める。時間 $O(N+\log N\log mod)$、空間 $O(N)$。[ARC151 B](https://atcoder.jp/contests/arc151/tasks/arc151_b)。

<a id="count-disjoint-arbitrary-swap-round"></a>

## 添字を重ねない任意交換で得られる順列数（交換対数別）

相異なる要素の列に対し、各添字を高々1回使用して交換対数 K ごとに相異なる結果列数を求める。

`count_disjoint_swap_round_outcomes(n,max_swaps,mod=998244353,budget=50000000)`：result[k] が正の法 mod での個数。k≤min(K,N/2)、既定DP予算50000000。

1ラウンドでは交換ペア集合が結果を一意に決める。最後の位置が未使用なら $D(n-1,k)$、使用なら相方は $n-1$ 通りで残りは $D(n-2,k-1)$。その和を2行分のDPで計算する。隣接ペア限定ではない。時間 $O(N(K+1))$、空間 $O(K+1)$。

<a id="count-shortest-adjacent-sort-schedules"></a>

## 隣接交換の最短整列手順の個数

置換 P を隣接交換のみで昇順にする。交換回数が最小の操作列の総数を数える。

`count_shortest_adjacent_sort_schedules(p,mod=998244353)`：N≤9 の正の法 mod での厳密個数。上限超過は length_error。

最短手数は転倒数なので、各手が必ず転倒を1減らす逆転隣接交換に限られる。その全選択から再帰し、置換のLehmer順位で結果をメモ化する。整列された置換の空手順は1通り、異なる最初の交換を選ぶ操作列は別々に数える。時間 $O(N!N^3)$、空間 $O(N!)$、小さいN限定。

<a id="sum-neighbor-differences-after-random-swaps"></a>

## 任意交換 M 回の全操作列についての隣接絶対差和

置換の任意2位置を M 回交換する全操作列について、最後の隣接絶対差の和を合計する。

`summed_neighbor_differences_after_swaps(p,steps,mod=998244353)`：正の法 mod での総和。M は64ビット。

2位置の値 $x,y$ に対する対称スコア $g(x,y)=|x-y|$、行和 $S_x=\sum_z g(x,z)$、全行和 $G$ を用いる。全交換列の線形作用は、両位置をそのままにする $s=1+\binom{N-2}{2}$ 通り、および外側の1値と交換する場合を加えたもの。$g,S_x+S_y,G$ の3関数の張る空間が閉じる。係数に作用する3×3行列を累乗し、隣接位置ごとに初期3関数の和を評価する。時間 $O(N+\log M)$、空間 $O(N)$。[ARC176 D](https://atcoder.jp/contests/arc176/tasks/arc176_d)。

<a id="count-permutations-avoiding-two-rows"></a>

## 各位置で二つの置換の値を避ける置換数

2置換 P,Q に対し、全位置で両方の指定値と異なる置換 R の個数を求める。

`count_permutations_avoiding_two_permutations(p,q,mod=1000000007,quadratic_limit=6000)`：正の法 mod での厳密個数、既定N≤6000。

禁止される位置・値辺は2個の完全マッチングの和。成分は交互偶サイクル（重複辺は1辺）。包除で固定する禁止辺は互いに位置・値が異なる必要があり、各成分の辺マッチング数分布を積で合成する。サイクルを1辺の採否で分け、道上で隣接辺を同時選択しないDPから分布を作る。禁止辺を $k$ 個固定した残りの置換数は $(N-k)!$。時間 $O(N^2)$、空間 $O(N)$。法の素数性不要。[ABC214 G](https://atcoder.jp/contests/abc214/tasks/abc214_g)。

<a id="count-permutations-exact-absolute-displacement"></a>

## Σ|P[i]−i| が K となる順列の個数

N,K に対して、全位置の添字と値の差の絶対値合計が K となる置換を数える。

`count_permutations_absolute_displacement(n,displacement,mod=1000000007)`：N≤100。正の法 mod での個数（K が奇数などなら0）。

位置・値の番号を同時に小さい順に走査する。境界の左側で相方が未確定の位置数・値数はともに $h$。次の位置と値は相互に結ぶか、片方を過去の候補と結ぶか、双方を結ぶか、双方を未確定にする。未確定数の変化は $0,-1,+1$、対応の通り数は $2h+1,h^2,1$。各境界を跨ぐ辺数は $2h$ なので変位和の半分をDPで累積する。時間 $O(N^2K)$、空間 $O(NK)$。[ABC134 F](https://atcoder.jp/contests/abc134/tasks/abc134_f)。

<a id="count-band-avoiding-permutations"></a>

## 位置との距離X未満を禁止する置換数

N,X に対し、全位置で添字と値の差の絶対値が X 以上である置換を数える。

`count_band_avoiding_permutations(n,x,mod=998244353)`：N≤200、1≤X≤5 の正の法 mod での個数。

禁止セルへの割当を包除する。行順に禁止セルを選び、列のうち今後出現する帯幅 $2X-1$ の占有だけをビット集合で保存する。各行で選択なし、または未使用の禁止列1つを選択し、使用列の窓をずらす。マッチング数分布から残る位置の階乗を重みとする包除和を計算する。時間 $O(N^2X2^{2X-1})$、空間 $O(N2^{2X-1})$。[ABC309 G](https://atcoder.jp/contests/abc309/tasks/abc309_g)。

<a id="count-permutation-pairs-comparison-agreement"></a>

## 二置換の隣接大小が一致する位置数の分布

長さ N の二置換で、隣接する値の大小の向きが一致する位置の個数が K となる組を数える。

`count_permutation_pairs_comparison_agreement(n,k,mod=998244353)`：N≤100、正の法 mod での個数。

prefixの2置換の末尾値の相対順位を $(a,b)$、一致数を $g$ としてDP。新しい末尾順位を選ぶと、古い末尾との大小は順位のしきい値で決まる。両方より小さい・両方より大きい長方形の和が一致の場合、残りが不一致の場合なので2次元累積和で遷移を集約できる。時間 $O(N^3(K+1))$、空間 $O(N^2(K+1))$。[ABC282 G](https://atcoder.jp/contests/abc282/tasks/abc282_g)。

<a id="sum-inversions-over-all-single-reversals"></a>

## 全区間1回反転結果の転倒数総和

整数列の全非空区間をそれぞれ1回反転した結果について、その転倒数を合計する。重複する結果も区間ごとに数える。

`summed_inversions_of_all_single_reversals(a,mod=998244353)`：正の法 mod での総和。

初期転倒数に区間総数を掛ける。位置対 $i<j$ をともに内包する反転区間は $(i+1)(N-j)$ 個。値が厳密増加ならこれらで転倒が増加、減少なら減少、同値なら不変。各 $j$ で小さい値・大きい値の先行位置の重み総和 $\sum(i+1)$ を Fenwick 木から得て寄与を集約する。時間 $O(N\log N)$、空間 $O(N)$。
