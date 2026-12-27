---
title: 平坦な反復符号・隣接ペア削除と桁表記
documentation_of: ../../daily/string/FlatRepetitionAndWordTraceRepairs.hpp
---

独立した固定操作です。名前空間は `eez::daily`、添字は0始まり、区間は半開区間です。$N$ は入力長です。

<a id="text-shortest-flat-decimal-count-and-repeat-block-code"></a>

## 回数と生の語片を並べる平坦な最短符号を求める

各語片を十進の繰り返し回数と文字列で記録する。各記録を展開して元の語に一致する表現の最小長と分割を求める。

- **API:** `shortest_flat_counted_block_encoding(s)`。入れ子圧縮は不可。回数1にも数字1字が必要。空語は0。
- **根拠:** 各開始点から接頭関数を更新し、全ての終点で割り切れる最小周期を得る。より長い周期へ変えて減る回数の桁数は増えた周期長を超えず、最小周期で最適。各区間の最適符号長で接頭DPを更新する。
- **計算量:** $O(N^2)$ 時間、$O(N)$ 補助空間。

<a id="text-normalize-decimal-scientific-and-plain-spellings"></a>

## 浮動小数点を使わず十進の指数表記と通常表記を正規化する

非負の十進表記（小数点・任意の十進指数を許す）から余分なゼロを除いた有効数字と指数を求め、通常表記または科学表記を出力する。

- **API:** `normalize_nonnegative_decimal_notation(s); scientific(); plain(output_cap)`。指数と小数点位置の和がint64に収まること。通常表記の展開は上限を先に確認。
- **根拠:** 最初の非零桁の左に小数点が何桁離れていたかで正規指数が決まる。入力の指数を足してから、両端のゼロを除いた有効数字の間または外に小数点を戻すため丸めが入らない。
- **計算量:** 入力N・要求出力Lとして $O(N+L)$ 時間・空間。

<a id="text-sum-run-together-prices-with-dot-grouping"></a>

## 通貨小数点と桁区切りが同じ記号の連結明細を合算する

英小文字名と金額が交互に続く明細を与える。整数部の3桁区切りと末尾2桁のセントに同じドットを使う書式を解析し、正確な合計を同じ形式で出す。

- **API:** `sum_dotted_receipt_prices(s)`。整数部の先頭ゼロ・不正な区切りは拒否、uint64上の加算・桁更新は検査付き。
- **根拠:** 名が終われば次の数字とドットの連続列が一品の価格。最後のドットの後が2桁のときだけ小数と区別し、残る各区切りが3桁か検証して整数セントで加算する。
- **計算量:** $O(N)$ 時間、出力以外 $O(1)$ 空間（uint64）。

<a id="text-stable-sort-fixed-width-words-under-alternating-collation"></a>

## 桁ごとに昇順・降順が交替する辞書順で等長語を並べる

同じ長さの語を並べ替える。最初に異なる桁が0始まり偶数ならバイト昇順、奇数なら降順とし、完全に等しい語は入力順を保つ。

- **API:** `order_words_alternating_byte_collation(words)`。バイト値を符号なしで比較。
- **根拠:** 末尾桁から安定計数ソートを繰り返す。降順の桁はキーを255から引くので、最初の相違桁の規則に一致する。
- **計算量:** D語・幅Wで $O((D+256)W+D)$ 時間、$O(D+256)$ 空間。

<a id="text-replay-alphabetically-increasing-deque-insertions"></a>

## アルファベット順の文字を両端に追加した語か手順で示す

aから順に互いに異なる英字を一つずつ、左端か右端に追加して与えられた語になるか判定する。

- **API:** `alphabetical_deque_build_sides(word)`。26字以下。最初の字は左右どちらでも同じ。
- **根拠:** 最後の追加は最大の字で、左右端以外に置かれることはない。端から対象の字を大きい順に取り除けることが必要十分で、逆順に読めば手順が得られる。
- **計算量:** $O(N)$ 時間、$O(N)$ 出力。

<a id="text-extract-longest-concatenation-of-equal-letter-pairs"></a>

## 同字ペアだけを並べた最長部分列を取り出す

好きな位置を削除して残った語をaa,bbなどの同字2文字の対だけにする。残せる長さを最大化する元添字列を求める。

- **API:** `longest_equal_pair_concatenation_extraction(s)`。ペア間で同じ字を再使用可。非連続の添字を選べる。
- **根拠:** 直前のペアより後ろで同じ文字が2回出現した最初の終点を採用する。この終点は他の先頭ペアより遅くならず、交換しても後続候補は減らない。
- **計算量:** $O(N)$ 時間、$O(256)$ 補助空間と出力。

<a id="text-keep-target-by-deleting-any-neighboring-pairs"></a>

## 任意の隣接二文字削除を繰り返して目標を残す添字を求める

現在隣接する任意の二文字を同時に消す。元語から目標語を残せるかを判定し、できるなら残す添字を求める。

- **API:** `keep_target_after_adjacent_pair_deletions(source,target)`。空の目標も可。文字が等しい条件や括弧の種類条件はない。
- **根拠:** 残す字は削除でまたげないため、各隙間と両端の消える長さが偶数であることが必要十分。元長と目標長の偶奇が一致し、各目標位置jを元位置iで同じ偶奇に置けばよい。最左から一致を選ぶ。
- **計算量:** $O(N+M)$ 時間、出力 $O(M)$ 空間。

<a id="text-least-word-having-given-per-position-previous-frequency"></a>

## 各位置の同じ字の既出回数列から辞書最小の語を構成する

位置ごとに、それより左にある同じ字の個数を指定する。指定したアルファベットで条件を満たす辞書順最小の語を求める。

- **API:** `least_word_with_prior_letter_counts(trace,alphabet)`。アルファベットは重複のないバイト列。文字順は符号なしバイト順。
- **根拠:** 次の要求回数と現在の出現回数が一致する字を使う。該当する字は現在の回数が同じなので、どれを使っても回数の多重集合の遷移は同一。よって辞書最小候補を貪欲に選べる。
- **計算量:** アルファベット幅Aで $O(A\log A+NA)$ 時間、出力以外 $O(A)$ 空間。

<a id="text-minimize-distinct-word-endings-in-bounded-length-partition"></a>

## 上限長で分けた語片の末尾に必要な字種を最小にする

指定アルファベットの語を、各片の長さがK以下となるように分割する。全片の最後の文字の種類数を最小にする字種集合を求める。

- **API:** `minimum_word_ending_alphabet_for_bounded_pieces(s,letters,k)`。先頭Aから最大20種類の大文字、Kは正。
- **根拠:** 使える末尾字を全て切れ目にしてよい。選択集合は最後の字を含み、長さKの全窓と交わることが必要十分。各窓の字種集合の補集合と、その全ての部分集合を不適格として伝播する。
- **計算量:** 字種数Cで $O(N+C2^C)$ 時間、$O(2^C+C)$ 空間。

<a id="text-minimum-flips-for-each-exact-overlapping-pattern-count"></a>

## 二進の指定語の出現回数ごとに最小反転数を求める

二進列の各ビットを反転できる。指定した非空の二進語の連続出現がちょうどK個になる最少反転数を、可能な全てのKで求める。

- **API:** `minimum_bit_flips_by_exact_literal_count(s,pattern)`。出現同士が重なっても開始位置ごとに数える。
- **根拠:** 構築済み部分の一致接頭長と発生回数をDP状態とし、次の0/1を違う場合だけ費用1で追加。完全一致したら最長の真の境界へ戻るため、次の重なる一致も検出する。
- **計算量:** 最大出現数H・パターン長Mで $O(NM(H+1))$ 時間、$O(M(H+1))$ 空間。M>Nなら答えは0回・0反転。

## 使用例

~~~cpp
#include "daily/string/FlatRepetitionAndWordTraceRepairs.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(normalize_nonnegative_decimal_notation(".0100").scientific()=="1E-2");
    assert(sum_dotted_receipt_prices("item1.234.50x0.50").formatted=="1.235");
    assert(keep_target_after_adjacent_pair_deletions("abcde","c"));
    assert(shortest_flat_counted_block_encoding("aaaaaaaaaa").cost==3);
}
~~~
