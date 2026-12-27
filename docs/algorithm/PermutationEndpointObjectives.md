---
title: 符号反転交換・両端移動・二列差・区間分割
documentation_of: ../../daily/algorithm/PermutationEndpointObjectives.hpp
---

名前空間 `eez::daily::arrangement`。添字・置換の値は $0$ 始まり（$0,\ldots,N-1$）。公式問題が1始まりなら値・添字を変換する。区間は半開区間。固定の操作条件ごとに別のAPIを提供する。欲しい問題を以下から選ぶ。

~~~cpp
#include "daily/algorithm/PermutationEndpointObjectives.hpp"
#include <cassert>
using namespace eez::daily::arrangement;
int main() {
    assert(maximum_sum_negating_neighbor_swaps({-2,1}).sum==1);
    auto p=minimum_pair_to_ends_sort_plan({2,0,1});
    assert(p.size()==1);
    auto r=minimum_l1_after_one_b_swap({0,5},{5,0});
    assert(r.cost==0);
}
~~~

<a id="max-sum-by-negating-adjacent-swap"></a>

## 隣接交換と両項符号反転で和を最大にする

整数列 A の任意隣接2項 (x,y) を (−y,−x) にできる。この操作で到達する列の総和の最大値を求める。

`maximum_sum_negating_neighbor_swaps(a)`：最大総和と達成列（符号付き64ビット）。

奇数位置の値だけ符号を反転した列に写すと、元の操作は普通の隣接交換になる。従ってその列の値を自由に並べ替えられ、大きい方から正符号位置へ、小さい方から負符号位置へ置けば総和最大。時間 $O(N\log N)$、空間 $O(N)$。[CF2278 E](https://codeforces.com/problemset/problem/2278/E)。

<a id="minimum-pair-to-two-ends-sort-moves"></a>

## 任意2値を小さい方は先頭大きい方は末尾へ移して整列

置換 P の任意の2項を取り出し、小さい方を先頭、大きい方を末尾へ差し戻せる。昇順整列の最小手数を求める。

`minimum_pair_to_ends_sort_plan(p)`：最小手数の値ペア列。位置ではなく移動する値を返す。

k手で最後まで未移動とできる中央の値範囲は $[k,N-k)$ で、その値の元相対順が増加であることが必要。逆にこの中央範囲が増加なら、その外側の対称な最小・最大値ペアを内側から外へ移動すれば整列できる。中心から両側に増加を保つ最大範囲を求める。時間・空間 $O(N)$。[CF1792 C](https://codeforces.com/problemset/problem/1792/C)。

<a id="minimum-l1-with-one-swap-in-second-array"></a>

## Bの任意一交換で2列間の同位置L1を最小化

同長整数列 A,B が与えられる。B の2位置を高々1回交換した後の各位置の絶対差の総和を最小化する。

`minimum_l1_after_one_b_swap(a,b)`：最小費用（64ビット）と交換する位置対、交換不要なら nullopt。

各位置をAとBの値の間の区間とし、A<Bか逆かで向きを分ける。同じ向きの交換で改善はなく、逆向き2区間の交換で重なる長さの2倍だけ総絶対差が減る。区間左端昇順に走査して反対向きの最大右端を保持すれば最大重なりと交換位置を取得できる。時間 $O(N\log N)$、空間 $O(N)$。[CF1513 F](https://codeforces.com/problemset/problem/1513/F)。

<a id="maximize-segment-maxima-partition-with-count"></a>

## 全分割で区間最大値和を最大化し個数を数える

長さ N の置換 P を K 個の非空連続区間に分割する。各区間の最大値の合計を最大化し、その最適分割の個数を数える。

`maximize_partition_maxima(p,k,mod=998244353)`：最大値合計、個数 mod、最適な半開区間境界列。

最適には全区間の最大値が大きいK値ちょうどになる。これらの位置を昇順に $p_1,\ldots,p_K$ とすると、各隣接位置の間に1個ずつ境界を置くことが必要十分。従って最大値和は上位K値の総和、個数は $\prod_i(p_{i+1}-p_i)$。時間・空間 $O(N)$。[CF1326 C](https://codeforces.com/problemset/problem/1326/C)。

<a id="distance-profile-of-moving-each-label-to-front"></a>

## 各ラベルを先頭へ移した順序の移動距離総和

0,…,N−1 の昇順列から値 t だけを先頭へ移す。各 t について、指定の値訪問列 X の連続2項間の位置距離を足した総和を求める。

`distance_profile_for_each_move_to_front(n,visit)`：全tの距離総和（64ビット）。元順序は各候補独立。

元の訪問辺を x<y とすると、t が x,y の厳密な内側なら距離は1減る。t=x のときは y、t=y のときは x+1 になる。他のtは変わらない。この差分を端点の点加算と内部の区間加算で蓄積し、最後に全候補を復元する。時間 $O(N+M)$、空間 $O(N)$（訪問列長M）。[CF1234 E](https://codeforces.com/problemset/problem/1234/E)。
