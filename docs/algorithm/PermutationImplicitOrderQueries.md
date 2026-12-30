---
title: 暗黙辞書順・添字XOR更新・隣接差構成
documentation_of: ../../daily/algorithm/PermutationImplicitOrderQueries.hpp
---

名前空間 `eez::daily::arrangement`。添字・置換の値は $0$ 始まり（$0,\ldots,N-1$）。公式問題が1始まりなら値・添字を変換する。区間は半開区間。固定の操作条件ごとに別のAPIを提供する。欲しい問題を以下から選ぶ。

~~~cpp
#include "daily/algorithm/PermutationImplicitOrderQueries.hpp"
#include <cassert>
using namespace eez::daily::arrangement;
int main() {
    LexPermutationAdvanceRangeSum q(4);
    q.advance(3);
    assert(q.sum(0,2)==2);
    XorIndexRangeSum x({7,4,9,9});
    x.set(1,8); x.swap_halves(1);
    assert(x.sum(1,4)==24);
    assert(kth_label_by_two_adic_order(7,5)==2);
}
~~~

<a id="lexicographic-permutation-advance-range-sum"></a>

## 辞書順を進める長大置換の区間和

長さNの恒等置換から始め、辞書順でdelta番後へ進む更新と、現在置換の区間和照会を行う。累積順位は64bit非負整数に収まるものとする。

`LexPermutationAdvanceRangeSum(n); advance(delta); sum(l,r); at(i)`：rank(), advance(delta), at(i), sum(l,r)。存在しない順位への更新は例外。N≤10^8。

21! は64bit非負整数の最大値より大きいので、どの指定順位でも先頭N−21項は恒等。残りを階乗進法で復元する。更新 $O(B^2)$、区間和 $O(B)$、1点照会 $O(1)$、空間 $O(B)$、$B=\min(N,21)$。0始まりの値の和を返し、1始まりが必要なら区間長を加える。[CF1443 E](https://codeforces.com/problemset/problem/1443/E)。

<a id="xor-index-point-update-range-sum"></a>

## 添字XOR並べ替えと点更新のオンライン区間和

長さ2^Bの整数列に対し、下位kビットを全反転するブロック反転、指定1ビット反転の半ブロック交換、現在の論理位置での点代入を行う。論理順の区間和を求める。

`XorIndexRangeSum(a); reverse_blocks(k); swap_halves(k); set(i,x); sum(l,r)`：reverse_blocks(k), swap_halves(k), set(i,x), sum(l,r)。B≤26、値はint。

現在の置換は元添字とmaskのXORだけで表せる。二分区間木は元順で集計を持ち、論理順での下降時には対応ビットが1なら左右の子を交換して辿る。点代入はi xor maskの葉を更新する。構築・空間 $O(N)$、並べ替え $O(1)$、点変更と区間和 $O(\log N)$。[CF1401 F](https://codeforces.com/problemset/problem/1401/F)。

<a id="maximum-prefix-difference-weighted-inversions"></a>

## 区間和重み付き転倒総和最大の順列

整数列 A が与えられる。長さNの置換 P の転倒対(i,j)に $\sum_{k=i}^{j-1}A_k$ の重みを付け、全転倒の重み総和を最大にする P を求める。

`maximum_prefix_difference_weighted_inversion_permutation(weights)`：最適置換。Aの末尾要素はどの対にも寄与しない。

接頭辞和Sにより(i,j)の重みは $S_j-S_i$。この重みが正の対を全て転倒にし、負の対を全て非転倒にできれば各対の個別上界を達成する。Sの降順で相対順位を割り当てればその通りになり、同値は任意順。時間 $O(N\log N)$、空間 $O(N)$。[CF2222 D](https://codeforces.com/problemset/problem/2222/D)。

<a id="construct-even-window-balanced-permutation"></a>

## 偶数幅の全区間和が均衡する置換構成

N と偶数K（2≤K≤N）が与えられる。幅Kの全連続区間の和が最大でも1しか違わない置換を構成する。

`even_window_balanced_permutation(n,k)`：条件を満たす置換。

添字をKで割った余りごとに連続する値域を割り当て、各クラスは交互に昇順・降順とする。幅Kの窓を1つ進める差は同じ余りの隣接2値の差で、+1と−1が交互に現れる。Kが偶数なので余りの周期境界でも交互性が保たれる。時間・空間 $O(N)$。[CF1927 E](https://codeforces.com/problemset/problem/1927/E)。

<a id="arrange-by-nondecreasing-neighbor-absolute-differences"></a>

## 隣接絶対差を非減少にする並べ替え

整数多重列 A を任意に並べ替え、隣接2項の絶対差の列が非減少になる配置を求める。

`arrange_nondecreasing_neighbor_gaps(a)`：元と同じ多重集合を持つ1つの配置。

値をソートし、中央から左右交互に外側へ進む。各段階で既に取り出した連続範囲の端から反対側さらに1つ外に移動するので、隣接絶対差は包含される値範囲の長さとして減らない。時間 $O(N\log N)$、空間 $O(N)$。[CF1339 B](https://codeforces.com/problemset/problem/1339/B)。

<a id="kth-permutation-label-in-two-adic-order"></a>

## 2進付値と値で昇順ソートした整数の K 番目

1,…,Nを2で割り切れる回数の昇順、同じ場合は値の昇順に並べる。K番目の値を求める。

`kth_label_by_two_adic_order(n,k)`：1始まり順位・1始まり値。N,Kはuint64。

最初のグループは奇数で $\lceil N/2\rceil$ 個。Kがこれを超えるなら、その個数を引き、残る値を全て2で割ると同じ問題になる。該当グループまで反復し、倍率を戻す。時間 $O(\log N)$、空間 $O(1)$。[CF1926 E](https://codeforces.com/problemset/problem/1926/E)。
