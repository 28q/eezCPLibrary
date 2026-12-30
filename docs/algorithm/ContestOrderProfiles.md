---
title: 順位・接頭辞ソート・値の禁止条件付き置換構成
documentation_of: ../../daily/algorithm/ContestOrderProfiles.hpp
---

`eez::daily::arrangement`。位置・置換のラベルは0始まり。最短手数と構成手数を区別する。

~~~cpp
#include "daily/algorithm/ContestOrderProfiles.hpp"
#include <cassert>
using namespace eez::daily::arrangement;
int main() {
    auto a=permutations_with_prefix_maxima({2,2,2}); assert(a && a->greatest[1]==1);
    CollectingNumberRounds r({2,0,1}); assert(r.rounds()==2);
}
~~~

<a id="scheduled-sorts-of-prefixes"></a>

## 指定順の接頭辞昇順・降順ソートを一括処理

各指示 (r,asc) で先頭 r 個を昇順または降順に整列した最終列を求める。

`apply_prefix_sort_schedule(p,ops)`：重複可能な最終列。

後の長い接頭辞が、それ以前の内包ソートを上書きする。単調スタックで右端が減少する操作だけ残し、最長部分の値を1回だけソートする。各操作が最後に触る位置を右から埋め、昇順なら最大、降順なら最小を取り出す。[CF631 C](https://codeforces.com/problemset/problem/631/C)。時間 $O(N\log N+M)$、空間 $O(N+M)$。

<a id="swap-updates-on-collecting-passes"></a>

## 点交換ごとの値の昇順取得に必要な左からの走査回数

置換を左から繰り返し走査し、未収集の最小ラベルだけ拾う。任意の2位置を交換するたびに必要走査回数を求める。

`CollectingNumberRounds(p).swap_positions(i,j)`：初期化後は1回の交換あたり定数時間で回答。

空列は0回。ほかは1に「ラベル $v+1$ が $v$ より左にある組」の数を加えた値。交換するラベルに隣り合う高々4組だけを、重複除去して再測定する。`rounds()` は更新しない問い合わせ。[CSES 2217](https://cses.fi/problemset/task/2217/)。初期時間・空間 $O(N)$、更新・参照 $O(1)$。

<a id="reverse-intervals-with-equal-ends"></a>

## 値が等しい両端の間だけ反転する

各手で両端の値が等しい区間の全体を逆順にする。2列が相互に変形可能か判定する。

`reverse_between_equal_endpoints(a,b)`：到達の必要十分条件。最小回数のAPIではない。

先頭値と、隣接値の**無向**対の多重集合は不変。逆に同じ多重グラフの同じ始点からのオイラー路は、閉じた部分路の反転を繰り返して一致させられる。次に合わせたい辺が逆向きなら直前までの閉路を反転し、同方向だけならその辺をまたぐ閉路を先に反転して帰着する。以降は一致した辺を除いて帰納。[ARC216 E 公式証明](https://atcoder.jp/contests/arc216/editorial/17810)の固定操作部分。時間 $O(N\log N)$、空間 $O(N)$。

<a id="sort-deck-by-reversing-packet-order"></a>

## 連続区間内の順序を保つ区間列反転による順列整列

置換を毎回複数の連続束に区切り、束の順序だけを逆転させて整列する。

`sort_by_reversing_packet_order(p)`：各回2～4束の長さ。非空列で N−1 回以下、最短とは限らない。

未整列なら $x+1$ が $x$ より左にある $x$ がある。$x+1$ から始まる束と、$x$ で終わる束を隣接させて切り、前後の余りも各1束にする。束順を逆にすれば $x,x+1$ がつながる。すでに連続した値を切らないよう $x$ で終わる連続 run 全体を残すため、正しい隣接が毎回1個以上増える。[CF1427 D](https://codeforces.com/problemset/problem/1427/D)。時間 $O(N^2)$、出力込み空間 $O(N)$。

<a id="maximize-colored-swaps-among-shortest-sorts"></a>

## 任意交換の最短整列手順における同色位置交換数の最大化

置換と位置の色に対し、全交換回数を最小化し、その条件下で同色位置間の交換数を最大化する。

`maximize_same_color_shortest_swaps(p,color,cycle_limit=1800)`：最短手数とその中の最高得点。

最短交換は毎回1サイクルを2個に分けるので、初期サイクルごとに独立。各サイクルを円に並べると最短交換の集合は非交差木である。同色辺が同じ左端に重なれば、左端の等しい辺を同色上の鎖に置き換えられる。区間 DP は左端を使わない場合か、同色の $h$ を結んで残る2区間に分ける場合を比較する。[ARC204 B 解説](https://atcoder.jp/contests/arc204/editorial/13679)の剰余色を任意の色へ拡張。長さ $S$ のサイクル中の最大同色個数を $F$ として各 $O(S^2F)$、空間 $O(N+\max S^2)$。長さ上限を超えると `length_error`。

<a id="maximize-after-one-fixed-window-sort"></a>

## 指定長の窓を必ず1つソートして辞書順最大化

置換の連続 K 項を必ず1回昇順にする。得られる最大の列を実現する左端を求める。

`best_fixed_window_sort(p,k)`：最適な窓の0始まり左端。

既に昇順の窓があれば元の列が答え。なければ末尾窓の左端 $s=N-K$ より前は変えない候補だけでよい。$s$ より早く始めるなら、そこから $s$ の手前まで昇順かつその最後の値が窓中の後続より小さい必要がある。このとき変更は $s$ 以降の昇順ソートであり、短いほど辞書順で悪くならない。前方 run と累積最小で最短候補を選ぶ。[ARC165 B 解説](https://atcoder.jp/contests/arc165/editorial/7174)。時間 $O(N)$、置換検査込み空間 $O(N)$。

<a id="extreme-permutations-for-prefix-maxima"></a>

## 接頭辞最大値列を指定した辞書順最小・最大置換

指定の各接頭辞最大値をもつ置換の辞書順最小・最大を求める。

`permutations_with_prefix_maxima(q)`：両極端の置換。矛盾があれば nullopt。

最大が増える位置は強制。停滞位置では、現在の最大未満の未使用値を1つ選ぶ。将来の制限はゆるくなる一方なので、許された最小または最大を今取っても後で残りを使える。2つの順序付き集合で別々に復元する。[CF1506 E](https://codeforces.com/problemset/problem/1506/E)。時間 $O(N\log N)$、空間 $O(N)$。

<a id="maximize-prefix-or-by-reordering"></a>

## 累積ビットOR列を辞書順最大にする並べ替え

非負64ビット整数の列を並べ替え、各接頭辞のORを並べた列を辞書順最大化する。

`maximum_prefix_or_order(a)`：元位置の置換。同じ最大ORを作る順序は任意。

次の OR を最大にする要素を貪欲に取る。同点だった別要素はこの OR の部分集合になり、その後の OR を増やせないので同点選択は影響しない。増加のたびに新しいビットが1つ以上立つため最大64巡で、残りを入力順で追加できる。[CF1742 G](https://codeforces.com/problemset/problem/1742/G)。ビット長 $W=64$ として時間 $O(NW)$、空間 $O(N)$。

<a id="draft-remaining-neighbors-of-strongest"></a>

## 残存最大要素とその左右 K 個以内を削除する交互操作の所属

相異なる値の列から、残存最大要素とその左右の残存要素を各 K 個まで削除する。削除を交互のラベル0,1で記録し、各要素の削除ラベルを求める。

`alternating_priority_neighborhood_draft(priority,k)`：元の各位置のチーム（0または1）。

順位の降順に生存している最大者を選ぶ。元位置上の双方向リンクで左右に進み、選んだ連をまとめて切り離す。一度通った候補は同じ手で消えるので全手を合わせても線形。[CF1154 E](https://codeforces.com/problemset/problem/1154/E)。時間・空間 $O(N)$。

<a id="restore-permutation-from-unordered-triples"></a>

## 連続3項の値集合の多重集合から順列を復元

置換の全長3窓を、窓内・窓間ともに順序を捨てて受け取る。条件を満たすすべての置換を復元する。

`restore_unordered_triple_windows(n,rows)`：復元候補（逆向きも別）。壊れた入力には空集合。

長さ4以上なら出現1回のラベルが両端。片端から選んで最初の窓の残り2項の順を試す。既知末尾2項を含む窓は高々2個で、次に使える未訪問値は高々1個。相異なる $N$ 項が得られればそこに現れる $N-2$ 個の窓も相異なり入力をすべて使う。短い場合は空窓や全6通りも含め別処理。[CF1255 C](https://codeforces.com/problemset/problem/1255/C)。高々6候補、時間 $O(N\log N)$、空間 $O(N)$。
