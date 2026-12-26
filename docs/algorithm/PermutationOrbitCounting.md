---
title: 局所交換による到達結果と順列統計の個数
documentation_of: ../../daily/algorithm/PermutationOrbitCounting.hpp
---

名前空間 `eez::daily::arrangement`。添字・置換の値は $0$ 始まり（$0,\ldots,N-1$）。公式問題が1始まりなら値・添字を変換する。区間は半開区間。固定の操作条件ごとに別のAPIを提供する。欲しい問題を以下から選ぶ。

~~~cpp
#include "daily/algorithm/PermutationOrbitCounting.hpp"
#include <cassert>
using namespace eez::daily::arrangement;
int main() {
    assert(count_divisible_sum_neighbor_swap_results({1,2,1},3)==3);
    assert(sum_permutation_order_powers(3,1)==13);
    assert(count_three_label_adjacent_swap_ball({0,1,2},1)==3);
    std::vector<Swap> edges={ {0,1},{1,2} };
    assert(count_single_use_tree_edge_swaps(3,edges)==5);
}
~~~

<a id="count-reorders-by-divisible-neighbor-sum-swaps"></a>

## 隣接和が指定整数の倍数となる交換の相異結果数

整数列 A と正整数 K に対し、隣接2値の和がKで割り切れる場合のみその2項を交換できる。到達できる相異なる列の個数を求める。

`count_divisible_sum_neighbor_swap_results(a,k)`：個数 mod 998244353。負値、重複値も扱う。

交換可能な剰余は相補クラス $\{r,-r\}$ の内部だけなので、それぞれのクラスの極大連続区間が不変。相補剰余が相異なるときは各剰余内の順番が保存される2列の合流数（二項係数）になる。同じ剰余なら任意並べ替えが可能で重複頻度の階乗で割る。各区間の結果を掛け合わせる。時間 $O(N\log N)$、空間 $O(N)$。[ARC223 B](https://atcoder.jp/contests/arc223/tasks/arc223_b)。

<a id="sum-permutation-order-powers"></a>

## 全置換の反復周期のK乗総和

N と非負整数 K が与えられる。各置換 P を繰り返し適用して初めて恒等になる正の回数を L(P) とし、全置換について L(P)^K を足す。

`sum_permutation_order_powers(n,exponent)`：総和 mod 998244353。N≤50。

サイクル長 $l$ の個数を $c_l$ とすると反復周期は存在する長さの最小公倍数、同じサイクル長分布を持つ置換数は $N!/\prod_l(l^{c_l}c_l!)$。Nの整数分割を長さ非減少順で列挙し、周期のK乗と候補数を掛ける。整数分割数 $p(N)$ に対して時間 $O(Np(N)+p(N)\log K)$、空間 $O(N)$。[ABC226 F](https://atcoder.jp/contests/abc226/tasks/abc226_f)。

<a id="count-even-edge-swap-orbit-after-diameter"></a>

## 指定辺の十分大きい偶数回交換で得られる相異列数

N 項の列と許可される無向位置対が与えられる。許可辺での交換を厳密に偶数 T 回（T≥2N²）行ったときの相異なる列の個数を求める。

`count_saturated_even_edge_swap_orbit(a,edges)`：個数 mod 998244353。許可辺がなければ0。

連結成分内の任意交換は経路を使って高々 $2N-3$ 辺交換で実現でき、各成分の置換は高々サイズ−1回の任意交換で足りる。従って T の範囲なら偶奇以外の長さ制約は同じ辺を2回交換して調整できる。成分内に同値項があれば対応を入れ替えて偶奇を選べる。一つも同値の成分がなければ偶置換だけなので全列数の半分。時間 $O((N+M)\alpha(N)+N\log N)$、空間 $O(N)$（辺数M）。[ABC470 F](https://atcoder.jp/contests/abc470/tasks/abc470_f)。

<a id="count-permutation-neighbor-fixed-difference-histogram"></a>

## 絶対隣接差Mの個数分布

N と正整数 M が与えられる。各置換の隣接2値の絶対差がMである箇所の個数をKとし、すべての K=0,…,N−1 について置換数を求める。

`count_neighbor_difference_histogram(n,d,limit=250000)`：個数分布 mod 998244353。既定 N≤250000。

値差Mの候補辺は剰余ごとの道になる。辺部分集合を成立させる並べ替え数は、選択辺数 $j$、連続した選択辺の非空成分数 $c$ とすると $2^c(N-j)!$（各塊の向きと塊の並び）。各道で「直前辺を選んだか」の2状態生成多項式を行列累乗で求め、それらの積をNTTで計算する。階乗を掛けた結果は求める分布の二項モーメントなので、逆二項変換を1回の畳み込みで実行する。時間 $O(N\log^2 N)$、空間 $O(N)$。[ARC140 F](https://atcoder.jp/contests/arc140/tasks/arc140_f)。

<a id="count-three-label-reorders-within-adjacent-swap-budget"></a>

## 3種類ラベルで隣接交換予算内の全相異結果数

0,1,2 の3種類のラベル列 A が与えられる。隣接交換を高々K回行って作れる相異なる列の個数を求める。

`count_three_label_adjacent_swap_ball(a,budget)`：厳密個数（64ビット）。N≤30。

同じラベルの出現は元の順に対応させれば必要隣接交換数が最小。各ラベルの使用数 $(a,b,c)$ を状態とし、次のラベルの未使用先頭出現を出力すると、その前に残る未使用項数が加算交換費用になる。費用の次元を加えたDPで接頭辞を構成する道は1つの結果列につき1本。ラベルの個数を $f_0,f_1,f_2$、有効予算 $B=\min(K,N(N-1)/2)$ として時間・空間 $O((f_0+1)(f_1+1)(f_2+1)(B+1))$。[ABC227 E](https://atcoder.jp/contests/abc227/tasks/abc227_e)。

<a id="count-three-label-reorders-within-arbitrary-swap-budget"></a>

## 3種類ラベルで任意交換予算内の全相異結果数

0,1,2 の3種類のラベル列 A が与えられる。相異なる任意2位置の交換を高々K回行って作れる相異なる列を数える。

`count_three_label_arbitrary_swap_ball(a,budget)`：個数 mod 998244353。0≤K≤100。

元値・目標値ごとの不一致個数を3×3表とする。最小交換では対向する不一致を最初に相殺し、残りは一方向の3サイクルだけになる。3種の対向交換数とどちらかの向きの3サイクル数を列挙し、最小手数がK以下なら各元ラベルの目標割当を多項係数で数える。この表は各目標列から一意で、3サイクル0の場合は二重に数えない。時間 $O(N+K^4)$、空間 $O(N)$。[ARC168 C](https://atcoder.jp/contests/arc168/tasks/arc168_c)。

<a id="count-single-use-tree-edge-swap-permutations"></a>

## 木の各辺を一度まで使う交換の全結果数

N 頂点の木に相異なる N 個の駒を置く。辺を選んで両端駒を交換し、その辺を削除する操作を任意回数行う。最終配置の相異個数を求める。

`count_single_use_tree_edge_swaps(n,edges,limit=3000)`：個数 mod 998244353。既定 N≤3000。

使用した辺集合は森で、各連結成分が最終置換のサイクルになるため辺集合を区別できる。同じ森内の交換結果は各頂点に接続する使用辺の相対実行順で決まり、逆に結果から相対順を復元できる。従って使用部分グラフの各頂点次数の階乗の積を全辺集合で足せばよい。木DPで親辺の使用有無と選択子辺数を管理して次数階乗を掛ける。時間 $O(N+\sum_v\deg(v)^2)$、空間 $O(N)$。[ARC171 C](https://atcoder.jp/contests/arc171/tasks/arc171_c)。
