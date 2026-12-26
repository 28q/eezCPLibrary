---
title: 語の範囲編集・段階的回文・辞書順整列
documentation_of: ../../daily/string/EditableWordSchedules.hpp
---

独立した固定操作です。名前空間は `eez::daily`、添字は0始まり、区間は半開区間です。$N$ は入力長です。

<a id="text-maximize-two-pattern-score-in-fill"></a>

## 穴を埋めて二つのパターンの出現回数差を最大化する

穴のある語と二つの非空パターンに対し、完成語での第1パターンの出現数から第2パターンの出現数を引いた差の最大値を求める。

- **API:** `max_wildcard_occurrence_difference(s,gain,loss,alphabet,hole,state_cap)`。有限の明示した文字集合から補完する。文字集合外のパターン文字は一致しない。状態表上限を超えれば length_error。
- **根拠:** 両パターンの KMP 接頭辞状態の対ごとに最大得点を持つ。各文字を加えて一致終了時に得点を加減し、最長境界へ戻すので重なる出現も数える。
- **計算量:** パターン長 $G,H$、文字種 $A$ に対し $O(AGH N+A(G+H))$ 時間、$O(GH+A(G+H))$ 空間。

<a id="text-permute-inventory-pattern-occurrences"></a>

## 文字袋を並べ替えて固定パターンの連続出現数を最大化する

文字の多重集合と非空パターンに対し、全文字を並べ替えてパターンの部分文字列としての出現数を最大化する。

- **API:** `arrange_for_most_substring_occurrences(bag,pattern)`。重なっている出現も全て数える。
- **根拠:** 最初の1個を置き、次からは最長の真の境界を重ねた末尾だけを足す。他の重ね方や離れた配置では少なくともこの末尾と同じ文字在庫が必要なので、最短の継ぎ足しの反復が最適。
- **計算量:** $O(N+P)$ 時間、出力と長さ $P$ の境界表を含め $O(N+P)$ 空間。

<a id="text-erase-one-interval-to-monochrome"></a>

## 一区間を消して残りが単色になる切り方を数える

語に対し、空でない連続区間を一度削除して、残りを空または単一種類の文字だけにできる区間数を求める。

- **API:** `count_single_erasure_to_constant(s)`。区間は空不可、全消去は可。同じ結果でも異なる区間は別。64ビットを超えれば overflow_error。
- **根拠:** 非単色なら残せるのは先頭・末尾の同字 run の一部。両端が同字なら残す長さを独立に選べ、異字なら片側だけが非空。もとから単色なら全区間が有効。
- **計算量:** $O(N)$ 時間、$O(1)$ 空間。

<a id="text-erase-live-interval-literal"></a>

## 削除後の現在位置で区間指定し特定文字だけ消す

語と順序付き編集列に対し、各回の現存語の指定区間にある指定文字を全て消し、最後の語を求める。

- **API:** `erase_letters_in_live_ranges(s,edits)`。各編集は0始まり半開の現在区間と1文字。範囲違反は out_of_range。
- **根拠:** Fenwick 木で生存順位を元の境界に変換し、文字別の添字集合上でその範囲だけを列挙・消去する。各位置が集合から取り除かれるのは1回。
- **計算量:** $Q$ 回に $O((N+Q)\log N)$ 時間、$O(N)$ 空間。

<a id="text-palindromic-recursive-degree-histogram"></a>

## 半分も再帰的に回文となる次数ごとに部分語数を集計する

語に対し、各次数について、その次数以上の回文部分文字列の出現数を求める。非回文は0次、非空回文は左半分の次数に1を足す。

- **API:** `palindromic_characteristic_histogram(s,cell_cap)`。奇数長の中央は左半分に含めない。位置が異なる出現は別。表のセル上限を超えれば length_error。
- **根拠:** 短い区間から、両端と内側の次数で回文判定する。回文なら既知の左半分の次数から現在値が決まる。正確な次数の頻度を後ろから足す。
- **計算量:** $O(N^2)$ 時間・空間。

<a id="text-align-word-list-by-left-steps"></a>

## 複数語を左回転だけで一致させる総費用を最小化する

語の列に対し、各語を左に1文字回す操作によって全語を同一にするための最小総回数を求める。

- **API:** `align_by_unit_left_rotations(words)`。空の語列は0。長さが異なる場合は不可能。
- **根拠:** 基準語の実周期 $p$ と各語がその何文字目の回転かを KMP で計算する。共通位相を1進めると、次の位相にいた語だけ費用が $p-1$ 減り、他は1増える。全位相を線形に比較する。
- **計算量:** 語数 $M$、総長 $T$ に対し $O(T+M)$ 時間、出力を含め $O(N+M)$ 空間（$N$ は1語長）。

<a id="text-truncate-suffixes-for-sorted-words"></a>

## 辞書順になる範囲で各語をできるだけ長く残す

語の列に対し、各語の末尾を削って非減少順にしたとき、各語を成分ごとに最長に残す結果を求める。

- **API:** `greatest_suffix_truncations_for_order(words)`。全消去可。元から整列していれば変更しない。
- **根拠:** 右から順に処理し、次の確定語を超えた最初の不一致の直前でのみ切る。次の語をさらに短くしても制約は緩まないため、この貪欲解が各位置で全解を支配する。
- **計算量:** 総長 $T$、語数 $M$ に対し $O(T+M)$ 時間、出力込み $O(T+M)$ 空間。

<a id="text-per-letter-capped-word-segments"></a>

## 各文字が許す長さ上限に従う語の分割を集計する

語と文字別の長さ上限に対し、各片の長さがその片に含む全ての文字の上限以下である分割の個数・最長の片・最少片数を求める。

- **API:** `segment_by_per_letter_length_cap(s,cap,mod)`。cap は各バイトの値。上限0の字を含む場合は不可能。空語の分割は1通り、0片。
- **根拠:** 各右端で許される左端は連続区間。窓内の上限の最小値を単調キューで保ち、分割数を累積和の差で更新する。末尾を1字落としても実現できるので最少片数は接頭辞に関して非減少、最左の許容開始点が最少片数を与える。
- **計算量:** $O(N)$ 時間・空間。

<a id="text-reverse-some-words-for-order"></a>

## 語ごとの反転費用で語列を辞書順にする

語列と語ごとの非負反転費用に対し、選んだ語を逆順にして全体を非減少順にする最小費用を求める。

- **API:** `sort_by_optional_word_reversals(words,costs)`。各語は0回または1回反転。費用は符号なし32ビット。
- **根拠:** 最後の語を反転したかだけを状態にすれば、前の語の二つの向きとの大小比較で遷移が決まる。最小の費用を記録し親をたどって復元する。
- **計算量:** 総長 $T$、語数 $M$ に対し $O(T+M)$ 時間、最長語長 $L$ として $O(M+L)$ 空間。

<a id="text-delete-parenthesis-scope-at-cursor"></a>

## 括弧のカーソルと対応括弧を含む区間を削除する

正しい括弧列、カーソル、左右移動・削除の命令列に対し、削除ではカーソルの括弧からその対応相手までを消した後の最終状態を求める。

- **API:** `edit_parentheses_by_matched_scope(s,cursor,commands)`。L・R・Dの固定命令。削除後は右の生存字、なければ左へ移る。空ならcursorは空。移動先違反は out_of_range。
- **根拠:** 完全な対応区間ごと消すので残る括弧の対応は不変。最初に対をスタックで計算し、両端の外側を双方向リンクでつなぎ替える。
- **計算量:** 命令数 $Q$ に対し $O(N+Q)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/string/EditableWordSchedules.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(max_wildcard_occurrence_difference("a*","aa","bb","ab")==1);
    assert(arrange_for_most_substring_occurrences("aaabb","aba").count==2);
    assert(count_single_erasure_to_constant("abba")==4);
    std::vector<LiveLetterErase> ops{ {0,4,'a'}, {1,2,'c'} };
    assert(erase_letters_in_live_ranges("abac",ops)=="b");
    assert(palindromic_characteristic_histogram("aaa")[1]==3);
    assert(align_by_unit_left_rotations({"abc","bca"})->cost==1);
    assert(greatest_suffix_truncations_for_order({"zo","aa"})[0].empty());
    std::array<std::size_t,256> cap{}; cap.fill(2);
    assert(segment_by_per_letter_length_cap("aaa",cap).count_mod==3);
    assert(sort_by_optional_word_reversals({"ba","ac"},{3,8})->cost==3);
    assert(edit_parentheses_by_matched_scope("(()())",1,"D").text=="(())");
}
~~~
