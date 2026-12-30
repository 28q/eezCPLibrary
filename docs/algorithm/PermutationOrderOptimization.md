---
title: 同時並べ替え・区間反転の辞書順位・部分列最適化
documentation_of: ../../daily/algorithm/PermutationOrderOptimization.hpp
---

名前空間 `eez::daily::arrangement`。添字・置換の値は $0$ 始まり（$0,\ldots,N-1$）。公式問題が1始まりなら値・添字を変換する。区間は半開区間。固定の操作条件ごとに別のAPIを提供する。欲しい問題を以下から選ぶ。

~~~cpp
#include "daily/algorithm/PermutationOrderOptimization.hpp"
#include <cassert>
using namespace eez::daily::arrangement;
int main() {
    auto z = minimum_consecutive_value_span({1,2,0,3},2);
    assert(z && z->width==1);
    auto r = ranked_single_reversal({0,2,1},4);
    assert(r && r->permutation==std::vector<int>({1,2,0}));
}
~~~

<a id="minimum-span-of-consecutive-permutation-labels"></a>

## 連続したK個の値を含む最短位置区間

置換 P と K に対し、連続した K 個の値を含む区間で最短のものを求める。

`minimum_consecutive_value_span(p,k)`：位置差幅、連続値の始点、半開位置区間。K が範囲外なら nullopt。

値の逆写像を $pos$ とする。連続する $K$ 値の位置を全て含む最短区間の端は $pos$ の窓内の最小・最大で決まる。単調デック2本で全窓の幅を最小化する。[ABC352 D](https://atcoder.jp/contests/abc352/tasks/abc352_d)。時間・空間 $O(N)$。

<a id="max-two-lis-common-column-order"></a>

## 二列を同時に並べ替えてLIS長和最大

2つの置換 A,B に対し、同一の列順に並べ替えたときのそれぞれの狭義LIS長の合計を最大化する。

`maximum_common_column_lis_sum(a,b)`：最大合計とそれを実現する元の列番号の順。

任意の列順で選んだ2本のLISの共通列は、A と B の両方で値が昇順である。その共通部分の最大長は A を昇順に並べたときの B のLIS長 $L$。2本の和は集合和の上界 $N$ を足した $N+L$ 以下。その A の昇順で等号を得る。[ARC149 B](https://atcoder.jp/contests/arc149/tasks/arc149_b)。時間 $O(N\log N)$、空間 $O(N)$。

<a id="divisible-two-permutation-subsequence"></a>

## 倍数条件の二順列部分列の最長対応

2つの置換 P,Q に対し、双方から同長の部分列を選ぶ。各対応で Q[j]+1 が P[i]+1 の倍数となる最大長を求める。

`longest_divisible_permutation_subsequence(p,q)`：選んだ元位置ペア列（長さが最大長）。両添字は狭義増加。

P の各値 $x$ に対応できる Q 側位置を倍数列挙で得る。同じ P 位置の候補は Q 位置降順で連結すると、狭義LISは同グループから高々1個しか選べない。連結列のLISを親ポインタ付きで復元する。対応候補数 $M=\sum_{x=1}^{N}\lfloor N/x\rfloor=O(N\log N)$。時間 $O(N\log^2 N)$、空間 $O(N\log N)$。[ARC133 B](https://atcoder.jp/contests/arc133/tasks/arc133_b)。

<a id="ranked-single-reversal-result"></a>

## 区間反転1回の全結果中で辞書順K番目

置換の全非空区間をそれぞれ一回反転した N(N+1)/2 本を辞書順に並べたとき、0始まり rank 番目を求める。

`ranked_single_reversal(p,rank)`：順位の置換と対応する区間、範囲外なら nullopt。同じ結果も区間ごとに数える。

初めて変わる位置 $l$ は反転区間の左端、その新しい値は右端 $r$ の元値。元列より小さくなる結果は $l$ 昇順・新値昇順、大きくなる結果は $l$ 降順・新値昇順。間には長さ1の反転結果が $N$ 本ある。各 $l$ で右側の小値・大値の個数を Fenwick 木で数えて区間グループを特定し、同グループ内順位から右端を選ぶ。[ARC160 A](https://atcoder.jp/contests/arc160/tasks/arc160_a)。時間 $O(N\log N)$、空間 $O(N)$。
