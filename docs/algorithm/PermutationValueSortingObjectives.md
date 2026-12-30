---
title: 区間ソート費用・片側反射・整数加減算による整列
documentation_of: ../../daily/algorithm/PermutationValueSortingObjectives.hpp
---

名前空間 `eez::daily::arrangement`。添字・置換の値は $0$ 始まり（$0,\ldots,N-1$）。公式問題が1始まりなら値・添字を変換する。区間は半開区間。固定の操作条件ごとに別のAPIを提供する。欲しい問題を以下から選ぶ。

~~~cpp
#include "daily/algorithm/PermutationValueSortingObjectives.hpp"
#include <cassert>
using namespace eez::daily::arrangement;
int main() {
    assert(sum_all_subarray_span_sort_costs({3,1,2})==3);
    assert(minimum_positive_reflection_sort_tail({6,3,5,5,2})==10);
    assert(maximize_dot_product_minus_maximum_term(4).score==17);
    assert(minimum_binary_sort_swap_or_delete_cost({1,0})==1000000000000ULL);
}
~~~

<a id="sum-all-subarray-unit-span-sort-costs"></a>

## 全区間の長さ差費用整列コスト総和

整数列 A に対し、連続区間[l,r)の整列費用を r−l−1 とする。各非空部分区間を独立に整列した場合の最小費用を全区間で合計する。

`sum_all_subarray_span_sort_costs(a)`：最小費用総和（64bit）。N≤12000。

整列対象内の各隣接境界を、左最大が右最小より大きい場合に限り最低1回またぐ必要がある。費用はまたいだ境界数。不要な境界で区切ったブロックをそれぞれ整列すれば下界を達成する。全境界iに対し左端lを左へ動かすと左最大は非減少、条件を満たす最初の右端は単調に左へ動く。右側の接頭最小を用い、その境界を必要とする部分区間数を数える。時間 $O(N^2)$、空間 $O(N)$。[CF1827 B1](https://codeforces.com/problemset/problem/1827/B1)。

<a id="minimum-positive-reflection-sorted-tail"></a>

## 軸の片側を 2A[i]−A[j] に置換して正の非減少列にする最小末尾値

正整数列 A で任意の軸位置iを選び、その厳密な左側か右側全要素を $2A_i-A_j$ へ反射できる。全要素正かつ非減少な列にしたときの末尾値の最小を求める。

`minimum_positive_reflection_sort_tail(a)`：最小末尾値（64bit）。

各隣接絶対差dは保存され、接尾辞反射を組み合わせれば各符号を正にできる。全列を2つの軸値について連続反射すると差の2倍の全体平行移動になる。従って $g=\gcd(d_i)$ とすると先頭値は元値と mod 2g で一致し、逆にその剰余類の全整数へ移せる（Bézout）。最小正の先頭値に絶対差総和を足す。g=0なら全要素不変。時間 $O(N\log D)$（Dは最大絶対差）、空間 $O(1)$。[CF2206 H](https://codeforces.com/problemset/problem/2206/H)。

<a id="maximum-permutation-dot-product-minus-largest-term"></a>

## ΣiP[i]−max(iP[i]) を最大化する順列

長さNの置換P（数式は1始まり）について $\sum_i iP_i-\max_i iP_i$ を最大にする置換を求める。

`maximize_dot_product_minus_maximum_term(n)`：最大値と最適置換（返却値は0始まり）。1≤N≤500。

最大項の上限cを1,…,N²で列挙する。各上限内の最大内積は大きいiから順に、残る値で $P_i\le c/i$ の最大を割り当てればよい。最適解の同位置と、大きい候補値を使うより小さい位置を交換しても上限を守れ、内積は減らないため。全cを比較して真の最大項を差し引く。前駆値はパス圧縮で探す。時間 $O(N^3\log N)$（保守上界）、空間 $O(N)$。[CF1859 C](https://codeforces.com/problemset/problem/1859/C)。

<a id="sort-by-rightward-three-index-difference-assignment"></a>

## x<y<z に対する A[x]←A[y]−A[z] による整列構成

整数列 A に対し x<y<z を選び、A[x] を A[y]−A[z] にできる。高々N手で非減少整列する操作列を求める。

`rightward_difference_sort_plan(a)`：(x,y,z) 列、または nullopt（不可能）。中間差の計算には64bitを使用すること。

末尾2項は不変。既に整列済みでなければ、末尾2項が非減少かつ末尾値が非負の場合、他全位置を末尾2項の差にすればよい。末尾値が負の整列結果において変更された最右位置xが存在すると、その最後の代入の右2項は変更されない負の値なので $A_y-A_z>A_y$ となり、整列に矛盾する。時間・空間 $O(N)$。[CF1635 C](https://codeforces.com/problemset/problem/1635/C)。

<a id="minimum-integer-segment-multiplications-to-strict-order"></a>

## 整数区間乗算で狭義昇順最少操作

正整数列 A に対し、任意連続区間の全要素へ同じ任意整数（負・0も可）を掛ける。狭義昇順に必要な最少操作回数を求める。

`min_segment_integer_multiplications_to_strict_order(a)`：最少手数（途中の値域や倍率には上限がない問題）。

負の接頭部と正の接尾部の境界を決める。負側は絶対値が狭義降順、正側は狭義昇順。各負側の違反境界にはその位置で終わる絶対値増大操作が必要で、正側の違反にはその次で始まる増大操作が必要。左右の順序から同じ操作が2境界を担当できない。負部があるならその末尾で終わる符号変更操作も1つ必要（他の費用と独立）。実際に負部全体の符号を変え、各違反位置を接頭/接尾の十分大きい倍率で直せば下界を達成する。零が1個ある解はその零化1手を消し、隣の符号側に含める境界の追加費用を高々1とできるので改善しない。時間 $O(N)$、追加空間 $O(1)$。[CF1861 D](https://codeforces.com/problemset/problem/1861/D)。

<a id="minimum-binary-sort-cost-with-cheap-adjacent-swap"></a>

## 二値整列の隣接交換と一点削除最小費用

二値列 A に対し隣接交換の費用C、一点削除の費用C+1で非減少整列へ変換できる。C>1 のとき最小費用を求める。

`minimum_binary_sort_swap_or_delete_cost(a,swap_cost)`：最小費用（uint64、積が収まること）。既定C=10^12。

残された要素間の転倒数が必要隣接交換数。ある残存要素が2個以上の転倒に関われば、その要素1個削除の方が安い。二値列の転倒グラフは近傍集合が包含関係にあるため、各頂点の次数≤1なら転倒は高々1個。従って交換なしで削除するか、ある元の隣接10を交換して残りを削除するかでよい（1つの残存転倒の間が削除されるなら、そこにある元の隣接10を残し直しても悪化しない）。各分割点について左1数+右0数、または交換対分の2を引いた費用を評価する。時間 $O(N)$、追加空間 $O(1)$。[CF1809 D](https://codeforces.com/problemset/problem/1809/D)。
