---
title: 補完数・複数順位・ジャンプ最短・期待統計
documentation_of: ../../daily/algorithm/PermutationConstrainedOrderOptimization.hpp
---

名前空間 `eez::daily::arrangement`。添字・置換の値は $0$ 始まり（$0,\ldots,N-1$）。公式問題が1始まりなら値・添字を変換する。区間は半開区間。固定の操作条件ごとに別のAPIを提供する。欲しい問題を以下から選ぶ。

~~~cpp
#include "daily/algorithm/PermutationConstrainedOrderOptimization.hpp"
#include <cassert>
using namespace eez::daily::arrangement;
int main() {
    assert(count_derangement_completions({-1,-1,3,2,-1})==2);
    assert(endpoint_extrema_jump_path({0,3,1,2,4})==std::vector<int>({0,4}));
    assert(minimum_inversions_for_globally_bounded_drops({1,2,0},1).swaps==1);
    assert(expected_inversions_after_depth_limited_mergesort(3,1,998244353)==665496236);
}
~~~

<a id="count-derangements-completing-partial-permutation"></a>

## 部分置換の攪乱順列補完数

一部の位置値が指定された置換（−1未指定）に対し、すべての位置iでP_i≠iとなる補完数を求める。

`count_derangement_completions(a)`：個数 mod 10^9+7。N≤3,000,000。

既定の固定点・重複値があれば不可能。欠損位置と欠損値の個数mは同じで、追加固定点が起こり得るのは両集合の共通ラベルc個のみ。j個の固定点を指定した場合残り(m−j)!通りなので、c個の事象の包除で数える。時間・空間 $O(N)$。[CF340 E](https://codeforces.com/problemset/problem/340/E)。

<a id="longest-common-subsequence-of-many-permutations"></a>

## 複数置換の全てに共通する最長部分列

同じ値域を持つK本の置換に対し、全ての置換に共通して現れる最長部分列を求める。

`longest_common_subsequence_many_permutations(p)`：最長部分列の具体例。N≤6000。

1本目の位置順をトポロジカル順に用いる。各値対が全K置換で同じ前後関係なら、その前から後ろへ共通部分列を延長可能。各置換の逆位置表で全条件を調べ、DAG上の最長路DPによって最大長および前駆を求める。時間 $O(KN^2)$、空間 $O(KN)$。[CF463 D](https://codeforces.com/problemset/problem/463/D)。

<a id="expected-inversions-after-repeated-random-reversals"></a>

## 一様ランダム区間反転を反復した期待転倒数

置換Pの全非空連続区間から各回一様に1つ選び反転する。K回反転後の期待転倒数を求める。

`expected_inversions_after_random_interval_reversals(p,steps,work_limit)`：long double期待値。N≤100、既定の演算量上限2×10^8を超える中間ケースは例外。CF513G2の制約対応（G3の全域保証なし）。

各位置対(i,j)の大小符号±1の期待値だけを状態にする。反転後の2位置の元位置を全区間について数え、順序が逆なら負の遷移係数を加える。K回の線形変換後の符号期待値和を転倒数へ戻す。各対の区間[i,j]による符号反転と単点反転1個の恒等寄与は打ち消し合うので、絶対行和は高々1−2/T（T=N(N+1)/2）。一様極限からの誤差上界が10^-12未満なら極限値を直接返してよい。その他は時間 $O((K+1)N^4)$、空間 $O(N^4)$。[CF513 G2](https://codeforces.com/problemset/problem/513/G2)。

<a id="shortest-path-by-subarray-endpoint-extrema"></a>

## 区間両端が区間最小値・最大値のとき移動できる最短経路

置換P上の異なる位置i,jについて、その両端が区間全体の最小値と最大値であるときだけ1手で相互移動できる。先頭から末尾への最短経路を求める。

`endpoint_extrema_jump_path(p)`：最短経路の位置列。長さ−1が手数。

対象区間全体の最小位置と最大位置をx<yとすれば、左端から右端の経路はx,yをこの順に通らなければならない（それぞれを内部に跨ぐ辺は作れない）。x,y間は直接辺がある。よって左端→xとy→右端の部分問題に再帰分割でき、外側へ出る経路は極値位置を越えずに改善できない。区間最小最大を二分木で照会。時間 $O(N\log N)$、空間 $O(N)$。[CF1696 D](https://codeforces.com/problemset/problem/1696/D)。

<a id="minimum-inversions-of-reordering-with-bounded-global-drops"></a>

## 全逆転値差がK以内となる順序へ最小隣接交換

置換Pを隣接交換し、得た列Qの全i<jでQ_i≤Q_j+Kを満たすようにする。最小手数と達成する元位置順を求める。

`minimum_inversions_for_globally_bounded_drops(p,k)`：最小交換数と元位置の置換（順に読むと最適配置）。N≤10000、K≤15、DP状態上限2×10^7。

未配置最小値xが残る限り次の値は[x,x+K]からしか選べない。前線の配置済みビット集合を状態にし、次値vの元位置より前にある未配置要素数を追加費用とする（その全てを追い越すため）。x未満の値は全配置済みなのでFenwick木で基礎費用を求め、前線ビットのpopcountで補正する。xを配置したら連続配置済み分前線を移動。時間 $O(NK\log N+NK2^K)$、空間 $O(N2^K)$。[CF1730 F](https://codeforces.com/problemset/problem/1730/F)。

<a id="minimum-weight-cyclic-permutation-order-relative-to-permutation"></a>

## Σ|Q[i]−P[Q[i+1]]| を最小化する巡回順列

置換Pを参照し、巡回順Qの重み $\sum_i \lvert Q_i-P_{Q_{i+1}}\rvert$（末尾の次は先頭）を最小にするQを求める。

`minimum_cyclic_relative_permutation_weight(p)`：最小重みと巡回順。

巡回順の前者写像Fを考えるとFは単一サイクル置換で、重みはP,FのL1距離。Pのサイクル数をcとすると合成置換のL1は各非自明サイクルの値域幅の2倍以上、任意交換距離も必要なので重み下界は2(c−1)。現在異なるサイクルにある連続値x,x+1を入れ替えれば1成分合体しL1は高々2増える。全ラベル連鎖の隣接対でDSU合体させれば下界達成。Fの逆をたどって巡回順を得る。時間 $O(N\log N)$（DSUの保守上界）、空間 $O(N)$。[CF1685 D1](https://codeforces.com/problemset/problem/1685/D1)。

<a id="expected-inversions-after-depth-limited-mergesort"></a>

## 深さ制限merge sort後の全置換期待転倒数

一様ランダムな長さNの置換に対し、深さ制限dで再帰を止め、残った半列を通常merge（未整列でも先頭比較）する。最終列の期待転倒数を素数法pで求める。

`expected_inversions_after_depth_limited_mergesort(n,depth,prime)`：期待値 mod prime（prime>2N）。d=0は無操作。CF1081Gのルート深さ1始まりKならd=K−1。

再帰葉をbase列とする。各base列は前からの更新最大値を先頭とする連続ブロックに分解され、通常mergeはそれらの先頭最大値の昇順にブロックを連結する。base列内の相対順は不変なので内部期待転倒は長さaならa(a−1)/4。異なるbase列の位置i,j（1始まり）の対では、それぞれの接頭最大値で出力順が決まる。接頭i+j個の全最大が比較対象自身なら逆転なし、それ以外なら対象2値の大小は対称。寄与確率は1/2−1/(i+j)。base葉サイズは高々2種なので、各組の期待値をサイズ和ごとの個数で集計する。時間・空間 $O(N)$。[CF1081 G](https://codeforces.com/problemset/problem/1081/G)。
