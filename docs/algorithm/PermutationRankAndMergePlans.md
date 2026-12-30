---
title: 順位指定・二列のマージ・順列の数え上げ
documentation_of: ../../daily/algorithm/PermutationRankAndMergePlans.hpp
---

名前空間 `eez::daily::arrangement`。添字・置換の値は $0$ 始まり（$0,\ldots,N-1$）。公式問題が1始まりなら値・添字を変換する。区間は半開区間。固定の操作条件ごとに別のAPIを提供する。欲しい問題を以下から選ぶ。

~~~cpp
#include "daily/algorithm/PermutationRankAndMergePlans.hpp"
#include <cassert>
using namespace eez::daily::arrangement;
int main() {
    assert(count_binary_search_success_permutations(3,1,1)==1);
    auto p=kth_layered_almost_sorted_permutation(3,1);
    assert(p && *p==std::vector<int>({0,1,2}));
    assert(unmerge_by_smaller_head({1,0,3,2},2));
}
~~~

<a id="count-binary-search-trace-permutations"></a>

## 二分探索が指定位置を返す順列の個数

長さ N の置換に対し、半開区間で P[mid]≤x なら左端を mid+1 に、そうでなければ右端を mid にする二分探索を行う。返す左端−1 が指定位置で、その位置の値が x となる順列を数える。

`count_binary_search_success_permutations(n,x,index,mod=1000000007)`：正の法 mod での個数。

指定位置への二分探索経路を固定すると、訪問した左側には $x$ より小さい値、右側には $x$ より大きい値を割り当てる必要がある。各側で未使用の適当な値の個数を掛け、残りの位置の階乗を掛ける。時間 $O(N)$、追加空間 $O(1)$。[CF1436 C](https://codeforces.com/problemset/problem/1436/C)。

<a id="ranked-layered-almost-sorted-permutation"></a>

## P[i+1]≥P[i]−1 を満たす順列の辞書順 K 番目

全隣接位置で P[i+1]≥P[i]−1 を満たす長さ N の置換を辞書順に並べ、1始まりの順位 K に対応する置換を求める。

`kth_layered_almost_sorted_permutation(n,rank)`：具体例または順位範囲外の nullopt。

連続する整数の降順区間を、値の小さい区間から連結したものと一対一対応する。先頭の降順区間の長さ $l$ ごとの残り候補数は、残り長さ $r$ に対し $r=0$ なら1、そうでなければ $2^{r-1}$。順位を引きながら区間を選ぶ。個数を64ビット上限で飽和させれば大きな $N$ にも対応。時間・空間 $O(N)$。[CF1508 B](https://codeforces.com/problemset/problem/1508/B)。

<a id="minimum-arbitrary-swaps-to-one-inversion"></a>

## 転倒数がちょうど1となる順列への最小任意交換

置換 P に対して相異なる任意2位置を交換し、転倒数が1となる置換へ変換する最小手数を求める。

`minimum_arbitrary_swaps_to_one_inversion(p)`：目標の逆順境界と最小交換列。N<2 は nullopt。

転倒数1の目標は整列順に隣接2項だけが逆転したもの。置換のサイクル数が $C$ なら整列距離は $N-C$。隣接2値が同一サイクルにある目標を選べると相対置換のサイクル数が1増え、距離が1減る。存在しなければすべて1増加する。選択した目標に対して現在位置の逆写像で最小交換列を復元する。時間・空間 $O(N)$。[CF1768 D](https://codeforces.com/problemset/problem/1768/D)。

<a id="construct-square-index-sum-permutation"></a>

## 添字と値の和が平方数になる順列

長さ N の置換で、すべての位置 i について i+P[i] が完全平方数となる配置を求める。

`square_index_sum_permutation(n)`：0始まり置換の構成例。

現在の右端 $r$ 以上で最小の平方数 $s$ を取り、$l=s-r$ とすれば範囲 $[l,r]$ を反転することで $i+P_i=s$ を実現できる。この $l$ は $0\le l\le r$ なので残りの接頭辞に繰り返せる。時間・空間 $O(N)$。[CF1713 C](https://codeforces.com/problemset/problem/1713/C)。

<a id="maximize-distinct-circular-neighbor-gcds"></a>

## 円環の隣接最大公約数の種類数を最大化

1,…,N の置換を円環に配置し、全隣接辺の両端値の最大公約数を取る。その種類数を最大にする置換を求める。

`maximize_distinct_circular_gcds(n)`：1始まり置換の構成例。

異なる2値の GCD は高々 $\lfloor N/2\rfloor$。倍数鎖 $x,2x,4x,\ldots$（各奇数 $x$ から開始）を並べると、各整数 $1\le d\le\lfloor N/2\rfloor$ が隣接ペア $d,2d$ のGCDとして現れる。$N=1$ は1種類。時間・空間 $O(N)$。[CF1858 C](https://codeforces.com/problemset/problem/1858/C)。

<a id="sort-permutation-with-prescribed-increasing-suffix-adds"></a>

## 各 t で接尾辞に t を加算して非減少にする構成

0始まり置換 P に対し時刻 t=1,…,N に、任意の非空接尾辞の全値へ t を加える。最終列を昇順にできる接尾辞の開始位置を求める。

`increasing_suffix_add_sort_schedule(p)`：N 回分の開始添字。最小手数を求める問題ではない。

下降境界 $(i-1,i)$ は時刻 $P_{i-1}+1$ に位置 $i$ からの接尾辞へ加算すれば確実に上昇へ変えられる。異なる下降境界では左値が相異なるので時刻は衝突しない。それ以外の時刻は列全体に加える。時間・空間 $O(N)$。[CF1746 C](https://codeforces.com/problemset/problem/1746/C)。

<a id="sort-through-central-insertion-extraction"></a>

## 中央への順次挿入と中央取り出しで得られる列

元列を末尾から1項ずつ空列の中央へ挿入し、出来上がった列から1項ずつ中央を取り出して出力する。偶数個の中央では左右いずれも選べる。この過程で取得可能な辞書順最小の列と、指定列への可否を求める。

`least_middle_insert_extract_order(a); middle_insert_extract_reachable(a,b)`：最小の列。指定列と同じ到達族なら true。

挿入と取り出しを逆関係で考えると、入力は末尾側から2項ずつのペアに分離する。各段の2項は中央から連続して取り出され、互いの並びしか自由にならない。奇数長では先頭1項が固定。ペアの小さい値を先に置けば辞書順最小、正規化列の一致が到達可否となる。時間・空間 $O(N)$。[CF1674 D](https://codeforces.com/problemset/problem/1674/D)。

<a id="maximize-resetting-accumulator-permutation"></a>

## x←x+p（x<p）、それ以外は0とする漸化式の最大最終値

1,…,N の順列を使い、初期値 x=0 から順に p を読む。x<p なら x←x+p、それ以外は x←0 とする。最終値を最大化する順列を求める。

`maximize_resetting_accumulator(n)`：最大値を達成する1始まり置換。

最終加算直前の値が最終項より小さいため、最終値は最大 $2N-1$。最後の2項を $N-1,N$ としてその直前を0にすれば達成する。大きい方・小さい方の2項を読むたびリセットされる。奇数長なら初期3項 $1,2,3$ でもリセットされる。$N=1,2,3$ は別に構成。時間・空間 $O(N)$。[CF1728 B](https://codeforces.com/problemset/problem/1728/B)。

<a id="sum-inversions-over-reversed-concatenated-permutations"></a>

## 順列と逆順の連結に対する転倒数総和

長さ N の全置換 P について、P と reverse(P) を連結した長さ 2N の列の転倒数を数え、その総和を求める。

`sum_reversed_concatenation_inversions(n,mod=1000000007)`：正の法 mod での総和。

各連結列の内部転倒数の和は $\binom N2$、左右を跨ぐ転倒数も値の組ごとにちょうど1個で $\binom N2$。従ってすべての列で $N(N-1)$、総和はこれに $N!$ を掛ける。時間 $O(N)$、追加空間 $O(1)$。[CF1777 B](https://codeforces.com/problemset/problem/1777/B)。

<a id="count-pair-orders-unsorted-in-both-coordinates"></a>

## 2座標とも非減少ではない整数対の並べ替え数

N 個の添字で区別された整数ペア (a[i],b[i]) を並べ替える。第1座標列も第2座標列も非減少列ではない順番を数える。

`count_orders_unsorted_in_both_coordinates(a,mod=998244353)`：正の法 mod での個数。同じ値のペアでも添字が異なれば区別。

包除原理。全順番 $N!$ から第一座標整列・第二座標整列のそれぞれの個数（同値頻度の階乗積）を引く。両方整列できるのは辞書順整列した第二座標も非減少の場合に限り、同一ペアの頻度階乗積を加え戻す。時間 $O(N\log N)$、空間 $O(N)$。[CF1207 D](https://codeforces.com/problemset/problem/1207/D)。

<a id="unmerge-competitive-head-selection"></a>

## 二列の先頭最小値を順に取るマージ結果からの元列復元

置換 P と左列の長さ L が与えられる。未整列の2列から毎回先頭値の小さい方を取得し連結した結果が P となる元の2列を求める。

`unmerge_by_smaller_head(p,left_length)`：分解の具体例または nullopt。

接頭辞記録最大値が現れた位置ごとに区間を切る。区間中の後続値は、もう一方の列の待機する先頭（記録最大以上）より小さいため同じ列から続けて取り出される。従って各区間全体の左右割当を決めればよく、区間長の部分和で $L$ を実現し親を復元する。時間 $O(NL+N)$、空間 $O(N+L)$。[CF1382 D](https://codeforces.com/problemset/problem/1382/D)。

<a id="minimum-l1-priority-group-reranking"></a>

## 二値フラグで順位を分離する順位変化絶対値和の最小化

項目の元順位置換 P と0/1優先フラグが与えられる。全1項目の順位値を全0項目より大きくしたうえで、元順位からの絶対変化和を最小化する新順位置換を求める。

`minimum_l1_priority_reranking(p,priority)`：条件を満たす最適な順位置換。

0グループには小さい順位集合、1グループには残りを割り当てる必要がある。同じグループ内で元順位と新順位をともに昇順対応させれば絶対差の交差を無くせる。元順位の逆写像で2グループの次順位を決めていく。時間・空間 $O(N)$。[CF1622 B](https://codeforces.com/problemset/problem/1622/B)。
