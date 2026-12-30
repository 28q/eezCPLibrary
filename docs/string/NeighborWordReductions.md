---
title: 隣接縮約・一斉削除・交互部分列分割
documentation_of: ../../daily/string/NeighborWordReductions.hpp
---

各節は独立した固定操作。$N=\lvert P\rvert, M=\lvert Q\rvert$。関数は名前空間 `eez::daily` にある。

<a id="merge-adjacent-distinct-ternary-to-third"></a>

## 三文字アルファベットの隣接異字2項から第三文字への縮約判定

a,b,c の列 P の隣接する異字2つを、残りの第三の文字に置換できる。Q に到達するか求める。

- **API:** `ternary_neighbor_merge(P,Q,max_n=230)`。不可能は nullopt、文字不正は invalid_argument、一般DP上限超過は length_error。返すのは元ブロックであり個々の融合位置ではない。
- **根拠:** 1つの残存文字の祖先は連続区間。最後の融合で区間を二分することから、区間ごとの可能な1文字を3ビットで計算する。次に Q の文字を順に作る区間分割があるかを調べる。
- **計算量:** 時間 $O(N^3+MN^2)$、領域 $O(N^2+NM)$。

<a id="adjacent-unlike-pair-erasure-to-target"></a>

## 隣接する異字ペアだけを消して目標を残す

P の隣接した異なる2文字を一緒に消し、Q を残せるか判定する。離れた位置の対は直接消せない。

- **API:** `adjacent_unlike_pair_erases(P,Q,work=50000000)`。不能は nullopt、作業量上限超過は length_error。空白部分も全て消去できる埋め込みを返す。
- **根拠:** 長さ2h の区間を全消去できる必要十分条件は最大頻度が h 以下。最大が h ならその文字を含む異字境界を消し、同率2種なら両方を含む境界を消す。全て h 未満なら任意の異字境界でよい。帰納的に条件を維持できる。Q の埋め込みの各隙間にこの条件を課す。
- **計算量:** 時間 $O(N^2(M+1))$、領域 $O(N^2+NM)$。

<a id="parallel-different-neighbor-erosion"></a>

## 左右いずれかの残存隣接文字が異なる全位置の一斉削除

各操作で、左右いずれかの残存隣接位置の文字が自身と異なる全位置を同時に削除する。各元位置の削除時刻と最終安定列を求める。

- **API:** `color_boundary_erosion(P)`。removed_at は1始まりで、生存は0。列端には存在する側の隣人しかいない。
- **根拠:** 現在の隣接を双方向リンクで保持。1ラウンド分を全て外してから、隣接が変わった候補だけを再判定するので、途中の逐次消去を混ぜない。各消去あたり候補は定数個。
- **計算量:** 時間・領域 $O(N)$。

<a id="partition-binary-into-alternating-tracks"></a>

## 二値列を最少本数の交互部分列へ分ける

元の順序を保つ部分列に全位置を割り振り、各部分列内で0と1を交互にする。必要な本数を最小化する。

- **API:** `alternating_subsequence_tracks(P)`。いずれの値から始めてもよい。不正な二値入力は nullopt、空入力は空の割当。
- **根拠:** 次の値と反対で終わる列があればそこへ付け、なければ新しく始める。使える既存列があるのに新設した解も、その2本の以降の割当を交換して再利用する形に直せる。
- **計算量:** 時間・領域 $O(N)$。

<a id="maximize-ranom-notation-by-substitutions"></a>

## 右側に大きい文字があれば符号が負となる重み和の最大化

A..E の重みは1,10,100,1000,10000。右側に自分より大きな文字があれば負、なければ正として和を取る。高々 K 文字の置換で値を最大化する。

- **API:** `ranom_substitution_value(P,K,work=20000000)`。不正な文字は invalid_argument。作業量・総絶対値の安全上限超過は length_error。
- **根拠:** 右から処理すれば、既に決めた接尾辞は最大の文字だけが新しい符号に影響する。変更数と接尾辞最大値ごとに合計を最大化し、元文字を含む5候補を試す。
- **計算量:** 時間 $O(N(K+1))$、領域 $O(K+1)$。

## 使用例

~~~cpp
#include "daily/string/NeighborWordReductions.hpp"
#include <cassert>
int main() {
    { auto w=eez::daily::ternary_neighbor_merge("abc","cc"); assert(w && w->size()==2); }
    { assert(!eez::daily::adjacent_unlike_pair_erases("axb","x"));  }
    { auto w=eez::daily::color_boundary_erosion("aabb"); assert(w.remaining.empty() && w.removed_at[0]==2); }
    { auto w=eez::daily::alternating_subsequence_tracks("00110"); assert(w && *std::max_element(w->begin(),w->end())==1); }
    { assert(eez::daily::ranom_substitution_value("AB",1)==10010); }
}
~~~
