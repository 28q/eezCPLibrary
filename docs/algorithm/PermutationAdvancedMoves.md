---
title: 逆転対交換・閾値付き交換・挿入による順列変換
documentation_of: ../../daily/algorithm/PermutationAdvancedMoves.hpp
---

名前空間 `eez::daily::arrangement`。添字・置換の値は $0$ 始まり（$0,\ldots,N-1$）。公式問題が1始まりなら値・添字を変換する。区間は半開区間。固定の操作条件ごとに別のAPIを提供する。欲しい問題を以下から選ぶ。

~~~cpp
#include "daily/algorithm/PermutationAdvancedMoves.hpp"
#include <cassert>
using namespace eez::daily::arrangement;
int main() {
    assert(arbitrary_inversion_swaps_reachable({2,1,0},{0,1,2}));
    auto r = minimum_capacity_guarded_sort({2,3,1,0},{3,4,8,6},{5,3,1,3});
    assert(r && r->size()==3);
    auto h=position_valued_insertion_history({0,1,0});
    assert(h && h->size()==3);
}
~~~

<a id="arbitrary-inversion-only-swap-reachability"></a>

## 逆転対 i<j, P[i]>P[j] の任意交換による到達判定

2置換 P,Q が与えられる。i<j かつ現在 P[i]>P[j] の任意位置交換だけで Q にできるか判定する。

`arbitrary_inversion_swaps_reachable(p,q); arbitrary_inversion_swap_plan(p,q,move_budget=1000000)`：到達判定。手順版は reachable・complete・交換列（予算超過は reachable=true, complete=false、途中までの列）。

必要十分条件は全prefix・値閾値で $P$ の閾値以下の要素数が $Q$ 以下であること（強Bruhat順序）。交換はこの差を改善する。各prefixを追加するたび2つの値suffixの加減算を行い、最小値が負にならないか検査する。十分性：先頭から一致させ、最初の不一致で $P_i>Q_i$。右の最初の $Q_i\le P_j<P_i$ と交換すると、間のprefixにこの値域のP項が存在しないため全閾値条件が保たれる。これを繰返して $Q_i$ に到達する。判定時間 $O(N\log N)$、空間 $O(N)$。手順出力は $K$ 手に対し $O(N\log N+NK)$、手数最小の保証なし。

<a id="capacity-fatigue-permutation-sort"></a>

## 位置・値ごとの不等式制約付き任意交換整列

置換 P と位置ごとの整数 A[i]、値ごとの整数 B[x] に対し、両端それぞれで B[P[i]]<A[i] を満たす2位置だけを交換して昇順にする。

`minimum_capacity_guarded_sort(p,cap,weight)`：可否と最短任意交換列。

初期状態で不一致かつ参加できない位置があれば不可。残りは耐荷重の小さい位置から、自分の正しい値を持つ未確定位置と交換する。一時的に相手へ渡る荷重は小さい耐荷重側で持てていたので相手でも持てる。確定位置は二度と使用しないので最後に疲れても問題ない。各交換は置換サイクルを1本増やし、$N-\#cycles$ 手の下界を達成。[ARC111 C](https://atcoder.jp/contests/arc111/tasks/arc111_c)。時間 $O(N\log N)$、空間 $O(N)$。

<a id="inverse-position-valued-insertion"></a>

## 長さが増える列への位置 j・値 j の挿入列復元

空列から、現在の位置 j に値 j を挿入する操作を繰り返す（0始まり）。指定列と一致する手順を求める。

`position_valued_insertion_history(goal)`：時系列の挿入位置、または nullopt。

逆操作で取り除けるのは値が現在位置と一致する項。全項について値が現在位置以下であることは必要。最も右の一致項を消すと、それより右は不等号が狭義だったので位置が1減っても必要条件を保つ。左端は必ず値0なので、一致項が尽きない。値−位置の最大と最右位置を遅延セグ木で管理し、削除後のsuffixに1加える。[AGC032 A](https://atcoder.jp/contests/agc032/tasks/agc032_a)。時間 $O(N\log N)$、空間 $O(N)$。

<a id="equal-endpoint-left-rotation-reachability"></a>

## 両端値が等しい区間の単位左回転で一致

整数列 A,B に対し、値が等しい両端 i<j の区間を左に1個回す操作を何度でも行い、A を B に一致できるか判定する。

`equal_endpoint_left_rotations_reachable(a,b)`：厳密な可否（最小手数は求めない）。

逆操作では隣接した同値の片方をさらに左へ動かせる。A,B を右から照合し、Bの同じ値の連続部分から余分な出現を保留できる。Aの次の値はBの次の値との直接一致を優先し、できなければ保留同値で満たす。この選択は右側での一致を失わず、保留は合法な逆操作で左へ移せるので必要十分。[CF1672 D](https://codeforces.com/problemset/problem/1672/D?mobile=false)。時間 $O(N\log N)$、空間 $O(N)$（値ごと保留数）。

<a id="least-permutation-disjoint-swaps-budget"></a>

## 各添字高々1回かつ任意交換高々 K 回の辞書順最小置換

置換 P と K に対し、任意の2位置を高々 K 回交換する。各位置は交換に高々一度しか使えない。

`least_permutation_disjoint_swap_budget(p,k)`：辞書順最小の置換と合法な交換列。

左から未使用位置を見て、その位置を改善できる未使用の最小値があれば交換する。最初の違いを小さくすることは残りのどんな選択にも優先し、その最小値との交換は一意。両位置を確定して候補集合から消す。既に最小なら交換しなくてよい。時間 $O(N\log N)$、空間 $O(N)$。

<a id="minimum-arbitrary-swaps-lex-bound"></a>

## 辞書順上界を厳密に下回る最小任意交換

2置換 P,Q が与えられる。P の任意2位置交換で、辞書順で厳密に Q 未満となる最小回数を求める。

`minimum_arbitrary_swaps_below_lex_bound(p,q)`：最少手の交換列と結果、または nullopt。

最初の不一致の前は Q のprefixと一致する必要がある。元トークン位置から確定先への部分写像を有向辺で考える。成分は有向道・閉サイクルで、必要最小交換数は辺数から閉サイクル数を引いた値。未確定位置 $i$ から後続する道の終点が持つトークンで閉路にすれば追加0手、その他の未使用値なら追加1手。prefixを1項伸ばすときも始終点を更新できる。各位置で Q より小さい値を使える最少費用を比較し、最適prefixと末尾値を通常交換で復元する。時間 $O(N\log N)$、空間 $O(N)$。

<a id="minimum-arbitrary-swaps-to-alternate-classes"></a>

## 二値列を任意交換で交互列にする最小回数

0と1の列を任意の2位置の交換によって交互列にする。最初のビットは自由。

`minimum_binary_alternating_arbitrary_swaps(a)`：最短任意交換の位置対列、または nullopt。

先頭のビットを固定すると全目標が決まる。各交換は異なる種類の2不一致位置を直すことができ、全不一致数の半分が下界。誤って0の位置・誤って1の位置をそれぞれ列挙し、数が同じなら一対一に交換して達成する。2種類の先頭を比較する。[LC1864](https://leetcode.com/problems/minimum-number-of-swaps-to-make-the-binary-string-alternating/)。隣接交換ではなく任意位置。時間・空間 $O(N)$。

<a id="weighted-end-or-arbitrary-reinsertion-sort"></a>

## 任意位置・先頭・末尾の値別移動費用による最小整列費用

置換に対し値ごとに任意位置・先頭・末尾に移動する3つの非負費用 A,B,C が与えられる。昇順整列の最小費用を求める。

`minimum_weighted_reinsertion_sort(p,any,front,back)`：最小費用と動かさずに残す値の増加列。

一度も移動しない値は元の列の増加部分列。最初の固定値より小さければ任意移動か先頭移動の安い方、最後より大きければ任意移動か末尾移動の安い方を使える。2固定値の間に入る動値は任意移動が必要。固定値 $i$ を末尾とするDPを値の昇順で処理し、前の固定値 $j<i$ かつ $pos(j)<pos(i)$ から区間の $A$ 費用和を追加する。累積和と位置セグ木の最小値で集約し、親を保存する。[ABC201 F](https://atcoder.jp/contests/abc201/tasks/abc201_f)。時間 $O(N\log N)$、空間 $O(N)$、費用は64ビット。

<a id="minimum-inversion-stable-interleaving"></a>

## 二列の相対順序を保つマージでの最小転倒数

2つの整数列 A,B を各列内部の順序を変えずに混ぜ、最終列の転倒数を最小化する。

`minimum_inversion_stable_merge(a,b,cell_budget=10000000)`：最小転倒数と各出力位置がB由来かのフラグ。既定DPセル予算10000000。

内部転倒数は不変。DPの状態 $(i,j)$ はA,Bから使った項数。次のA項を置くと既に置いたBのそれより大きい項との転倒が増える。Bを置く場合も同様。各行を走査するとこれらの個数を累積更新できる。最小遷移の親フラグで混ぜる順を戻す。時間 $O(NM+N\log N+M\log M)$、空間 $O((N+1)(M+1))$。空配列も可。
