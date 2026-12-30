---
title: 順列の操作逆像数・区間並べ替え・比較交換数え上げ
documentation_of: ../../daily/algorithm/PermutationAdvancedProcessQueries.hpp
---

名前空間 `eez::daily::arrangement`。添字・置換の値は $0$ 始まり（$0,\ldots,N-1$）。公式問題が1始まりなら値・添字を変換する。区間は半開区間。固定の操作条件ごとに別のAPIを提供する。欲しい問題を以下から選ぶ。

~~~cpp
#include "daily/algorithm/PermutationAdvancedProcessQueries.hpp"
#include <cassert>
using namespace eez::daily::arrangement;
int main() {
    assert(count_cyclic_window_sort_preimages({0,1,2},3,1)==6);
    ComparatorSortingInputCounter counter(3);
    assert(counter.compare_exchange(0,1)==2);
    auto costs=minimum_fixed_gap_swap_costs({2,1,0});
    assert(costs.count==1 && costs.distance_cost==2);
}
~~~

<a id="count-cyclic-sliding-window-sort-preimages"></a>

## 円環上の固定長区間ソートを K 回行った結果の逆像数

長さ N の置換に対して、開始位置 0,1,… を円環上で進めながら幅 M の連続窓を昇順ソートする操作を K 回行う。到達先 Q を指定し、元の置換の個数を求める。

`count_cyclic_window_sort_preimages(goal,m,steps,mod=998244353)`：正の法 mod での個数。K は64ビット符号なし整数。

窓に残る大きい $M-1$ 個の値をヒープ、残りの $N-M+1$ 個を待ち行列とみなす。1操作は待ち行列の先頭を挿入し、ヒープの最小を待ち行列末尾へ送る。全項を一巡した後は残りの待ち行列が循環するだけなので、回転を戻せば高々 $N-M+1$ 段の逆問題になる。出力された値の記録最大が更新されるたび、逆向きの挿入に $M$ 通りあり、それ以外は1通り。最初のヒープの配置数 $(M-1)!$ を掛ける。整列条件・大小条件に違反すれば0。[ARC149 E](https://atcoder.jp/contests/arc149/tasks/arc149_e)。時間・空間 $O(N)$。

<a id="online-comparator-network-sorted-input-count"></a>

## 比較交換列で整列する入力順列数をオンラインに数える

小さい N に対して、相異なる2位置 i<j の値を大小順に並べ直す比較交換器が順次追加される。各時点で全比較交換を順に実行すると昇順になる置換の数を求める。

`ComparatorSortingInputCounter(n); count(); compare_exchange(i,j)`：N≤15。初期と各追加後の厳密な個数（64ビット）。

閾値ごとに入力を0/1集合に投影し、比較交換後の像を全 $2^N$ 個の集合について更新する。元置換は値の大きい順に追加したビット集合の極大鎖と一対一対応するため、整列する像だけを許す集合DPで個数を求められる。全像のある2位置に逆転が存在しなければその比較交換は省略できる。実際に状態を変えた比較器の個数を $U$ とすると時間 $O(Q+UN2^N)$、空間 $O(N^2+2^N)$。1有効更新ごとに各 N ビット列の反転数の総和が減る。[ARC160 F](https://atcoder.jp/contests/arc160/tasks/arc160_f)。

<a id="minimum-swaps-across-only-correct-positions"></a>

## 内側がすべて固定点である添字対の交換による最小整列費用

置換 P に対し、i<j の厳密な内側の全位置 k で P[k]=k が成立する場合だけ i,j を交換できる。昇順整列に要する最小手数、最小距離費用（各交換 j−i）、および両方を達成する交換列を求める。

`minimum_fixed_gap_swap_costs(p); minimum_fixed_gap_sort(p,move_limit=1000000)`：費用2種（64ビット）と交換列。列の出力上限は move_limit、費用だけのAPIは上限なし。

変位和 $D=\sum_i\lvert i-P_i\rvert$、転倒数 $I$ とすると必要最小手数は $D-I$、距離費用は $D/2$。変位和−転倒数は許可された1交換で高々1減少する。未整列位置を順序集合に保持し、右へ動くべき値と左へ動くべき値が連続している箇所を交換すれば、常に両者の下界を同時に達成する。[ARC225 D](https://atcoder.jp/contests/arc225/tasks/arc225_d)、[ARC225 E](https://atcoder.jp/contests/arc225/tasks/arc225_e)。費用 $O(N\log N)$、手順 $O((N+K)\log N)$、空間 $O(N+K)$（$K$ は最小手数）。

<a id="least-worst-permutation-block-division"></a>

## K 区間に分割した後のブロック順の辞書順最大値を最小化

置換 P を K 個の非空連続区間に分割する。相手は区間の順序を自由に変更して連結列を辞書順最大化する。その最悪結果を辞書順最小にする分割を求める。

`minimum_worst_block_reorder(p,k)`：分割の開始添字 K 個と、その分割での最悪連結列。

各区間の先頭値が相異なるため、相手は先頭値降順に並べる。開始値の最大が $K-1$ 以下にできるなら、必ず小さい $K$ 値の位置を区間始点にする。そうでなければ先頭から減少する始点列を最長にできる位置をセグメント木で追跡する。$K$ 個の減少始点が作れるなら分割前の列が最適。残りを小さい値の始点に割り当てる必要がある場合、BITのk番目取得で最初に辞書順が分岐する位置をできる限り後ろへ送る（同位置ならより多くの減少始点を選ぶ）。[ARC114 F](https://atcoder.jp/contests/arc114/tasks/arc114_f)。時間 $O(N\log N)$、空間 $O(N)$。

<a id="maximum-rearranged-adjacent-xor-pyramid"></a>

## 任意並べ替えと隣接 XOR 縮約を交互に行う最終値最大化

非負64ビット列 A（N≥2）に対して、任意に並べ替えた後で隣接2項の XOR からなる長さ1短い列へ同時に置き換える。残り1項まで繰り返したときの最大値を求める。

`maximum_rearranged_adjacent_xor_pyramid(a)`：最後の1項の最大値。操作列は返さない。

各出力を初期入力の部分集合 XOR として逆向きに追う。長さ $m$ の段で選んだ係数列の境界数だけ、その前段の係数が1になる。自由配置により $N$ が偶数かつ $N\bmod4=2$（$N>2$）の場合の全集合を除き、空集合を含む偶数サイズの係数が最大値計算の候補となる。空集合の値0を含めても、非負最大値は変わらない。偶数部分集合の XOR は $A_i\oplus A_0$ の線形基底の最大値。全集合のみ禁止され、最大値が全集合 XOR と一致した場合は各添字を1つずつ除外して再計算する。[ARC173 E](https://atcoder.jp/contests/arc173/tasks/arc173_e)。ビット幅 $B$ に対して通常 $O(NB)$、最悪 $O(N^2B)$、追加空間 $O(B)$。

<a id="count-arbitrary-pair-maxima-constrained-permutations"></a>

## 任意添字対の最大値を指定した順列の個数

N 項の置換 P に対し、任意の添字対 i,j ごとに max(P[i],P[j])=C を指定する。全制約を満たす置換の個数を数える。

`count_arbitrary_pair_maximum_permutations(n,constraints,mod=998244353)`：可否、正の法 mod での個数と具体例。隣接しない任意の添字対、複数制約を扱う。

各位置の上限を隣接制約の指定最大値の最小で決める。値 $c$ を置ける強制候補は最大値 $c$ を指定する全辺に共通して接続し、上限も $c$ の位置だけで、高々2個。他の強制値の候補とは交わらない。候補数を掛け1例を確定した後、未使用値を降順に処理すると、未確定位置のうち現在値以上の上限があるもの全部が同等の選択肢になる。その数を掛ける。[ARC176 C](https://atcoder.jp/contests/arc176/tasks/arc176_c)。時間・空間 $O(N+M)$（制約数 $M$）。

<a id="range-threshold-shuffle-result-counts"></a>

## 区間内の閾値未満の値だけを並べ替える結果数

整数列 A に対し、各独立クエリ (l,r,x) で区間 [l,r) 内の A[i]<x の位置だけを自由に並べ替える。相異なる結果列の個数を求める。

`range_threshold_shuffle_counts(a,queries,limit=250000)`：各クエリの個数 mod 998244353。既定 N,Q≤250000。

該当個数を $K$、値 $v$ の頻度を $f_v$ とすれば答えは $K!\prod_v(f_v!)^{-1}$。Mo法で区間端を移動し、座標圧縮した値を平方分割して各値ブロックの頻度和と逆階乗の積を維持する。閾値クエリで完全ブロックをまとめて取得する。時間 $O((N+Q)\log(N+Q)+N\sqrt Q+Q\sqrt N)$、空間 $O(N+Q)$。同じ区間の並べ替えを累積する問題ではない。[ABC405 G](https://atcoder.jp/contests/abc405/tasks/abc405_g)。

<a id="kth-mismatch-of-two-periodic-distinct-words"></a>

## 2つの周期的な相異値列でK回目に不一致となる時刻

各周期内で値が相異なる2列 A,B を無限に周期反復する。1始まりの時刻に同じ位置の値を比較し、K 回目に異なる値が現れる時刻を求める。

`kth_periodic_word_mismatch(a,b,k)`：64ビット符号なしの時刻、または不一致なしの nullopt。時刻の型超過は overflow_error。

同じラベルの出現時刻には2つの合同条件が課され、中国剰余定理で最小公倍数 $L$ の周期中の一致時刻を高々1個得る。不一致個数は $L$ から一致数を引いたもの。完全周期を除いて、残りの不一致順位を一致時刻のソート列と二分探索で求める。長さを $N,M$ として時間 $O((N+M)\log(N+M)+\log L\log(N+M))$、空間 $O(N+M)$。[CF1500 B](https://codeforces.com/problemset/problem/1500/B)。
