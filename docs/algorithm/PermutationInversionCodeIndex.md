---
title: 動的転倒表復元・値域区間・転倒辺交換
documentation_of: ../../daily/algorithm/PermutationInversionCodeIndex.hpp
---

名前空間 `eez::daily::arrangement`。添字・置換の値は $0$ 始まり（$0,\ldots,N-1$）。公式問題が1始まりなら値・添字を変換する。区間は半開区間。固定の操作条件ごとに別のAPIを提供する。欲しい問題を以下から選ぶ。

~~~cpp
#include "daily/algorithm/PermutationInversionCodeIndex.hpp"
#include <cassert>
using namespace eez::daily::arrangement;
int main() {
    OnlineInversionCodePermutation q({0,0,0});
    q.set(1,1);
    assert(q.at(0)==1 && q.at(1)==0);
    assert(count_standard_permutation_subarrays({2,4,1,3,4,2,1,2})==7);
    assert(minimum_different_color_adjacent_sort_cost({3,2,1,2,1},{1,5,2,2,1})==6);
}
~~~

<a id="dynamic-inversion-code-permutation-rank"></a>

## 転倒表点更新と対応置換値の照会

各位置iについて、それより前に大きい値が存在する個数b[i]（0≤b[i]≤i）の列が与えられる。任意の桁を変更し、対応する置換の任意位置の値を照会する。

`OnlineInversionCodePermutation(code,block_size); set(i,x); at(i)`：OnlineInversionCodePermutation(code,B=0); set(i,x), at(i)。置換値0始まり。

先頭i+1項内での位置iの相対順位はi+1−b[i]。後続の位置jが挿入されるとき、その順位以下なら現在順位を1増やす。連続ブロックでこれらの挿入を合成すると、最終順位のうちブロック内挿入で占有された順位の集合を除く順位写像になる。Fenwick木でブロックを逆順再構築し、占有順位hの列をh[i]−iに変換して二分探索で写像を適用する。構築 $O(N\log N)$、点更新 $O(B\log N)$、照会 $O(B+(N/B)\log B)$、空間 $O(N)$。Bは既定で√N。[CF1540 D](https://codeforces.com/problemset/problem/1540/D)。

<a id="count-standard-permutation-subarrays"></a>

## 1..区間長の標準置換である区間の個数

正整数列 A の非空連続区間のうち、長さkのとき値集合がちょうど1,…,kとなる区間の個数を求める。

`count_standard_permutation_subarrays(a)`：個数（64bit）。

標準置換であることは、全値相異なり最大値=長さと同値。各右端の重複なし末尾区間の最左端を先に計算する。二分割統治で境界を跨ぐ区間を数える際、左側最大値が区間最大なら各左端から右端が一意に決まり、右側の接頭最大と重複なし境界で検査できる。右側最大の場合も同様（同値は片側でのみ数える）。時間 $O(N\log N)$、空間 $O(N)$。[CF1175 F](https://codeforces.com/problemset/problem/1175/F)。

<a id="count-permutation-segments-with-endpoint-sum-maximum"></a>

## 両端値和が区間最大値になる区間数

1,…,N の置換 P の長さ2以上の区間のうち、両端の値の和が区間内最大値と一致する区間数を求める。

`count_endpoint_sum_maximum_segments(p)`：個数（64bit）。API置換値は0始まりで、数式では1加える。

最大Cartesian木で各区間最大の位置を一意に担当させる。左右端は最大位置の異なる側にあり、小さい側の全位置を列挙すれば反対側の値は最大値−片方の値で一意。置換の逆位置表で相手が反対側範囲に入るか検査する。各項が小さい側に入る回数は対数回。時間 $O(N\log N)$、空間 $O(N)$。[CF1156 E](https://codeforces.com/problemset/problem/1156/E)。

<a id="sort-by-each-original-inversion-position-swap"></a>

## 元の各転倒対位置をちょうど1回交換して整列

整数列 A の初期転倒対(i,j)全てについて、位置i,jの任意交換をちょうど1度ずつ行う。最終列が非減少になる実行順を構成する。

`sort_by_all_original_inversion_swaps(a,max_output)`：位置交換列。出力手数は初期転倒数I。既定で最大10^7手。

同値を出現順で区別し、小さい値の位置から順に処理する。既処理位置に載る値はそれらの位置順で整列済み。次の値の元位置iより右にある既処理位置だけを右から左へiと交換すると、その値が正しい相対位置へ入り、既処理位置の順序も保つ。使った位置対は初期にiが大きい転倒対そのもの。順序付き集合で右側だけを出力する。時間 $O(N\log N+I)$、空間 $O(N+I)$。[CF1375 E](https://codeforces.com/problemset/problem/1375/E)。

<a id="minimum-different-color-adjacent-swap-cost-to-sort"></a>

## 異色だけ有料の隣接交換で整列する最小費用

各要素に整数値と色があり、隣接交換の費用は同色なら0、異色なら1。値が非減少になる最小総費用を求める。

`minimum_different_color_adjacent_sort_cost(value,color)`：最小費用（64bit）。

値で転倒している要素対は整列までに必ず交差する。異色の転倒対だけが1以上の費用を強制する。安定隣接整列を行えば、初期の厳密な転倒対だけを1回ずつ交差させるため下界を達成できる。従って全転倒数から色ごとの部分列内転倒数を引く。時間 $O(N\log N)$、空間 $O(N)$。[ABC261 F](https://atcoder.jp/contests/abc261/tasks/abc261_f)。
