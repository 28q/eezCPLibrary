---
title: 二分探索一交換・接頭バブル・辞書順位と補完計数
documentation_of: ../../daily/algorithm/PermutationSearchAndRankCounts.hpp
---

名前空間 `eez::daily::arrangement`。添字・置換の値は $0$ 始まり（$0,\ldots,N-1$）。公式問題が1始まりなら値・添字を変換する。区間は半開区間。固定の操作条件ごとに別のAPIを提供する。欲しい問題を以下から選ぶ。

~~~cpp
#include "daily/algorithm/PermutationSearchAndRankCounts.hpp"
#include <cassert>
using namespace eez::daily::arrangement;
int main() {
    assert(binary_search_hit_counts_after_one_swap(4)==std::vector<std::uint64_t>({0,0,3,3,0}));
    assert(add_lexicographic_permutation_ranks({0,2,1},{0,2,1})==std::vector<int>({1,0,2}));
    assert(sum_inversions_of_lexicographic_prefix({1,0})==1);
    assert(count_partial_permutation_pairs_by_swap_distance({0,-1,-1},{-1,1,-1})==std::vector<std::uint32_t>({1,2,1}));
}
~~~

<a id="binary-search-hit-count-histogram-after-one-swap"></a>

## 一交換した昇順列で二分探索が成功する値数分布

長さNの恒等置換の全位置対(i,j)をそれぞれ1回交換した列を考える。各列で普通の中点二分探索が成功する値がK個である位置対数をK=0,…,Nについて求める。

`binary_search_hit_counts_after_one_swap(n)`：成功値数別の64bitヒストグラム。N≤10^7。

昇順時の二分探索木を考える。交換したi<jが祖先子孫関係なら、失敗数は距離j−i。各祖先について左右部分木区間の全距離へ範囲加算する。非祖先なら、失敗するのはiの右部分木、jの左部分木、i,j自身で、最小共通祖先の左右に選んだ2点の部分木幅分布の畳み込みになる。中点分割木では各深さの部分木サイズは高々2種類であり、部分木サイズ別の出現数・左右幅の疎なヒストグラムを再利用する。時間 $O(N+\log^3 N\log\log N)$（疎mapの保守上界）、空間 $O(N+\log^2 N)$。[CF2203 F](https://codeforces.com/problemset/problem/2203/F)。

<a id="count-permutations-with-prefix-bubble-round-distributions"></a>

## 各接頭辞のバブル整列回数分布制約を満たす置換数

置換の各非空接頭辞を左から右の隣接逆転交換反復で整列する必要掃引数を考える。各(k,l,r)制約が掃引数≤kの接頭辞数を[l,r]に制限するとき、全条件を満たす置換を数える。

`count_prefix_bubble_round_constraints(n,constraints)`：個数 mod 998244353。N≤3,000,000、M≤3000。

位置別先行大値数の独立な転倒表bに対し、接頭辞の掃引数はそのbの最大（各掃引で非零桁が1減る）。「個数≥l」は先頭l桁への上限、「個数≤r」は先頭r+1桁の最大がkを超える条件になる。上限制約を位置ごとの階段状の上限にまとめ、下限制約を時刻・閾値とも昇順になるよう冗長条件を除く。最初に違反する下限制約を一意に分けてDPし、その時刻までの選択数積から先行違反の寄与を引く。階乗と冪乗で階段の積をまとめる。時間 $O(N+M^2(\log N+\log p))$、空間 $O(N+M)$（p=998244353）。[CF2146 F](https://codeforces.com/problemset/problem/2146/F)。

<a id="add-lexicographic-permutation-ranks-mod-factorial"></a>

## 順列の辞書順位の和 mod N! に対応する順列

同じ長さの置換P,Qの0始まり辞書順順位を足し、法N!で剰余を取った順位の置換を求める。

`add_lexicographic_permutation_ranks(a,b)`：辞書順位和を表す長さNの置換。巨大階乗の整数表現は不要。

各位置の残り値中の相対順位が辞書順順位の階乗進法の桁となる。Fenwick木で残り小値数を調べながら桁へ変換し、右から基数1,2,…,Nで繰り上げ加算する。最上位繰り上がりを捨てればN!での剰余。その桁を残存値のk番目選択で置換に戻す。時間 $O(N\log N)$、空間 $O(N)$。[CF501 D](https://codeforces.com/problemset/problem/501/D)。

<a id="sum-inversions-over-lex-prefix-permutations"></a>

## 辞書順閾値以下の全置換転倒数総和

指定置換Pを辞書順で超えないすべての長さN置換の転倒数を求め、その総和を計算する。

`sum_inversions_of_lexicographic_prefix(p)`：総和 mod 10^9+7。

最初にPと異なる位置iで、残り値中の順位がPより小さいd[i]通りの値を選ぶ。それ以前の寄与は固定、iでの転倒寄与総和は0〜d[i]−1の和、残りm値は任意置換で転倒数総和 $m!m(m-1)/4$。この区分は互いに素で全辞書順真小の置換を覆う。P自身の転倒数も加える。階乗進法の桁はFenwick木で取得。時間 $O(N\log N)$、空間 $O(N)$。[CF396 D](https://codeforces.com/problemset/problem/396/D)。

<a id="count-paired-partial-permutation-completions-by-swap-distance"></a>

## 二つの部分置換補完の任意交換距離分布

2本の部分置換P,Q（−1は未指定）の全補完対に対し、PからQへの無制限の任意二点交換による最少手数がちょうどkとなる対の個数を全kについて求める。

`count_partial_permutation_pairs_by_swap_distance(a,b)`：各k=0,…,N−1の個数 mod 998244353。N≤400。

両方既知のラベルをP位置→Q位置の辺にすると道と閉路の集合になる。閉路数は固定。各道を縮約すると、道末端がPのみ既知の集合Aから道先端がQのみ既知の集合Bへは繋げられない。この禁止辺の包除でk本を仮固定すると残る自由接続はm−k成分上の順列となる。仮固定閉路に重みxを付けて、各閉路重みを1+(x−1)と展開する。区別された閉路の頂点t個はA∩Bから選び、上昇階乗 $(x-1)^{\overline t}$、残るk−t辺はA,Bの残りから部分マッチングを選ぶ。自由接続は $x^{\overline{m-k}}$。これらを符号付き多項式として積和し、両方未指定のラベル割当階乗を掛け、サイクル数を交換距離N−サイクル数へ写す。時間 $O(N^3)$、空間 $O(N^2)$。[CF715 E](https://codeforces.com/problemset/problem/715/E)。

<a id="count-permutations-by-unit-position-displacements"></a>

## 位置値の絶対差1となる個数別置換数

長さNの置換について、位置と値の絶対差が1になる位置数k別に置換個数を求める。

`count_unit_displacement_permutations(n)`：k=0,…,Nの個数 mod 10^9+7。N≤4000。

許容セル $(i,i\pm1)$ の二部グラフはN頂点の道2本。道でj本の辺を互いに端点を共有せず選ぶ個数は $\binom{N-j}{j}$。2本道分のrook多項式を畳み込み、係数r_jに残り(N−j)!を掛けると、j個の条件を指定して満たすペア数。二項包除でちょうどk個を数え上げる。時間 $O(N^2)$、空間 $O(N)$。[CF285 E](https://codeforces.com/problemset/problem/285/E)。
