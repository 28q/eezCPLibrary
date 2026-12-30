---
title: 距離制約付き交換・符号反転・二値列の移動操作
documentation_of: ../../daily/algorithm/ContestPermutationMoves.hpp
---

名前空間 `eez::daily::arrangement`。添字とラベルは0始まり。置換は $[0,N)$ の値を1つずつ含むことを検査する。操作列の返却は、保証に「最短」とある場合だけ最短を意味する。

~~~cpp
#include "daily/algorithm/ContestPermutationMoves.hpp"
#include <cassert>
using namespace eez::daily::arrangement;
int main() {
    auto plan=sort_by_pair_reinsertion({0,3,1,2,4}); assert(plan);
    auto g=gather_ordered_value_prefixes({2,1,0}); assert(g.back().cost==3);
}
~~~

<a id="sort-two-parity-rails"></a>

## 距離2の交換を許して隣接交換数を最小化

置換を距離1と距離2の交換で整列する。距離1の交換だけを数えた回数を最小化する。

`parity_rail_sort(p)`：最少の距離1交換数と全操作。総交換数は最少とは限らない。

添字偶奇が合わないラベルの半分だけ有料交換が必要である。距離2の交換で偶奇各レーンの不一致を前へ詰め、その対を1回ずつ隣接交換する。以後は各レーンを個別に挿入ソートできる。[ARC147 B](https://atcoder.jp/contests/arc147/tasks/arc147_b) の2種の操作。時間・出力込み空間 $O(N^2)$、補助空間 $O(N)$。

<a id="alternate-parity-edge-sort"></a>

## 奇偶を交互に指定される隣接交換で整列

隣接交換の左端は手番ごとに交互の偶奇でなければならない。この規則の下で置換を整列する。

`alternating_parity_swap_sort(p,first=0)`：可否と実行順の左端。初手の偶奇も指定可能。

未確定長 $k\ge5$ では最大要素を末尾へ1つずつ動かす。移動開始の偶奇が合わなければ、同じ偶奇のうちその要素に触らない辺で1手待てる。その後の辺番号は手番とともに反転する。最後の4要素以下は位相込み高々48状態を BFS するので、小さい入力で初手の辺が存在しない場合も厳密に処理できる。[ARC121 C](https://atcoder.jp/contests/arc121/tasks/arc121_c)。時間・出力込み空間 $O(N^2)$。

<a id="reinsert-a-consecutive-pair"></a>

## 隣り合う2要素を組のまま挿し直す

隣接2要素を抜き、順序を保って任意の隙間に挿し直して置換を整列する。

`sort_by_pair_reinsertion(p)`：可否と 2N 回以下の組移動。到着添字は取り除いた後の列で数える。

組を1要素の向こうへ動かすと隣接交換2回なので、奇置換は不可能。左から所定ラベルとその右隣をまとめて挿す。ラベルが末尾なら最後から3・2番目の2要素を末尾へ移して、当該ラベルを末尾から3番目に出してから処理する。最後の2個は偶奇で決まる。[ARC162 B](https://atcoder.jp/contests/arc162/tasks/arc162_b) の $N\le1000$ に対し2000操作以内。時間 $O(N^2)$、空間 $O(N)$。

<a id="slide-two-stones-into-hole"></a>

## 2連空欄へ隣接2要素を移動する列変換

二種類の値と長さ2の空欄1つからなる列に対し、隣接する2要素を順序を保って空欄へ移す操作で指定列にする。

`move_pair_into_double_hole(p,q,start_hole,end_hole,max_states)`：最小手数と各出発位置。上限切れと到達不能は別。

石列には空白を含めない。空白の左端は $[0,N]$ から選び、引数省略時は両方末尾（[ABC361 D](https://atcoder.jp/contests/abc361/tasks/abc361_d)）。1の位置ビット列と空白左端の組を**完全な状態**として BFS する。石数・色数が異なれば不可能。同色配置でも空白の場所は区別する。$N\le20$、デフォルト30万状態。$S$ 状態を探索して期待時間 $O(NS)$・空間 $O(S)$。上限またはサイズ制限に達すると `unknown`、キューを尽くした場合だけ `no`（不変量で確定する不可能も含む）。

<a id="self-offset-permutation-sort"></a>

## 自分の値だけ先の添字と交換して整列

位置 i の要素を (i+p[i]) mod N にある要素と交換できる。この操作だけで置換を整列する。

`sort_by_self_offset(p)`：同じ位置を繰り返し選ぶ回数を圧縮した手順。最短ではない。

円周上で値 $1,2,\ldots,k$ が連続する先頭位置 $s$ を保つ。$s$ を $k$ 回選ぶと、$s$ 上の値が順に $1,2,\ldots,k$ となり、ブロック全体が1つ右へ進む。次の値に隣接するまで繰り返し、最後は0の添字をそろえる。[ARC110 F 公式解説](https://atcoder.jp/contests/arc110/editorial/384)の構成。操作数 $\binom{N}{3}+(N-1)^2$ 以下、$N=100$ でも20万未満。時間 $O(N^3)$、圧縮出力込み空間 $O(N^2)$。無用な巨大出力を避けるため $N>250$ は `length_error`。

<a id="complete-bipartite-swap-distance"></a>

## 二部集合の異なる側の添字間交換による最小整列回数

各添字に二部の所属があり、反対側の位置どうししか交換できない。固定置換を整列する最少回数を求める。

`complete_bipartite_swap_distance(p,side)`：最少回数。二部の片側が空なら初期状態のみ。

非自明な単色サイクル数を $R,B$、全サイクル数を $C$ とする。両側が空でなければ答えは $N-C+2\max(R,B)$。単色サイクルは一度他の色をもつサイクルへ結合しなければほぐせない。赤・青の単色を対にすれば1回の結合で両方を処理でき、残る単色にはもう片側の位置を借りる。混色サイクルは異色間交換で順に単点を切り出せる。通常のサイクル分割数に、各結合とその解消の2手が加わる。[ARC124 D 公式解説](https://atcoder.jp/contests/arc124/editorial/2351)。時間・空間 $O(N)$。

<a id="gather-sorted-all-label-prefixes"></a>

## 0,…,K−1 を昇順の連続区間にする最小隣接交換数（全 K）

置換について、各 K ごとに 0,…,K−1 をこの順の連続区間にする最小隣接交換数をすべて求める。

`gather_ordered_value_prefixes(p)`：各 K の最小回数と最適な左端。K ごと別々の初期状態から解く。

選択されたラベル同士の転倒数と、選択・非選択の境界をまたぐ整列費用は別々に必要で、先に選択要素を集めてから内部を整列すれば両下界を同時に達成。挿入順を $0,1,\ldots$ として元位置の個数・和の Fenwick 木を保ち、新しい最大ラベルの右側選択数を転倒数に加算。選択位置の中央値を $m$、左に $h$ 個あれば最適左端は $m-h$。左右の位置和から集約費用を求める。[CF1268 C](https://codeforces.com/problemset/problem/1268/C)。全 $K$ 合計で時間 $O(N\log N)$、空間 $O(N)$。

<a id="adjacent-swaps-under-lexicographic-bound"></a>

## 辞書順の上界を厳密に下回る最小隣接交換数

元列を隣接交換して、与えられた比較列より辞書順で真に小さくする。

`adjacent_cost_to_beat_lexicographically(p,q)`：可能なら最小回数。重複要素・異なる長さ・空列にも対応。

目標との最初の差の位置を左から仮定する。これより前を一致させるには等値の未使用出現のうち最も左を取るのが常に最安。差を作る位置では許される小さい値の中から元位置が最も左のものを選ぶ。順位別の未使用先頭に対する範囲最小と、生き残った位置の Fenwick 木で左へ抜く費用を出す。元列そのものが比較列の真の prefix になる候補も別に調べる。[CF1616 E](https://codeforces.com/problemset/problem/1616/E)。$L=N+M$ として時間 $O(L\log L)$、空間 $O(L)$。

<a id="least-permutation-consecutive-wide-swaps"></a>

## 離れた位置にある連続値だけを交換して辞書順最小化

値の差が1で、位置の距離が K 以上の2要素だけを交換して得られる辞書順最小置換を求める。

`least_consecutive_value_wide_swaps(p,gap)`：最小の到達置換。単なる添字距離制約ではない。

距離 $K$ 未満の2位置の大小順は不変。逆順位置列を値の昇順に見れば、制約外の隣接対だけを交換する操作なので、その順序制約を満たすすべてのラベル付けが到達可能。現在最大にできる位置（近傍内で自身が最大）のうち一番右から順に大きいラベルを付ける。右端の候補へ最大ラベルを移し途中のラベルを1つ下げても制約を壊さず、辞書順を悪化させない。[AGC001 F 公式解説](https://img.atcoder.jp/agc001/editorial.pdf)。長さ $K$ の各ブロックで候補は1個以下。削除時はそのブロックと両隣の候補だけを範囲最大で再計算する。時間 $O(N\log N)$、空間 $O(N)$。

<a id="anchor-one-occurrence-of-each-symbol"></a>

## 各記号の指定回目の出現位置を固定する

各記号の総個数と、その k 回目を置くべき位置を満たす1本の列を構成する。

`arrange_anchored_occurrences(anchors)`：可否と完成列。各記号の個数・順位は異なってよい。

位置は0始まり、出現順位だけ1始まり。固定位置が衝突すれば不可能。各記号の前側 $k-1$ 個は締切の早い順に、予約されていない最も左の位置へ入れる。締切問題の交換法でこの配置は後側の自由度を減らさない。残った後側は逆向きに、必要開始位置の遅い順で最も右の空きへ割り当てる。[AGC008 D](https://atcoder.jp/contests/agc008/tasks/agc008_d) を異なる個数・順位に一般化。全長 $L$、記号数 $D$ に対して時間 $O(L+D\log D)$、空間 $O(L+D)$。
