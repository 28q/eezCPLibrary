---
title: 交換列・巡回シフト・逆置換の時系列クエリ
documentation_of: ../../daily/algorithm/PermutationScheduledTransformations.hpp
---

名前空間 `eez::daily::arrangement`。添字・置換の値は $0$ 始まり（$0,\ldots,N-1$）。公式問題が1始まりなら値・添字を変換する。区間は半開区間。固定の操作条件ごとに別のAPIを提供する。欲しい問題を以下から選ぶ。

~~~cpp
#include "daily/algorithm/PermutationScheduledTransformations.hpp"
#include <cassert>
using namespace eez::daily::arrangement;
int main() {
    OmittedSwapIntervalIndex index(3,{ {0,1},{1,2} });
    assert(index.position(0,0,1)==0);
    InverseSwapPermutation p({2,0,1});
    p.invert();
    assert(p.value_at(0)==1);
}
~~~

<a id="swap-schedule-omitted-interval-index"></a>

## 交換操作列の区間省略後の指定要素の位置

時系列順の任意位置交換列 S に対し、操作番号の半開区間 [l,r) を省略して適用した後の初期要素 x の最終位置を求める。

`OmittedSwapIntervalIndex(n,swaps); position(token,l,r)`：OmittedSwapIntervalIndex(n,swaps) を構築。position(token,l,r) が最終位置。

prefixを進めると各交換は2トークンの現在位置だけを変えるため、時刻付き変更列を各トークンに記録する。suffixの位置写像も逆から交換を付加するたび2位置の値だけ変わるので同様。省略問は時刻 $l$ のprefix位置と、時刻 $r$ からのsuffix写像を2回二分探索して合成。前処理時間・空間 $O(N+Q)$、質問 $O(\log Q)$。

<a id="rotation-inversions-all-fixed-strides"></a>

## 固定長 K の巡回シフトで到達する最小転倒数（全 K）

重複可の整数列に対し各 K=1,…,N を固定する。K 個だけ左回転する操作を繰り返して得られる最小転倒数を全 K について求める。

`minimum_rotation_inversions_all_strides(a)`：result[K−1] がその歩幅の最少転倒数。

全回転の転倒数は、先頭値を末尾へ送るたび「それより大きい値の個数−小さい値の個数」だけ増える。固定歩幅 $K$ の到達回転量は $\gcd(N,K)$ の倍数。各約数について該当回転量の最小値を集計し、全 $K$ に割り当てる。計算量は $O(N\log N+\sum_{d\mid N}N/d)=O(N\log N)$、空間 $O(N)$。[CF Gym 105498 E](https://codeforces.com/gym/105498/problem/E)。

<a id="max-position-matches-cyclic-offset"></a>

## 円環一回回転で位置一致を最大化

同じラベルの二置換の一方を任意量だけ周期左回転し、一致する位置の個数を最大化する。

`maximum_cyclic_permutation_matches(p,q)`：最大一致数と左回転量。

各目標位置 $i$ の値は P に一度だけ現れる。その元位置との差を法 $N$ で取ると、その位置が一致する回転量は一意である。回転量ごとの票数の最大とその場所を求める。座席移動の総距離を小さくする目的とは異なる。時間・空間 $O(N)$。

<a id="lexicographic-pair-swap-subrange"></a>

## 辞書順位置ペア列の一部分だけ交換

全位置組 i<j を辞書順列挙し、その0始まり半開区間に属する交換を順に列へ適用する。

`apply_lexicographic_pair_swap_interval(a,l,r)`：N² 個の交換列挙なしで求めた最終列。

第1添字が同じ1群の交換をすべて実行すると、そこから末尾までのsuffixの右回転1回と等しい。連続して $K$ 群をすべて実行すると、最後の $K$ 要素を逆順に先頭へ出し、残りの順番を保つ。境界の2部分群だけは個別に処理し、中間の完結群は一括回転・逆転。時間・空間 $O(N)$。[ABC253 G](https://atcoder.jp/contests/abc253/tasks/abc253_g)。

<a id="nondecreasing-prefix-bubble-inversion-profile"></a>

## 接頭辞長が非減少なバブルソート1パス後の転倒数

置換 P と非減少の接頭辞長列を与える。各接頭辞の隣接対を左から右へ順に1回ずつ比較交換し、その直後の転倒数を求める。

`nondecreasing_prefix_bubble_inversions(p,lengths)`：各操作後の転倒数。prefix長は0〜N、降順の指定は例外。

各元要素について初期の大きい先行要素の個数 $d_i$ を数える。prefixに初めて含まれるまでは位置も転倒関係も変わらず、一度含まれれば非減少prefixなので後の全操作に含まれる。左から右の1掃引では大きい先行要素が残る各要素がちょうど1個と交換される。従って活性化時刻から $d_i$ 回だけ全転倒数を1減らす。活性要素数を開始・終了イベントで管理する。[ARC181 D](https://atcoder.jp/contests/arc181/tasks/arc181_d)。時間 $O(N\log N+Q)$、空間 $O(N+Q)$。

<a id="inverse-and-point-swap-permutation"></a>

## 逆置換化と点交換をオンライン処理

置換の全体を逆置換にする操作と2位置の交換を逐次処理する。任意時点の各値・位置・全置換が必要。

`InverseSwapPermutation(p); invert(), swap_positions(i,j)`：InverseSwapPermutation。invert(), swap_positions(i,j), value_at(i), position_of(x), current()。

置換と逆写像を常に対で保存する。どちらを現置換とするかのフラグを反転すれば全体逆写像化となり、2位置交換では現置換の2項と逆写像の対応2項だけを変える。構築時間・空間 $O(N)$、1操作・1照会 $O(1)$。current() は参照なので全値コピーは $O(N)$。[ABC470 D](https://atcoder.jp/contests/abc470/tasks/abc470_d)。

<a id="interval-extrema-position-swap"></a>

## 各区間の最小最大値の位置だけ交換

置換と区間列が与えられる。各指定区間の現在の最小値の位置と最大値の位置を交換する。

`IntervalExtremaSwapPermutation(p); swap_extrema(l,r)`：IntervalExtremaSwapPermutation。swap_extrema(l,r) は2位置または nullopt（長さ<2）。current() は現置換。

値の最小・最大を同時に集約するセグ木と値の位置逆写像を持つ。区間の両極値を取得した後にその2位置だけを交換して2葉を更新する。極値を書き込む区間更新ではなく、2個の既存値の置換。構築 $O(N)$、1操作 $O(\log N)$、空間 $O(N)$。[ABC476 E](https://atcoder.jp/contests/abc476/tasks/abc476_e)。
