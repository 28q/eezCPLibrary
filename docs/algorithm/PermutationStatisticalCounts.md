---
title: 最短操作回数分布と部分置換の期待転倒数
documentation_of: ../../daily/algorithm/PermutationStatisticalCounts.hpp
---

名前空間 `eez::daily::arrangement`。添字・置換の値は $0$ 始まり（$0,\ldots,N-1$）。公式問題が1始まりなら値・添字を変換する。区間は半開区間。固定の操作条件ごとに別のAPIを提供する。欲しい問題を以下から選ぶ。

~~~cpp
#include "daily/algorithm/PermutationStatisticalCounts.hpp"
#include <cassert>
using namespace eez::daily::arrangement;
int main() {
    assert(sum_shortest_equal_prefix_suffix_sorts(1,998244353)==9);
    assert(count_bitonic_permutations_with_two_entries(3,0,1,0,2)==1);
    auto x=count_exact_transposition_outcomes(3,2);
    assert(x==std::vector<std::uint32_t>({1,3,3}));
}
~~~

<a id="sum-shortest-prefix-suffix-sorts-over-all-permutations"></a>

## 全置換で指定長の接頭辞・接尾辞ソート最短手数総和

長さ 3N の置換を、長さ 2N の接頭辞または接尾辞を昇順ソートする2種類の操作だけで整列する。全置換について最小手数の総和を求める。

`sum_shortest_equal_prefix_suffix_sorts(n,mod)`：3N より大きい素数 mod での総和。N≤10^6。

全置換は3手以内で整列できる。0手は1個、1手以内は $2(2N)!-N!$（両操作共通は中央N項のみ未整列）。先に接頭辞ソートする2手以内の条件は最小N値が先頭2N位置にあることなので、その個数は $(2N)!^2/N!$。逆順操作と共通の個数は $N!^3\sum_{a=0}^N\binom Na^2\binom{N+a}N$（最初のN位置の最小値群の個数をaとする）。包除原理で2手以内を数え、総数の3倍から高々0,1,2手の各個数を引く。時間・空間 $O(N)$。[CF1768 E](https://codeforces.com/problemset/problem/1768/E)。

<a id="count-bitonic-permutations-with-two-fixed-entries"></a>

## 2位置の値が指定された厳密山型置換数

2位置 i,j の値をそれぞれ x,y と指定する。最大値まで厳密増加し、その後厳密減少する置換（両側非空）の個数を求める。

`count_bitonic_permutations_with_two_entries(n,i,j,x,y)`：個数 mod 1000000007。添字・値0始まり。

最大値未満の値を左上り側へ選ぶ部分集合が置換を一意に決める。指定の各値が左右どちらに所属するかを高々4通り調べる。左側の指定位置はそれ未満の選択数、右側なら未選択数、最大値の位置なら全選択数を強制する。この接頭辞個数制約の隙間を二項係数で数えて掛け、片側が空の解を除く。時間・空間 $O(N)$。[CF1763 D](https://codeforces.com/problemset/problem/1763/D)。

<a id="expected-random-inversion-swaps-to-binary-sort"></a>

## ランダム逆転対交換で二値列を整列する期待操作数

二値列 A が与えられる。毎回 i<j を一様に選び、逆転していれば交換する（逆転していなくても1試行と数える）。整列までの試行回数の期待値を求める。

`expected_random_binary_sort_attempts(a)`：期待値 mod 998244353。

0の個数をZ、先頭Z項にある1の個数をbとする。これが1減る試行は先頭の誤った1と後半の誤った0を交換するときだけなので確率 $b^2/\binom N2$。各bでの幾何待ち時間の期待値を足すと $\binom N2\sum_{i=1}^b i^{-2}$。時間 $O(N)$、空間 $O(b)$。[CF1753 C](https://codeforces.com/problemset/problem/1753/C)。

<a id="count-outcomes-after-each-exact-arbitrary-swap-count"></a>

## 全手数ごとに任意交換で到達する置換数

初期恒等置換から任意2位置の交換を厳密に j 回行う。j=0,…,K のそれぞれで到達できる相異なる置換の個数を求める。

`count_exact_transposition_outcomes(n,k,mod=1000000007)`：各個数の素数 mod（mod>2K）。N≤10^9、K≤200。

置換の最小交換数がdなら、非固定点数sは高々2d。長さsの固定点無し置換で最小交換数dの個数は、循環の新項挿入または2サイクル形成で $F(s,d)=(s-1)(F(s-1,d-1)+F(s-2,d-1))$。元のN位置からs個選んで掛ける。厳密j回の到達にはd≤jかつ同じ偶奇が必要十分（2回の同じ交換で調整、N≥2）。時間・空間 $O(K^2)$。[CF1516 E](https://codeforces.com/problemset/problem/1516/E)。

<a id="expected-inversions-in-random-partial-permutation-completion"></a>

## 部分置換を一様補完したときの期待転倒数

各値0,…,N−1が高々1回指定され、未指定を−1とした部分置換を与える。残る値の全補完を等確率として期待転倒数を求める。

`expected_partial_permutation_inversions(a)`：期待値 mod 998244353、不正な部分置換は nullopt。

指定済み同士は通常のBIT転倒数。穴同士は大小が半々なので各対の寄与1/2。指定値xと穴の対は、穴が左なら未使用の大きい値数、右なら小さい値数を全穴数で割った確率。未使用値の接頭辞個数と穴の左右個数でまとめて加算する。時間 $O(N\log N)$、空間 $O(N)$。[CF1096 F](https://codeforces.com/problemset/problem/1096/F)。
