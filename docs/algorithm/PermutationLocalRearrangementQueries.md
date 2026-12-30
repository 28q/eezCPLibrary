---
title: 局所交換・循環消去・順序の復元と最適化
documentation_of: ../../daily/algorithm/PermutationLocalRearrangementQueries.hpp
---

名前空間 `eez::daily::arrangement`。添字・置換の値は $0$ 始まり（$0,\ldots,N-1$）。公式問題が1始まりなら値・添字を変換する。区間は半開区間。固定の操作条件ごとに別のAPIを提供する。欲しい問題を以下から選ぶ。

~~~cpp
#include "daily/algorithm/PermutationLocalRearrangementQueries.hpp"
#include <cassert>
using namespace eez::daily::arrangement;
int main() {
    auto p=minimum_adjacent_swaps_to_break_bounded_subsequence({0,1,2},{0,2},2);
    assert(p && p->size()==2);
    assert(circular_coprime_erasure_order({2,3,4}).front()==1);
    assert(minimum_prefix_span_sum_reorder({1,3,4}).cost==4);
}
~~~

<a id="minimum-adjacent-swaps-to-break-bounded-subsequence"></a>

## 指定部分列の順序・隣接間隔制約を破る最少交換

置換 P と異なる指定ラベル列 X が与えられる。現在位置が X の順で増加し、連続する2ラベルの距離が D 以下という条件を、隣接交換で破る最小手数を求める。

`minimum_adjacent_swaps_to_break_bounded_subsequence(p,subsequence,d)`：隣接交換の左添字列、または条件を破れない nullopt。既に違反なら空。

連続ラベルの現距離を $g$ とすると両者の順序を逆にするには $g$ 手。距離を $D+1$ にするには $D+1-g$ 手で、余白が十分なのは $D<N-1$ の場合だけ。どれか1組を違反にすればよいのでこれらの最小を取り、必要なラベルを隣接交換で動かす。時間・空間 $O(N)$。[CF1778 B](https://codeforces.com/problemset/problem/1778/B)。

<a id="circular-coprime-successor-erasure-order"></a>

## 互いに素の連続2項を検出して後項を循環消去

正整数列 A を円環に置き、添字0から順に読み続ける。連続して読んだ2項の GCD が1なら後者を削除し、履歴を空にしてその次から読む。削除の順序を求める。

`circular_coprime_erasure_order(a)`：削除された元添字の列。未削除項が残る場合もある。

生存項の次添字リンクと、次項と互いに素な生存項の順序集合を持つ。現在の読取位置以降で最初の候補を取得し、なければ円環先頭へ戻る。削除後は高々一箇所のリンクと互いに素判定を更新して履歴をリセットする。値の最大を $V$ として時間 $O(N(\log N+\log V))$、空間 $O(N)$。[CF1483 B](https://codeforces.com/problemset/problem/1483/B)。

<a id="restore-binary-array-from-prefix-sort-sums"></a>

## 累積した接頭辞ソート列の和から二値列を復元

長さ N の二値列 A に対し、各 k=1,…,N で元列の長さ k の接頭辞だけを昇順ソートした列 B[k] を作る。各位置の N 列の総和 S を与え、元の二値列を復元する。

`binary_array_from_prefix_sort_sums(s)`：A または条件不一致の nullopt。

各 B[k] の1の数は不変なので $\sum_i S_i/N$ が全1個数。右から位置を処理し、既処理の接頭辞ソートによる1の寄与を区間加算の失効時刻として管理する。現在の位置では寄与を除くと、短い接頭辞を選んだ場合の元値と、この位置まで全部ソートした場合の末尾値だけが残る。この式で元値が一意に決まり、1個数を減らして次へ進む。時間・空間 $O(N)$。[CF1659 D](https://codeforces.com/problemset/problem/1659/D)。

<a id="minimum-alternating-global-pair-half-swaps"></a>

## 偶奇隣接対の同時交換と前半・後半交換による最小整列回数

偶数長の置換に対し、全ペア (0,1),(2,3),… を同時交換する操作 A と、前半・後半を同時交換する操作 B を許す。この2種の操作で整列する最小手数を求める。

`minimum_global_pair_half_swap_sort(p)`：最短操作列（0=A、1=B）または nullopt。

同じ操作2回は恒等なので最短列は交互。合成 $T=B\circ A$ は全サイクル長が同じ位置置換である。偶数長の操作列は $T^k$、奇数長は $A\circ T^k$ に帰着。位置0から必要な指数 $k$ を各形について一意に決め、全添字で整合性を確認して順方向・逆方向の長さの小さいものを復元する。時間・空間 $O(N)$。[CF1510 K](https://codeforces.com/problemset/problem/1510/K)。

<a id="minimum-sum-of-prefix-spans-over-reorders"></a>

## 接頭辞の最大最小差の総和を最小化する並べ替え

整数列 A を任意に並べ替え、非空接頭辞それぞれの最大値−最小値を足した総和を最小化する。

`minimum_prefix_span_sum_reorder(a,limit=5000)`：最小総和と最適列。既定 N≤5000、明示上限は10000まで。

並べ替え後の接頭辞で、現在の最大最小の間に未使用値があれば先にその値を使っても悪化しない。従ってソート済み列の連続区間だけを接頭辞として考えればよい。区間DP $f(l,r)=A_r-A_l+\min(f(l+1,r),f(l,r-1))$ の選択方向から復元する。時間・空間 $O(N^2)$。[CF1509 C](https://codeforces.com/problemset/problem/1509/C)。
