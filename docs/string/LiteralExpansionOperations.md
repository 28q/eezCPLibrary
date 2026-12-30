---
title: 固定語の展開・挿入と削除得点
documentation_of: ../../daily/string/LiteralExpansionOperations.hpp
---

各節は独立した固定操作。$N=\lvert P\rvert, M=\lvert Q\rvert$。関数は名前空間 `eez::daily` にある。

<a id="delete-before-run-length-encoding"></a>

## 高々 K 文字削除後のラン長符号の最小長

$P$ から高々 $K$ 文字を消し、残った列のラン長符号の長さを最小化する。1 個のランは文字のみ、それ以外は文字と十進個数で表す。

- **API:** `shortest_rle_after_deletions(P,K,max_n=400)`。長さ上限を超える一般探索には `length_error`。$K\ge N$ なら 0。
- **根拠:** 接尾辞の先頭を削るか、それを次のランに残すかを分ける。後者ではランの終点候補を伸ばしながら同一文字数と、異なるため消すべき文字数を数える。同字をあえて消す必要があれば、同じラン内の後の同字と入れ替えて終点を前にずらせる。
- **計算量:** $K>0$ なら時間 $O(N^2 K)$、領域 $O(NK)$。$K=0$ でも実装は時間 $O(N^2)$、領域 $O(N)$。

<a id="square-score-equal-run-removal"></a>

## 同字連続区間の削除長の二乗和最大化

現在隣接する同じ文字 $c$ 個を消すと $c^2$ 点を得る。どの順で列を空にすれば総得点が最大になるかを値として求める。

- **API:** `square_run_removal_score(P,max_n=90)`。長さ上限または表のサイズ上限超過は `length_error`。同字区間を最少手数で消す問題とは異なる目的関数。
- **根拠:** 右端に右側から同じ文字が何個つながったかも DP に持つ。右端グループを今消すか、間を先に消して左の同じ文字と合流させるかが全て。二乗得点は同一の連続グループを分割しない方が有利。
- **計算量:** 時間 $O(N^4)$、領域 $O(N^3)$。

<a id="intersect-digit-abbreviated-words"></a>

## 数値で任意長部分文字列を表す二パターンの共通展開判定

英小文字と数字 1..9 からなる二つの省略表記に、共通の展開文字列があるかを判定する。連続数字は最大 3 桁で、任意に区切った各十進数はその長さの自由な文字列を表す。

- **API:** `abbreviated_words_intersect(P,Q,visit_limit=2000000)`。不正な文法は `invalid_argument`、表や到達状態数の予算超過は `length_error`。長さを丸めて `false` にはしない。
- **根拠:** 両方の読み位置と、片方に残る自由文字の長さの符号付き差を持つ。進み過ぎた側の新たな数字展開は相手が追いつくまで遅らせられる。差が 0 なら実文字同士を一致させるか、数字の各分割を試す。
- **計算量:** 到達状態数 $S$、差の種類数 $D\le1999$ として時間 $O(NM+S\log(D+2))$、領域 $O(NM+S)$（空列の表枠を除く）。

<a id="abc-simultaneous-doubling"></a>

## A→BC、B→CA、C→AB の同時置換後の文字を読む

$P$ の全文字へ固定の倍化規則を同時に $t$ 回適用する。巨大な結果を展開せず、位置 $i$ の文字を求める。

- **API:** `TernaryExpansionWord(P).at(t,i)`。`t,i` は `uint64_t`、親語はコンストラクタで保持する。不正な元文字は `invalid_argument`。範囲外は `nullopt`。
- **根拠:** 親位置は $\lfloor i/2^t\rfloor$。左の子は文字番号に 1、右の子は 2 を足すため、ずれは $t$ に下位 $t$ ビットの 1 の数を足した値を 3 で割った余り。64 以上のシフトを実行しない。
- **計算量:** 前処理・領域 $O(N)$、64ビット範囲の各照会 $O(1)$。

<a id="nested-insertion-of-one-literal"></a>

## 固定文字列の反復挿入で目標文字列を構成できるか

空列から、毎回同じ空でない語 $W$ を現在の任意の隙間に丸ごと挿入できる。目標列 $P$ を作れるかを求める。

- **API:** `nested_literal_insertions(P,W,max_n=150)`。$W$ が空なら `invalid_argument`、一般探索の長さ・表サイズ上限超過は `length_error`。可能な場合の手数は $N/\lvert W\rvert$。
- **根拠:** 完成した語の左端から始まる挿入コピーに注目すると、その文字の間と最後に独立した完成語が入る。これを区間 DP にし、次に合わせる $W$ の添字と区切りを試す。同じ端に後から挿入した複数コピーは連結した兄弟として最後の区間に含まれる。固定長なので区間長の剰余から次の添字は一意。
- **計算量:** 時間 $O(N^3)$、領域 $O(\lvert W\rvert N^2)$。

## 使用例

~~~cpp
#include "daily/string/LiteralExpansionOperations.hpp"
#include <cassert>
int main() {
    { assert(eez::daily::shortest_rle_after_deletions("aaabcccd",2)==4); }
    { assert(eez::daily::square_run_removal_score("aba")==5); }
    { assert(eez::daily::abbreviated_words_intersect("l123e","44")); }
    { eez::daily::TernaryExpansionWord s("A"); assert(s.at(2,0)=='C' && s.at(2,3)=='B'); }
    { assert(eez::daily::nested_literal_insertions("aababb","ab")); }
}
~~~
