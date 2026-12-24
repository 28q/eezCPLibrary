---
title: 文字盤・シール・左右走査で語を綴る操作
documentation_of: ../../daily/string/KeyboardSpellingOperations.hpp
---

各節は独立した固定操作。$N=\lvert P\rvert, M=\lvert Q\rvert$。関数は名前空間 `eez::daily` にある。

<a id="neighbor-key-spelling-turns"></a>

## 隣のキーだけで綴るときの方向転換数

1列の文字盤 $P$ で好きな位置から始め、毎回左右の隣へ 1 歩移って次の文字を読む。単語 $Q$ を綴るときの最少方向転換数を求める。

- **API:** `spelling_walk_turns(P,Q,first=0,work=50000000)`。最初の移動を左・自由・右に制限する値はそれぞれ `-1,0,+1`。空語の答えは 0。不可能は `nullopt`、不正方向は `invalid_argument`、積 $NM$ の上限超過は `length_error`。
- **根拠:** 直前に読んだ位置と最後の向きだけを状態とし、左右の隣から同じ向きなら 0、逆向きなら 1 を加えて移る。
- **計算量:** 時間 $O(NM)$、領域 $O(N)$。

<a id="rotating-dial-word-spelling"></a>

## 円盤を回して押す最少操作数

環状の文字盤 $P$ の位置 0 から開始する。隣への回転または現在文字の確定を 1 手として $Q$ を綴る。

- **API:** `ring_dial_spelling(P,Q,work=50000000)`。同じ文字が複数の位置にあってもよい。綴れなければ `nullopt`、作業量上限超過は `length_error`。
- **根拠:** 前の文字までの各位置の最短費用から、円周距離を加えた最小値を求める。各方向に 2 周の辺緩和で折り返しのない最短円弧を全て扱い、一致位置でだけ確定する。
- **計算量:** 時間 $O(NM)$、領域 $O(N)$。

<a id="bidirectional-subsequence-passes"></a>

## 左右を選ぶ複数回走査で単語を綴る

毎回 $P$ の左端か右端を選んで一方向に読み、任意の部分列を追記する。$Q$ を作る最少走査回数と走査方向を求める。

- **API:** `bidirectional_spelling_passes(P,Q)`。`SpellingPass{backwards,end}` を返す。各 `end` はその走査後に消費した $Q$ の文字数。作れなければ `nullopt`。
- **根拠:** 左右それぞれの索引から現在の未処理目標を最も長く食べられる向きを選ぶ。走査が生成できる語集合は部分列を取っても閉じるため、他の最適手順のより多くの先頭文字を先に消化しても損をしない。
- **計算量:** 時間 $O(N+M\log(N+2))$、出力を除く領域 $O(N)$。

<a id="cut-stickers-to-spell-target"></a>

## シールの文字を切り出して目標を作る

各種類を何枚でも使える単語シールから文字を切り離し、自由に並べて $Q$ を作る。使う枚数を最小化する。

- **API:** `sticker_spelling(stickers,Q,max_letters=18,work=150000000)`。`stickers` は `span<const string_view>`。不能は `nullopt`。目標長・予算・ビット幅を超える厳密探索は `length_error` で、不能とは区別する。
- **根拠:** 被覆済みの目標位置をビット集合にする。シールを使う順は交換できるので、最初の未被覆位置に効くシールだけを試せばよい。同じ文字は互換なので、そのシールが埋められる未被覆位置をすべて埋めてよい。
- **計算量:** シール数 $T$、総文字数 $L$、固定バイト種で時間 $O(L+2^M T M)$、領域 $O(2^M+T+M)$。

<a id="two-finger-keyboard-spelling"></a>

## 2本指で単語を打つ最短移動距離

幅 $W$ の文字盤に A から Z を行順に配置する。両指の初期位置を自由に選び、単語を打つ移動距離の合計を最小化する。

- **API:** `two_finger_spelling(Q,width=6)`。幅は 1..26。大文字以外・不正幅は `nullopt`。押す行為自体の費用は 0、同じキーに両指があってよい。
- **根拠:** 直前に打った指は直前の文字にいるので、もう一方の位置（または未使用）だけを記憶する。次にどちらの指を使うかの 2 通りで DP を更新する。
- **計算量:** 固定26文字では時間 $O(M)$、領域 $O(1)$。

## 使用例

~~~cpp
#include "daily/string/KeyboardSpellingOperations.hpp"
#include <cassert>
int main() {
    { assert(eez::daily::spelling_walk_turns("abc","abcb",1)==1); }
    { assert(eez::daily::ring_dial_spelling("godding","gd")==4); }
    { auto w=eez::daily::bidirectional_spelling_passes("abc","cbac"); assert(w && w->size()==2 && w->front().backwards); }
    { std::array<std::string_view,2> s{"ab","cc"}; auto w=eez::daily::sticker_spelling(s,"abbc"); assert(w && w->size()==3); }
    { assert(eez::daily::two_finger_spelling("CAKE")==3); }
}
~~~
