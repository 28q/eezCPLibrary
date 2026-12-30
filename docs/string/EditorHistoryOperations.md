---
title: 文字列の履歴・挿入位置・反転・辞書出力
documentation_of: ../../daily/string/EditorHistoryOperations.hpp
---

各節は独立した固定操作。$N=\lvert P\rvert, M=\lvert Q\rvert$。関数は名前空間 `eez::daily` にある。

<a id="exact-append-backspace-budget"></a>

## 末尾の追加・削除をちょうど K 回使う

P の末尾に1文字追加するか末尾文字を消す。ちょうど K 回で Q を得られるかを判定する。

- **API:** `exact_end_edit_budget(P,Q,K,empty_backspace=true)`。drop 文字を消し、empty_backspaces 回だけ空の削除を行い、neutral_pairs 回「追加して即削除」、最後に Q の末尾 append 文字を付ける。不能は nullopt。
- **根拠:** 最長共通接頭辞を残す経路が最短。余剰が偶数なら追加と削除の対で消化でき、奇数なら空列を経由して空削除する必要がある。
- **計算量:** 時間 $O(\min(N,M))$、領域 $O(1)$。

<a id="append-snapshot-copied-interval"></a>

## 指定区間の末尾コピー反復後の文字列の位置照会

現在の P の区間を末尾へコピーする操作が与えられる。最終列を展開せずに任意位置の元文字を求める。

- **API:** `CopyAppendHistory(P); append(l,r,reverse=false); origin(i); at(i)`。コピー時点の半開区間を使用し、反転も選べる。範囲外照会は nullopt、不正区間は out_of_range、uint64_t に収まらない長さは overflow_error。
- **根拠:** 追加後の終端が単調なので、位置を生成した操作を二分探索し、追記時点で既に存在した位置へ移せる。繰り返すと必ず元列に戻る。
- **計算量:** 追加は償却 $O(1)$、$C$ 操作中 $H$ 世代を遡る照会は $O(H\log(C+2))$、領域 $O(N+C)$。

<a id="undo-including-undo-command-editor"></a>

## 末尾追加と履歴巻き戻しを行う文字列の位置照会

空列に1文字追記する操作と直前 t コマンドを取り消す操作を処理し、現在列の指定位置を読む。

- **API:** `UndoCommandEditor; type(c); undo(t); at(i); size(); commands()`。undo(0) も1コマンド。取り消しすぎは out_of_range、範囲外の文字照会は nullopt。
- **根拠:** 履歴の各時刻が保持するのは末尾ノードのポインタだけ。追記はその子の追加、取り消しは古いポインタの再登録で、文字の照会には親の倍長ジャンプ表を使う。
- **計算量:** $C$ コマンドに対し追記・照会 $O(\log(C+2))$、undo は償却 $O(1)$、領域 $O(C\log(C+2))$。

<a id="trie-type-printer-shortest-tour"></a>

## 末尾追加・削除・全体出力による指定辞書の最小出力操作列

空列から始め、1文字の末尾追加・末尾削除・現在語の印字を各1手とする。指定語を指定個数ずつ印字する最短手順を求める。

- **API:** `print_all_words(words)`。入力は vector<string_view>。重複・空語も可。PrinterKey の op が + は byte の追記、- は末尾削除、! は印字。
- **根拠:** trie の各辺を少なくとも1回下り、最後の語への経路以外は戻る必要がある。最長語を最後に訪れる DFS は辺数 E、最長長 D、印字数 T に対して $2E-D+T$ 手を達成する。
- **計算量:** 総文字数 L、固定バイト種で時間・領域 $O(L+T)$。再帰を使わない。

<a id="home-end-inline-editor"></a>

## 挿入位置を先頭・末尾へ切り替える文字挿入列の復元

通常キーをカーソル位置に挿入し、Home/End でカーソルを先頭/末尾へ移す。打鍵列の最終結果を求める。

- **API:** `home_end_editor(keys,home,end)`。デフォルトで [ は Home、] は End。同じ制御キーを2種類に割り当てると invalid_argument。
- **根拠:** カーソルのすぐ右の要素へのイテレータを保持し、Home/End で先頭/終端に設定、通常キーはその直前に挿入する。
- **計算量:** 時間・領域 $O(N)$。

<a id="reverse-buffer-typing-key"></a>

## 末尾一文字追加と全体反転の操作列の最終文字列

通常キーで末尾に1文字追記し、指定キーではそれまでの全文字を反転する。打鍵列から最終列を求める。

- **API:** `reversal_key_editor(keys,reverse_key)`。既定の反転キーは i。制御キー自身は出力しない。
- **根拠:** 向き1ビットと両端キューを保持し、反転中は反対側の端で追記を受ける。最後に現在方向に一度だけ読む。
- **計算量:** 時間・領域 $O(N)$。

## 使用例

~~~cpp
#include "daily/string/EditorHistoryOperations.hpp"
#include <cassert>
int main() {
    { auto w=eez::daily::exact_end_edit_budget("a","a",3); assert(w && w->empty_backspaces==1); }
    { eez::daily::CopyAppendHistory e("abc"); e.append(0,3,true); assert(e.at(3)=='c' && e.origin(5)==0); }
    { eez::daily::UndoCommandEditor e; e.type('x'); e.type('y'); e.undo(1); e.undo(1); assert(e.at(1)=='y'); }
    { auto w=eez::daily::print_all_words({"ab","ac"}); assert(w.size()==6); }
    { assert(eez::daily::home_end_editor("abc[xy]z")=="xyabcz"); }
    { assert(eez::daily::reversal_key_editor("string")=="rtsng"); }
}
~~~
