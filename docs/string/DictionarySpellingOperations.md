---
title: 辞書の接頭辞・出現・列を用いた綴り
documentation_of: ../../daily/string/DictionarySpellingOperations.hpp
---

各節は独立した固定操作。$N=\lvert P\rvert, M=\lvert Q\rvert$。関数は名前空間 `eez::daily` にある。

<a id="overlapping-dictionary-occurrence-cover"></a>

## 辞書文字列の出現区間による最小全点被覆数

目標 Q にそのまま出現する辞書語の区間を選び、全位置を最少個数で覆う。区間同士が重なってよい。

- **API:** `overlap_word_cover(words,Q)`。英小文字。WordPiece の word,begin,end が1つの出現。空の辞書語は不正、被覆不能は nullopt。
- **根拠:** Aho–Corasick で出現を列挙し、各開始位置では最も右まで届くものだけを残す。現在覆った接頭辞の次の文字を覆う選択のうち最も遠くまで進むものに交換しても損はない。
- **計算量:** 総辞書長 L、出現数 H、固定26文字で時間 $O(L+M+H)$、領域 $O(L+M)$。

<a id="append-dictionary-prefix-pieces"></a>

## 辞書文字列の非空接頭辞の連結による最小構成回数

各手で辞書語の空でない接頭辞を1つ追記する。目標 Q を作る最少手数を求める。

- **API:** `dictionary_prefix_pieces(words,Q)`。英小文字。WordPiece{word,begin,end} は Q の半開区間で、対応する語の先頭 end-begin 文字を使う。不能は nullopt。
- **根拠:** Aho–Corasick の現在状態はその位置で終わる最長の辞書接頭辞に対応する。右から最長片を取っても、元の分割の余った左の最後の片は接頭辞として切り詰められるため手数は増えない。
- **計算量:** 総辞書長 L、固定26文字で時間・領域 $O(L+M)$。

<a id="select-increasing-columns-to-spell"></a>

## 狭義増加な列添字と任意行の選択による目標文字列の構成数

同じ幅の複数語から、列番号を単調に増やして1列ずつ選ぶ。各列で好きな行の文字を1つ読み、Q になる選択数を求める。

- **API:** `column_word_spell_count(words,Q,mod)`。同一語の複数行も別選択。幅不一致・法0は invalid_argument。空語の打ち方は1通り。
- **根拠:** 各列の文字頻度を数え、その列を使わない遷移と、対応文字の頻度倍を加える遷移を行う。表を右から更新するので同一列を2度使用しない。
- **計算量:** 列数 C、行数 R。時間 $O(CR+CM\log(R+2))$、領域 $O(M+256)$。乗算は桁あふれを避けた倍加法。

<a id="delete-shared-columns-sort-rows"></a>

## 全行の同じ列を削り、行列順を辞書順にする

同じ長さの語列から列を共通に削除する。残った語が元の並びのまま辞書順非減少になる最少削除列を求める。

- **API:** `lexicographic_column_erases(words)`。各行それ自体が昇順である必要はない。幅不一致は invalid_argument。
- **根拠:** 隣接2行が既に保持した列で大小確定済みかを持つ。未確定のどれかを逆転させる今の列は削除必須。そうでない列を残しても、未確定の制約が減るだけで不利にはならない。
- **計算量:** 時間 $O(RC)$、出力以外の領域 $O(R)$。

<a id="dictionary-single-letter-insertion-chain"></a>

## 1文字挿入で辞書語をたどる最長鎖

辞書内の任意の語から始め、1文字挿入するたびに再び辞書内の語になる。最長の語列を求める。

- **API:** `dictionary_insertion_chain(words)`。空語を許し、重複語は同じ長さに留まる操作としては使えない。空辞書なら空列。
- **根拠:** 文字数で整列した DAG の最長路。後続語から1文字ずつ消して、それと完全一致する先行語があれば長さを更新する。
- **計算量:** 語数 T、最大長 W。比較コストを含め時間 $O(T(W+1)^2\log(T+2))$、一時領域 $O(T+W)$。

## 使用例

~~~cpp
#include "daily/string/DictionarySpellingOperations.hpp"
#include <cassert>
int main() {
    { std::array<std::string_view,2> a{"abc","bcd"}; auto w=eez::daily::overlap_word_cover(a,"abcd"); assert(w && w->size()==2); }
    { std::array<std::string_view,1> a{"abc"}; auto w=eez::daily::dictionary_prefix_pieces(a,"abab"); assert(w && w->size()==2); }
    { std::array<std::string_view,2> a{"aa","ab"}; assert(eez::daily::column_word_spell_count(a,"ab",101)==2); }
    { std::array<std::string_view,3> a{"ca","bb","ac"}; assert(eez::daily::lexicographic_column_erases(a).size()==1); }
    { std::array<std::string_view,4> a{"ab","z","a","cab"}; assert(eez::daily::dictionary_insertion_chain(a).size()==3); }
}
~~~
