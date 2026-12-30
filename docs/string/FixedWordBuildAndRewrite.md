---
title: 全文複製・文字一斉増加・削除ログ復元
documentation_of: ../../daily/string/FixedWordBuildAndRewrite.hpp
---

各節は独立した固定操作。$N=\lvert P\rvert, M=\lvert Q\rvert$。関数は名前空間 `eez::daily` にある。

<a id="alphabet-subset-raise"></a>

## 同字の任意個をより大きい共通文字にする最小変換回数

バイト列 $P,Q$ に対して、値が $a$ の位置を任意個選び、一斉に $b>a$ にする操作の最少回数と手順を求める。

- **API:** `subset_raises(P,Q)`。長さ不一致や降格が必要なら `nullopt`。各 `AlphabetRaise{from,to}` で、現在値が `from` で目標と違う全位置を `to` にする。バイトの比較は符号なし。
- **根拠:** 必要な対応を無向辺とみなす。手数は各連結成分に対する頂点数引く 1 の和以上。実際、小さい値から処理し、その値の行き先の最小値へ移す。残りの行き先を移動先に引き継ぐと、孤立していない最小頂点を縮めて連結性を保つ操作になる。必要回数はこの下界に一致する。
- **計算量:** 時間 $O(N+A^2)$、領域 $O(A^2)$。$A=256$。

<a id="scheduled-one-shot-letter-shift"></a>

## 時刻 t に未使用位置を t だけ巡回シフトする最短完了時刻

英小文字列 $P,Q$ に対して、時刻 $t=1,2,\ldots$ に未使用の 1 位置を $t$ 文字だけ巡回昇格できる。操作を飛ばしてもよい。$Q$ への最早完了時刻を達成する割当を求める。

- **API:** `scheduled_letter_shifts(P,Q)`。`optional<vector<size_t>>`。変更不要は時刻 0。空なら完了時刻も 0。不正な文字・長さは `nullopt`、必要時刻が型の上限を超えれば `overflow_error`。
- **根拠:** 差が $d$ の位置には $d,d+26,\ldots$ の時刻しか使えない。同じ差には早い時刻から異なるものを割り当て、異なる差同士は干渉しない。
- **計算量:** 時間・領域 $O(N)$。

<a id="append-or-whole-word-echo"></a>

## 1 文字追記と全文複製で目標列を作る

文字列 $P$ から始め、1 手で 1 文字を末尾に足すか、現在の文字列全体を末尾に複製する。$Q$ を作る最短手順を求める。

- **API:** `whole_echo_build(P,Q)`。`optional<vector<EchoBuild>>`。`op` が `+` なら `byte` を追記し、`*` なら現在の全文を追記する。$P$ が $Q$ の接頭辞でないなら `nullopt`。
- **根拠:** 途中の列は常に目標の接頭辞。長さ $i$ から $i+1$ は常に移動可能で、$2i$ へは目標の Z 値 $Z[i]\ge i$ のときだけ移動できる。長さ順の DP を復元する。
- **計算量:** 時間・領域 $O(M)$（$M=\lvert Q\rvert$）。

<a id="letter-elimination-output-log"></a>

## 文字種を順に全消去した出力ログを復元する

現在の列を出力し、次に指定した文字の出現をすべて消す。各文字種を 1 回ずつ指定して列が空になる。この連結出力 $L$ から元の列と消去順を求める。

- **API:** `reconstruct_elimination_log(L)`。`optional<EliminationLog{initial,order}>`。空ログには二つの空文字列を返す。
- **根拠:** ログの末尾から見た初出の逆順が消去順。$i$ 番目（1 始まり）に消える文字は元の出現が $i$ 回ずつ出力される。出現数から初期列長が決まるので、候補を実際に消してログ全体との一致を調べる。検証中の各有効ラウンドの長さの和はログ長以内。
- **計算量:** 時間・領域 $O(\lvert L\rvert)$。

<a id="deque-unit-letter-edits"></a>

## 両端の 1 文字追加・削除だけで変換する

$P$ の先頭・末尾に 1 文字を追加または削除できる。$Q$ にする最小の操作回数と、両端で何文字を変更するかを求める。

- **API:** `deque_letter_edits(P,Q)`。`DequeEdits{drop_front,drop_back,prepend,append}`。削除後、$Q$ の先頭 `prepend` 文字と末尾 `append` 文字を付ける。`moves()` は合計。接尾辞インデックスが扱う合計長は `int` の範囲に制限される。
- **根拠:** 元から残る文字は両方の同じ連続部分に限られる。長さ $L$ の最長共通部分文字列を保存すると、下界 $N+M-2L$ を達成する。複数文字列の接尾辞インデックスで共通部分を選び、KMP で対応位置を特定する。
- **計算量:** 合計長 $S=N+M$ に対し時間 $O(S\log S)$（$S\ge2$）、領域 $O(S+B\log(B+2))$。$B$ は 64 文字ずつ区切ったブロック数。

## 使用例

~~~cpp
#include "daily/string/FixedWordBuildAndRewrite.hpp"
#include <cassert>
int main() {
    { auto x=eez::daily::subset_raises("aab","bcc"); assert(x && x->size()==2); }
    { auto x=eez::daily::scheduled_letter_shifts("aa","bb"); assert(x && (*x)[1]==27); }
    { auto x=eez::daily::whole_echo_build("xy","xyxyxyxy"); assert(x && x->size()==2 && (*x)[0].op=='*'); }
    { auto x=eez::daily::reconstruct_elimination_log("abab"); assert(x && x->initial=="aba" && x->order=="ab"); }
    { auto w=eez::daily::deque_letter_edits("abcx","yc"); assert(w.moves()==4); }
}
~~~
