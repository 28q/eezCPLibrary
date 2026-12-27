---
title: 動的添字制約・剰余制約による整列可否
documentation_of: ../../daily/algorithm/PermutationDynamicSortability.hpp
---

名前空間 `eez::daily::arrangement`。添字・置換の値は $0$ 始まり（$0,\ldots,N-1$）。公式問題が1始まりなら値・添字を変換する。区間は半開区間。固定の操作条件ごとに別のAPIを提供する。欲しい問題を以下から選ぶ。

~~~cpp
#include "daily/algorithm/PermutationDynamicSortability.hpp"
#include <cassert>
using namespace eez::daily::arrangement;
int main() {
    DynamicXorIndexSortThreshold x({2,1,0});
    assert(x.minimum_threshold()==2);
    assert(x.assign(2,3)==1);
    DynamicDirectionalNeighborSortability d({1,0,2},"LRL");
    assert(!d.sortable() && d.flip(0));
}
~~~

<a id="dynamic-minimum-xor-index-sorting-threshold"></a>

## 添字XOR制約付き交換で整列可能な最小閾値の点更新

整数列 A に対して、添字 i,j の XOR が K 以下の2位置だけを自由に交換できる。点代入クエリごとに昇順整列を可能にする最小 K を求める。

`DynamicXorIndexSortThreshold(a); minimum_threshold(); assign(i,value)`：初期の閾値と点更新後の閾値。

$2^b\le K<2^{b+1}$ のとき、同じ高位ビットを持つブロック内だけが交換グラフの連結成分になる。各ブロック独立ソートで整列できるかはブロック境界の最大値・最小値の大小で決まる。完全二分木の各節に区間最小・最大と内部で必要な閾値を保持し、左右の逆転があれば区間半長の2冪を採用する。時間 構築 $O(N)$、更新 $O(\log N)$、照会 $O(1)$、空間 $O(N)$。[CF2247 D2](https://codeforces.com/problemset/problem/2247/D2)。

<a id="maximum-value-gap-threshold-sort"></a>

## 値差が閾値以上の交換で整列できる最大閾値

整数列 A の相異なる2位置にある値 x,y の絶対差が K 以上の場合のみ交換できる。非減少に整列可能となる最大 K を求める。

`maximum_value_gap_sort_threshold(a)`：最大 K（64ビット）、既に整列済みなら無制限を表す nullopt。

差がK以上の任意交換グラフは全最小値・全最大値を基点とする。値xに辺があるのは $\max(x-\min A,\max A-x)\ge K$ のときで、その全頂点は同じ連結成分に入る。それ以外は動けないため、整列結果と異なる全位置の現在値が非孤立であることが必要十分。最小の許容差を取る。時間 $O(N\log N)$、空間 $O(N)$。[CF2187 A](https://codeforces.com/problemset/problem/2187/A)。

<a id="subarray-perfect-with-one-distance-two-shortcut"></a>

## 距離2の交換を一度だけ追加しても最短整列が短縮しない区間

置換 P の区間 [l,r) に対し、隣接交換だけで整列する最短手数に比べて、距離2の交換を1手だけ使える場合に厳密に短縮できるかを問い合わせる。

`DistanceTwoSortShortcutIndex(p); perfect(l,r); shortcut_improves(l,r)`：perfect は短縮不可、shortcut_improves は短縮可。

距離2交換で転倒数を3減らせるのは3項が厳密降順のとき。降順3部分列が存在すれば、両端に挟まれた余計な値を転倒数を減らす隣接交換で移動させ、その3項を隣接化できる。逆に降順3部分列がない列は転倒除去だけで3逆転を作れず、逆転を増やす隣接交換をした場合は距離2交換による2手の節約を相殺する。各中点の直前大・直後小の最寄り添字を単調スタックで求め、区間内の3部分列存在を接尾辞最小で判定する。構築・空間 $O(N)$、照会 $O(1)$。[CF2138 B](https://codeforces.com/problemset/problem/2138/B)。

<a id="dynamic-independent-modular-addition-sortability"></a>

## 剰余加算で整列できるかを点更新と加算幅クエリで判定

法 M 内の剰余列 A を保持する。各項に独立して任意回数 K を mod M で加算できるとき、非減少にできるか問い合わせる。点代入は永続、整列操作自体は各照会独立。

`DynamicModularAdditionSortability(a,modulus); assign(i,value); sortable(k)`：点更新と可否照会。K≥0、M≤10^9。

$g=\gcd(K,M)$ とすると各値はmod g の剰余類内を自由に移動できる。最小可能な非減少列を左から作ると、剰余列の下降1回ごとに g の倍数部分を1増やす。下降数が $M/g$ 未満であることが必要十分。Mの全約数に対する下降数を保持し、点代入では隣接2組だけ更新する。約数数 $\tau(M)$ に対し構築 $O(\sqrt M+N\tau(M))$、更新 $O(\tau(M))$、照会 $O(\log M+\log\tau(M))$、空間 $O(N+\tau(M))$。[CF2123 G](https://codeforces.com/problemset/problem/2123/G)。

<a id="dynamic-directional-neighbor-swap-sortability"></a>

## 左右矢印の更新ごとに隣接交換整列の可否を判定

置換 P と各位置の方向 L/R が与えられる。L の位置では左隣、R の位置では右隣との交換が許可される。矢印を反転する各更新後、P の昇順整列可否を求める。

`DynamicDirectionalNeighborSortability(p,direction); sortable(); flip(i)`：sortable と flip(i) の真偽。端の外向き矢印は交換なし。

境界 i で P の先頭 i+1 項が最小 i+1 値でないなら、その境界を跨ぐ交換が必須。逆に必須の全境界が開いていれば各連結成分内ソートで達成できる。境界が閉じるのは方向が L,R のときだけなので、閉じた必須境界の個数を保持する。構築・空間 $O(N)$、1更新と照会 $O(1)$。[CF2030 D](https://codeforces.com/problemset/problem/2030/D)。
