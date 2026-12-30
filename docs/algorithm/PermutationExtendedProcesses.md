---
title: 固定位置循環・全方向バブル・ラベル移動
documentation_of: ../../daily/algorithm/PermutationExtendedProcesses.hpp
---

名前空間 `eez::daily::arrangement`。添字・置換の値は $0$ 始まり（$0,\ldots,N-1$）。公式問題が1始まりなら値・添字を変換する。区間は半開区間。固定の操作条件ごとに別のAPIを提供する。欲しい問題を以下から選ぶ。

~~~cpp
#include "daily/algorithm/PermutationExtendedProcesses.hpp"
#include <cassert>
using namespace eez::daily::arrangement;
int main() {
    assert(fixation_times_after_unfixed_rotations({1,0,2})==std::vector<int>({1,1,0}));
    assert(binary_inversions_after_bubble_sweeps({1,1,0,0},"10")==std::vector<std::uint64_t>({4,2,1}));
    GlobalXorSwapMaxSubarray q({-1,2});
    assert(q.flip(0)==2);
}
~~~

<a id="fixation-times-under-unfixed-index-rotation"></a>

## 非固定点の値だけを巡回シフトする各添字の固定時刻

置換 P で P[i]=i でない全位置を並べ、各時刻でその位置列の値を同時に右へ単位循環させる。一度正位置になれば以後は固定し、各位置が初めて確定する時刻を求める。

`fixation_times_after_unfixed_rotations(p)`：各位置の固定時刻（最初から固定なら0）。

円環を2倍に展開する。位置sの値は目標t（s以上の最初のt）まで移動するが、途中の位置jが先に固定されればその位置を飛ばす。未固定値同士の順序は追い越されないため、jの値の元位置をj以前へ展開したuがsより後ろならjが先に固定される。従って時刻は区間 $(s,t]$ で $u\le s$ となる点数。sを昇順に走査してBITへ点を追加する。時間 $O(N\log N)$、空間 $O(N)$。[CF1896 E](https://codeforces.com/problemset/problem/1896/E)。

<a id="binary-inversion-profile-under-bidirectional-bubble-sweeps"></a>

## 左右指定の全列バブル掃引の各段階転倒数

二値列 A と方向列 S が与えられる。1なら左から右、0なら右から左へ全隣接辺を1回ずつ走査し、逆転対を交換する。初期と各全列掃引後の転倒数を求める。

`binary_inversions_after_bubble_sweeps(a,sweeps)`：Q+1 個の転倒数（64ビット）。

各0より前にある1の個数を非減少列cとして表す。左からの掃引では各正のcが1減り、右からの掃引ではc全体が右へ1ずれて先頭に0が入る。これらは可換。左掃引f回、右掃引g回後の転倒数はcの先頭 $Z-g$ 項の $\max(c_i-f,0)$ の和。非減少性を利用して正項の左端と右端を動かし、接頭辞和で計算する。時間 $O(N+Q)$、空間 $O(N+Q)$。[CF2259 F](https://codeforces.com/problemset/problem/2259/F)。

<a id="max-subarray-after-global-index-xor-swaps"></a>

## 添字XORの全対応交換後の最大区間和

長さ 2^B の整数列 A に対し、各クエリで指定ビット k の異なる位置 i と i xor 2^k を全て同時交換する。各時点の空区間を許した最大連続区間和を求める。

`GlobalXorSwapMaxSubarray(a,bit_limit=18); flip(k); maximum_sum(); maximum_for_mask(mask)`：初期・更新後の最大和または任意XOR maskの照会。既定B≤18、上限24。

位置置換はmaskのXOR合成で表される。各二分区間で下位ビットmaskごとの総和・最大接頭辞和・最大接尾辞和・最大区間和を保持する。上位ビットの有無に応じて左右の要約を正順または逆順で連結する。各深さの要約数はN個なので構築 $O(N\log N)$、空間 $O(N)$、更新と照会 $O(1)$。[CF1716 E](https://codeforces.com/problemset/problem/1716/E)。

<a id="minimum-whole-label-moves-to-ends-sort"></a>

## 同じ値の全出現を先頭か末尾へ動かす最小整列

整数列 A でラベル x を選び、その全出現をまとめて先頭または末尾へ移す。非減少整列に必要な最小手数を求める。

`minimum_whole_label_end_sort_plan(a)`：最小操作列。各操作は値と前後方向。

最後まで移動しないラベルは、整列後に連続する値クラスの区間をなし、その元出現もラベル昇順で完全に分離している必要がある。値ごとの最初・最後位置を求め、隣接値クラス間で前最大位置<後最小位置となる最長連続列を残す。外側の低値を降順で先頭、高値を昇順で末尾へ動かせば最小手数。時間 $O(N\log N)$、空間 $O(N)$。[CF1223 D](https://codeforces.com/problemset/problem/1223/D)。

<a id="binary-nonincreasing-subsequence-sorting-game"></a>

## 非増加部分列を整列する二値列ゲームの勝ち手

二値列 A で、先手から交互に非増加部分列を選びその値を昇順化する。列を厳密に変化させる手のみ合法とし、動けない側が負ける。勝者と先手の勝ち手を求める。

`binary_descending_subsequence_sort_game(a)`：先手必勝なら選ぶ添字列、後手必勝なら nullopt。

既に整列済みなら合法手がない。そうでなければ0の個数Zを用いて、先頭Z位置にある1とそれ以降にある0の全添字を同時に選ぶ。選ばれた値列は1群から0群への非増加列であり、両群同数なので昇順化すると全列が整列する。その1手で先手必勝。時間・空間 $O(N)$。[CF2190 A](https://codeforces.com/problemset/problem/2190/A)。
