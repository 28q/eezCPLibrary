---
title: ブロック・方向付き回転・サイクル選択の最適化
documentation_of: ../../daily/algorithm/PermutationStructuralOptimization.hpp
---

名前空間 `eez::daily::arrangement`。添字・置換の値は $0$ 始まり（$0,\ldots,N-1$）。公式問題が1始まりなら値・添字を変換する。区間は半開区間。固定の操作条件ごとに別のAPIを提供する。欲しい問題を以下から選ぶ。

~~~cpp
#include "daily/algorithm/PermutationStructuralOptimization.hpp"
#include <cassert>
using namespace eez::daily::arrangement;
int main() {
    assert(minimum_cut_reorder_edit_cost({1,2},{2,1},1).cost==1);
    assert(minimum_directional_rotation_sort({2,0,1},20,30).cost==20);
    assert(minimum_adjacent_mountain_swaps({0,2,1}).count==0);
}
~~~

<a id="minimum-cut-reorder-and-point-edit-cost"></a>

## 区間分割並べ替えと値変更の最小合計費用

整数列 A,B が与えられる。A を任意位置で分割（1切断あたり C）しブロックを任意順に連結する操作と、1項に整数を加える操作（絶対値の費用）で B を実現する最小費用を求める。

`minimum_cut_reorder_edit_cost(a,b,cut_cost)`：最小64ビット費用 cost と元 A の半開区間の並べる順 block_order。N≤22、入力値絶対値・C≤10^15。

最終ラベル順の中に残らない元の隣接境界を各1回は切る必要がある。その最終順を連続な元区間へ分解すれば1回の分割で再現可能。点変更費用は最終対応の差の絶対値でよい。既に割り当てた元位置集合 $S$ をDP状態とし、連続未使用区間を次の B の位置に対応させる。全状態で候補区間の個数は $\sum_{d\ge1}(N-d+1)2^{N-d}=O(N2^N)$ なので時間 $O(N2^N)$、空間 $O(2^N)$。[ABC328 G](https://atcoder.jp/contests/abc328/tasks/abc328_g)。

<a id="minimum-direction-priced-unit-rotation-sort"></a>

## 左右の単位区間回転に異なる費用を設定した最小整列費用

置換 P と非負費用 A,B が与えられる。任意の区間を1つ左に回すと A、右に回すと B が掛かるとき、昇順整列の最小費用を求める。

`minimum_directional_rotation_sort(p,rightward_cost,leftward_cost,limit=5000)`：最小費用 cost と一度も自分を抜き出さない値の増加部分列 unmoved_values。N≤5000、費用≤10^12。

一度も直接移さない値を固定列とすると増加部分列になる。連続する固定値 $u<v$ の間に来るべき値で、初期位置が $u$ より左なら右移動、$v$ より右なら左移動が必要。両固定位置の間なら安い方でよい。安い方向の全要素をまずその方向で目標ギャップの端へ移す（右移動なら値の降順、左なら昇順）。残りは反対側の固定境界の外にあった値なので、逆方向の挿入で正しくできる。各固定値を終点としたDPと2次元累積個数で遷移費を計算する。時間・空間 $O(N^2)$。 [AGC032 D](https://atcoder.jp/contests/agc032/tasks/agc032_d)。

<a id="maximize-hamming-by-cycle-choices"></a>

## 各位置で恒等写像か指定置換を選ぶ二置換の最大ハミング距離

2置換 P,Q が与えられる。各位置 i で i または P[i] を選んで置換 A を、i または Q[i] で置換 B を作る。A,B の異なる位置数を最大化する。

`maximum_cycle_choice_hamming_distance(p,q)`：最大距離 distance と実現する2置換 first,second。

置換を保つためには同じ非自明サイクル内ではすべて P の値を選ぶか、すべて恒等値を選ぶかに限る。P側の選択を $x$、Q側の選択を反転した変数 $z$ とする。両値が非恒等で等しければ一致損失は $x\ne z$、異なれば $(x,z)=(0,1)$ のみ。片側が恒等なら1変数の損失、両恒等なら定数。これらは単位容量の有向辺として最小カットに載る。最大距離は N から最小一致数を引き、残余到達性で置換を復元する。頂点・辺数 $O(N)$、既存Dinic法の一般最悪時間 $O(N^3)$、空間 $O(N)$。[AGC038 F](https://atcoder.jp/contests/agc038/tasks/agc038_f)。

<a id="minimum-adjacent-swaps-to-mountain-order"></a>

## 隣接交換で山型置換にする最短

置換 P を隣接交換し、最大値までは狭義増加、以後は狭義減少となるようにする。最大値の位置を自由または指定した場合の最小交換数を求める。

`minimum_adjacent_mountain_swaps(p,peak_position=nullopt)`：最小64ビット count と最適な山型置換 mountain。端の山も可。

小さい値の順に山の左端または右端へ置くと、最大値以外は必ずどちらかに置かれる。未確定列における現在値より左の数と右の数がそれぞれの費用で、他の確定済みの値を除く状態はどちらに移しても同じ。位置自由なら各項の安い側、山頂位置固定なら左に置く個数が決まるので左右費用差の小さい順に選ぶ。Fenwick木で費用を求める。時間 $O(N\log N)$、空間 $O(N)$。

<a id="minimum-arbitrary-swaps-to-cyclic-sorted-order"></a>

## 任意交換で恒等置換の巡回シフトにする最小回数

置換 P を任意2位置の交換で、昇順置換のいずれかの循環回転にする。回転位置を選んだ最小交換数と手順を求める。

`minimum_circular_arbitrary_sort(p,cell_budget=100000000)`：回転目標の先頭値 shift と最短交換列 swaps。既定 N²≤100000000。

目標が先頭 $s$ の循環昇順なら対応写像は $i\mapsto(P_i-s)\bmod N$ で、最少任意交換数は N からサイクル数を引いたもの。全 s でサイクル数を直接調べて最小値を選び、その目標に通常の任意交換最短構成を行う。時間 $O(N^2)$、空間 $O(N)$。隣接交換での切れ目選択とは異なる。

<a id="equalize-via-permutation-additions"></a>

## 各回に 1,…,N の順列を加算して全項を等しくする可否

整数列 A が与えられる。各手で 1,…,N の置換を選んで全項に加算する。この操作を繰り返して等値化できるか判定し、可能な場合は操作列を求める。

`equalize_by_permutation_additions(a,witness_cells=10000000)`：1始まり加算順位列の列、または nullopt。既定出力要素数10000000、超過は length_error。最短保証なし。

各加算で総和は $N(N+1)/2$ 増えるので総和の N における剰余が0にできることが必要。Nが偶数なら剰余N/2も1手で0にできる。整数平均を確保した後、ある置換とその補数置換を加えると全項の増分は同じ。補数置換中の連続順位を2位置で交換すれば、その2位置間に追加の単位移送を作れる。平均に対する不足量が $D$ なら高々 $2D+1$ 手。時間・出力要素数 $O(N(D+1))$、補助空間 $O(N)$。[ARC159 C](https://atcoder.jp/contests/arc159/tasks/arc159_c)。

<a id="minimum-parity-changes-under-partial-permutation-fill"></a>

## 隣接する値の偶奇の変化数を最小化する部分順列補完

欠損値 −1 を含む長さ N の部分置換が与えられる。欠けた値を補完し、隣接2値の偶奇が異なる位置の個数を最小化する。

`minimum_parity_change_completion(a,cell_budget=20000000)`：最少変化数 changes と実現する置換 permutation、固定値重複なら nullopt。既定DPセル予算20000000。

欠損位置に置く値は、偶数と奇数のどちらを選んだかだけで費用が決まる。使用済み偶数の不足分の個数と直前の偶奇を状態にし、欠損数から使用済み奇数も分かる。実現可能な不足個数を超えない遷移で偶奇変化を最小化し、親から偶奇を戻して任意の未使用同偶奇値を入れる。欠けた偶数の個数を E とすると時間・空間 $O(N(E+1))$。[CF1287 C](https://codeforces.com/problemset/problem/1287/C)。
