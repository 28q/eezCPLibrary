---
title: 制約付き順列順位・全順列統計・区間内剰余順の安定並べ替え
documentation_of: ../../daily/algorithm/PermutationRestrictedRankStatistics.hpp
---

名前空間 `eez::daily::arrangement`。添字・通常の置換は $0$ 始まり。算術述語 API では明記された値開始番号に従う。区間は半開区間。操作規則を以下から選ぶ。

~~~cpp
#include "daily/algorithm/PermutationRestrictedRankStatistics.hpp"
#include <cassert>
using namespace eez::daily::arrangement;
int main() {
    assert(sum_run_counts_over_index_permutations({1,2,1})==14);
    GcdRestrictedPermutationInversionSum sum(3);
    assert(sum.specify(1,3)==3);
    SmallInversionDescentPermutationIndex x;
    assert(x.count(7,3,1)==12);
    DisjointReversalRankIndex idx({0,1,2},1);
    assert(idx.count()==3 && idx.at(2,0)==1);
    assert(rolling_residue_window_shuffle_indices(6,4,2)==std::vector<int>({0,2,3,4,1,5}));
}
~~~

<a id="sum-run-counts-over-index-permutations"></a>

## 全添字置換における極大同値連続区間数の総和

重複を許す整数列Aが与えられる。N!通りの添字置換を区別し、並べ替えた列の極大同値runの個数を全置換で合計する。

`sum_run_counts_over_index_permutations(a)`：総和 mod 998244353。空列は0。

run数はNから等しい隣接辺数を引いた値。各値の頻度fにつき、一つの隣接辺がその値となる有向添字対はf(f−1)通り、残りは(N−2)!通り。全辺分を加えて $N!N-(N-1)!\sum_v f_v(f_v-1)$。時間 $O(N\log N)$、空間 $O(N)$。 [CF 2293 D](https://codeforces.com/problemset/problem/2293/D)。

<a id="dynamic-gcd-restricted-permutation-inversion-sum"></a>

## gcd(P[i]+1,N) の指定を追加する全順列の転倒数総和

初期未指定の各位置に、後から一度ずつ $\gcd(P_i+1,N)=g$ を指定する。条件を満たすすべての置換について転倒数の総和を各更新後に求める。

`GcdRestrictedPermutationInversionSum(n).specify(i,g)`：`specify(i,g)` は更新後の総和、`ways()` は補完数、共にmod 998244353。N≤2×10^6。

値1,…,N−1の各GCDクラスは写像x→N−xで集合を保つ。値N以外の任意位置対の大小はこの反転で等確率となり、転倒期待寄与は全体で(N−1)(N−2)/4。最大値Nは固定済みなら右側位置数、未固定なら未指定位置上の平均右側数を加える。可行置換数は余り枠階乗と各クラスの順列数の積で、新指定ごとにクラス余り数÷総余り枠を乗ずる。初期化 $O(N\log N)$、更新・照会 $O(1)$、空間 $O(N)$。 [CF 2226 F](https://codeforces.com/problemset/problem/2226/F)。

<a id="count-permutations-by-small-inversion-and-descent-count"></a>

## 転倒数と下降箇所数を同時指定した巨大N置換数

長さNの全置換のうち、転倒数がK、隣接下降箇所数がDである置換数を求める。

`SmallInversionDescentPermutationIndex().count(n,k,d)`：mod 998244353。$0\le N<998244353,0\le K\le11$、D≥0。

置換を初期値域が閉じる最短接頭から直和分解する。非自明な直和既約成分の転倒グラフは連結であり、長さsなら少なくともs−1転倒なのでs≤K+1。小転倒のみを選ぶ列挙で既約成分の(長さ,転倒,下降)を集計し、DPで非自明成分の総長L、個数r、二統計を結合する。残るN−L個の長さ1成分の挿入方法は $\binom{N-L+r}{r}$ 通り。K上限11の固定前計算、照会 $O(K^2)$、DP空間 $O(K^4)$。 [CF 1671 F](https://codeforces.com/problemset/problem/1671/F)。

<a id="ranked-disjoint-reversal-results-under-length-budget"></a>

## 互いに素な区間反転の長さ費用制限下の辞書順位照会

置換Pで添字が重ならない区間を複数選び各区間を反転する。費用は選んだ区間ごとの長さ−1の和、予算C以下。実現可能な重複しない列を辞書順に並べ、順位から逆変換を求める。

`DisjointReversalRankIndex(p,budget)`：`count()`、`unrank(rank)`（反転区間群）、`at(rank,position)`（値）。rankは0始まり、N≤30000、0≤C≤4。

各位置で単独保持または長さ2以上の反転タイルを選び、残り費用で接尾個数をDPする。置換の値は相異なるためタイルの先頭値で辞書順の分岐順が決まる。単独保持を反復する場合の順位区間は包含関係なので、分岐前の累積個数を持ち二分探索で長い無変更部分を飛ばす。前計算 $O(N(C+1)^2)$、各照会 $O(C\log N+C^2)$（C≤4）、空間 $O(N(C+1))$。 [CF 1470 E](https://codeforces.com/problemset/problem/1470/E)。

<a id="rolling-residue-window-stable-shuffle"></a>

## 各窓の添字剰余安定並べ替えを左から適用

長さNの列の全長Kの窓を開始位置昇順に見て、窓内の0始まり添字をDで割った剰余の小さい順へ安定に並べ替える。全窓を処理した最終列を求める。

`rolling_residue_window_shuffle_indices(n,k,d)`：元添字順 `rolling_residue_window_shuffle_indices` または任意型の最終列 `rolling_residue_window_shuffle`。1≤D≤K≤N。

K点の並べ替え写像fを作り、先頭排出後の左シフトと合成する固定置換gを得る。K点バッファをgのサイクルごとに管理すれば、t回後の各論理添字の物理位置はサイクル上の−tオフセットで直読可能。先頭排出セルには新規要素を入れ、最後の窓はf順に全排出する。時間・空間 $O(N+K)$。 [CF 484 C](https://codeforces.com/problemset/problem/484/C)。
