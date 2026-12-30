---
title: 整列手順・順位の期待値と件数・二特徴の線形順位
documentation_of: ../../daily/algorithm/StructuredPermutationSortStatistics.hpp
---

名前空間は `eez::daily::arrangement`。添字・座席・順列値は記載のない限り0始まり。

<a id="stable-lower-middle-quicksort-extreme-pivots"></a>

## 安定分割クイックソートの全ピボットが端値かを判定する

順列を下側中央の値で大小に安定分割する。全ての非自明な再帰で片側が空かを求める。

- **API:** `all_stable_lower_middle_pivots_are_extreme(p)`。全分割が最悪かどうか。Pは0..N−1の順列。
- **根拠:** 条件が成立する間、中央を消した残りは元順序を保つ。偶数長で消した次の中央は右隣、奇数長なら左隣。順に残る最小・最大のどちらかと比較する。
- **計算量:** 入力検証込み $O(N)$ 時間・空間。
- **出典:** [KS2017 Kicksort](https://github.com/google/coding-competitions-archive/tree/main/kickstart/2017/round_f/kicksort)。

<a id="optimal-freeze-and-random-shuffle-expectation"></a>

## 固定する位置を選べる一様シャッフルの最適期待回数を求める

既知順列から始め、各手で任意の位置集合を一様ランダムに並べ替える。昇順になるまでの最小期待回数を求める。

- **API:** `minimum_expected_freeze_shuffle_rounds(p)`。整数に一致する最小期待回数。Pは0..N−1の順列。
- **根拠:** 選んだK席で新しく正解となる席の期待数は高々 $K/K=1$、従って不一致席数の期待減少は高々1。不一致席だけを全て選ぶと正解値の集合も一致し、毎回ちょうど1の期待減少となる。
- **計算量:** 入力検証込み $O(N)$ 時間・空間。
- **出典:** [GCJ2011 Gorosort](https://github.com/google/coding-competitions-archive/tree/main/codejam/2011/qualification_round/gorosort)。

<a id="pure-iterated-subset-rank-count"></a>

## 部分集合内の順位写像を反復して1に到達する部分集合数

各 $2\le n\le L$ に対し、$n$ を含む $\{2,\ldots,n\}$ の部分集合で、$n$ の順位を同じ集合で再び引き続けて1に至るものの個数を求める。

- **API:** `pure_subset_rank_counts(limit)`。各nの個数 modulo 100003。添字0,1は0。$0\le L\le500$、順位は1始まり。
- **根拠:** $f(n,k)$ を順位kで成功する集合数とする。k=1は1通り。k自身の順位がjならk以下に $f(k,j)$ 通りあり、残りはkとnの間で $k-j-1$ 個を自由に選ぶ。
- **計算量:** $O(L^3)$ 時間・$O(L^2)$ 空間。
- **出典:** [GCJ2010 Your Rank Is Pure](https://github.com/google/coding-competitions-archive/tree/main/codejam/2010/round_1b/your_rank_is_pure)。

<a id="square-sum-of-sortable-chunk-counts"></a>

## 全順列の独立整列できる最多ブロック数の二乗和を求める

長さNの各順列Pで、連続ブロックを個別にソートして全体を昇順にできる最多ブロック数をf(P)とする。全順列の $f(P)^2$ の和を求める。

- **API:** `squared_sortable_chunk_sum(n,mod)`。法Mでの二乗和。$N\le10000$, $1\le M\le10^9$。合成数も可。
- **根拠:** 切れ目iには先頭i個が最小i個を占めることが必要十分。二乗を展開し、末尾を含む各境界の $i!(N-i)!$ と、同時に成立する二境界の $2i!(j-i)!(N-j)!$ を足す。
- **計算量:** $O(N^2)$ 時間・$O(N)$ 空間。
- **出典:** [KS2016 Sherlock and Permutation Sorting](https://github.com/google/coding-competitions-archive/tree/main/kickstart/2016/round_b/sherlock_and_permutation_sorting)。

<a id="fewest-top-pile-swaps-to-group-card-ranks"></a>

## 先頭2連続区間の交換による周期列の同値区間への最小整列

(1,…,R) を S 回連結した列に対し、先頭の2つの非空連続区間を交換する操作を許す。同値要素をまとめて値順に整列する最短手順を求める。

- **API:** `shortest_rank_deck_top_pile_swaps(r,s)`。各手の二つの山の長さの列。正のR,Sで $RS\le10000$。同順位内は任意順。
- **根拠:** 一手で結合できる同順位境界は高々二つ。同順位をまとめたランの値は巡回順のまま、先頭二ランx,yを次のx,y境界へ挿入して二つ結合できる。最後の周回に足りないときは先頭ランを末尾に移す。一順位の場合を除き $\lceil R(S-1)/2\rceil$ 手で下界を達成する。
- **計算量:** $N=RS$ として $O(N^2)$ 時間・$O(N)$ 空間。
- **出典:** [GCJ2020 Join the Ranks](https://github.com/google/coding-competitions-archive/tree/main/codejam/2020/round_1b/join_the_ranks)。

<a id="positive-two-feature-ranking-weights"></a>

## 2変数の正整数線形結合による指定順位の実現

既知の特徴対が与えられる。$ux_i+vy_i$ が指定順で狭義増加する正整数係数(u,v)を辞書順最小にする。また、正の係数で実現できる狭義順位の総数を求める。

- **API:** `smallest_strict_feature_order_weights(points); count_strict_positive_feature_orders(points)`。最小(u,v)またはなし。順位総数は別API。各特徴は0..10億。重複点があれば狭義順位数は0。
- **根拠:** 隣接二点の不等式を比v/uの開区間で交差させる。Stern–Brocot木で最初に区間に入る媒介分数は分母・分子とも最小で、同側の移動は除算でまとめる。全順位数は二点が等しくなる相異なる正の比の個数+1。同じ対は二度逆転しない。
- **計算量:** 最大特徴B、相異なる境界Kに対し、係数は $O(N+\log(B+2))$ 時間・$O(1)$ 空間、計数は $O(N^2(\log(B+2)+\log(K+2)))$ 時間・$O(K)$ 空間。
- **出典:** [GCJ2019 New Elements](https://github.com/google/coding-competitions-archive/tree/main/codejam/2019/round_2)。

## 使用例

~~~cpp
#include "daily/algorithm/StructuredPermutationSortStatistics.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::arrangement;
    assert(all_stable_lower_middle_pivots_are_extreme({0,3,2,1}));
    assert(pure_subset_rank_counts(6)[6]==8);
    assert(squared_sortable_chunk_sum(3,7)==6);
    assert(shortest_rank_deck_top_pile_swaps(3,2).size()==2);
    auto w=smallest_strict_feature_order_weights({ {1,1},{1,2},{2,1} });
    assert(w && w->first==2 && w->second==1);
}
~~~
