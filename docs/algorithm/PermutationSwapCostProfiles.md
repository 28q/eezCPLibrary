---
title: 境界費用・符号変更・連続区間転倒集計
documentation_of: ../../daily/algorithm/PermutationSwapCostProfiles.hpp
---

名前空間 `eez::daily::arrangement`。添字・置換の値は $0$ 始まり（$0,\ldots,N-1$）。公式問題が1始まりなら値・添字を変換する。区間は半開区間。固定の操作条件ごとに別のAPIを提供する。欲しい問題を以下から選ぶ。

~~~cpp
#include "daily/algorithm/PermutationSwapCostProfiles.hpp"
#include <cassert>
using namespace eez::daily::arrangement;
int main() {
    assert(minimum_increasing_edge_price_adjacent_sort({2,1,0},{1,2})==4);
    assert(infinite_identity_swap_inversions({ {4,2},{1,4} })==4);
    assert(minimum_signed_inversions_with_equal_magnitudes({2,1}).inversions==0);
    assert(count_middle_excisions_under_inversion_budget({1,3,2},1)==3);
}
~~~

<a id="minimum-sort-cost-by-nondecreasing-adjacent-edge-prices"></a>

## 非減少の境界価格付き隣接交換で整列最少費用

整数列Aと、各隣接位置間の非負・非減少価格Cが与えられる。隣接交換のたびその位置間価格を払い、Aを非減少整列する最少費用を求める。

`minimum_increasing_edge_price_adjacent_sort(a,prices)`：最少費用（uint64、溢れは例外）。

元位置iの要素より左にある大値の個数b_iだけ、その要素は最低左へ動かなければならない。境界価格が非減少なので、元位置からb_i回連続して左へ動く価格和が下界（途中の右移動は下げられない）。値の降順（同値は右から）に正位置へ右移動させる整列手順なら、各値の右移動以前に左へ動く回数はちょうどb_i、しかもその間に右移動しない。よって下界を全要素で同時達成する。転倒プロファイルと価格接頭辞和で計算。時間 $O(N\log N)$、空間 $O(N)$。[ARC194 B](https://atcoder.jp/contests/arc194/tasks/arc194_b)、[公式解説](https://atcoder.jp/contests/arc194/editorial/12408)。

<a id="infinite-identity-finite-swap-inversion-count"></a>

## 無限恒等列の有限位置交換後の転倒数

1,2,…という無限恒等列上で有限個の位置交換を実行した後の転倒数を求める。

`infinite_identity_swap_inversions(swaps)`：64bit転倒数、溢れは例外。交換位置1始まりuint64。

一度でも交換される位置だけを座標圧縮し、そこでの置換転倒数を求める。他位置tは値tのままなので、交換位置iの最終値vとの転倒はtがiとvの厳密な間にある場合のみ。個数は元座標差から圧縮順位差を引いたもの。未交換同士の転倒はない。時間 $O(Q\log Q)$、空間 $O(Q)$。[CF540 E](https://codeforces.com/problemset/problem/540/E)。

<a id="maximum-subarray-sum-after-bounded-arbitrary-swaps"></a>

## 高々K任意位置交換で最大区間和を最大化

整数列Aの任意二位置交換を高々K回行った後、非空連続区間の最大和として到達可能な最大値を求める。

`maximum_subarray_sum_after_bounded_arbitrary_swaps(a,k)`：最大区間和（64bit）。N≤600。

目標区間を固定すると、区間内外同士で交換する以外の手は和に影響しない。内側の最小値と外側の最大値を順に高々Kペア交換し、改善する場合だけ行うのが最適（交換法）。全区間を列挙し、全位置の値順ソートから内外の候補を両端走査で選ぶ。時間 $O(N^3)$、空間 $O(N)$。[CF425 A](https://codeforces.com/problemset/problem/425/A)。

<a id="minimum-signed-array-inversions-with-equal-magnitudes"></a>

## 絶対値重複を許す符号反転で転倒数最少

任意整数列Aに対し、任意の項を−1倍できる。符号変更後の転倒数最小と達成列を求める（同じ絶対値、0も可）。

`minimum_signed_inversions_with_equal_magnitudes(a)`：最小転倒数と符号を決めた64bit列。N≤5000。

絶対値が異なる2値では大きい絶対値側の符号だけで転倒が決まる。各値の正符号費用は後ろの厳密小絶対値数、負符号費用は前の厳密小絶対値数。同絶対値の正非零群では先行正・後続負のみが転倒となるため、各群を元位置順に走査し正符号採用済み個数を状態としたDPで最適な符号を復元する。0群は内部転倒なし。時間 $O(N^2)$、空間 $O(N^2)$。[CF351 E](https://codeforces.com/problemset/problem/351/E)。

<a id="count-middle-excisions-under-inversion-budget"></a>

## 中間除去後転倒予算内となる両端組数

整数列Aについて、非空接頭辞[0,l+1)と非空接尾辞[r,N)（l<r）だけを残す。残り列の転倒数がK以下となる(l,r)の個数を求める。中間除去が空でもよい。

`count_middle_excisions_under_inversion_budget(a,budget)`：個数（64bit）。

lを増やすと同じrでの転倒数は非減少、rを増やすと非増加。各lで条件を満たす最小rは単調なので尺取り法。残した接頭辞と接尾辞に別々のFenwick木を持ち、要素追加・削除時の転倒数差は前の大値個数+後ろの小値個数。一度条件を満たせば右側の全rが可。時間 $O(N\log N)$、空間 $O(N)$。[CF220 E](https://codeforces.com/problemset/problem/220/E)。
