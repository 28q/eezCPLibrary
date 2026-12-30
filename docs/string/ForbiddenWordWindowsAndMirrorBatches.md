---
title: 辞書による範囲編集・鏡区間の一括反転・語の二分抽出
documentation_of: ../../daily/string/ForbiddenWordWindowsAndMirrorBatches.hpp
---

独立した固定操作です。名前空間は `eez::daily`、添字は0始まり、区間は半開区間です。$N$ は入力長です。

<a id="text-advance-parity-directed-leftmost-digit-pair"></a>

## 最左47→44または77の開始添字偶奇依存の K 回反復結果

十進語の左端の47を、開始位置（1始まり）が奇なら44、偶なら77にする。存在しない場合は何もしない。K回後の語を求める。

- **API:** `advance_leftmost_lucky_digit_rewrite(s,k)`。回数はuint64。47以外の数字はそのまま残る。
- **根拠:** 変更点の隣に逆操作となる47が生じるのは、該当する向きの477または447だけ。このとき二周期なので残回数の偶奇で決め、それ以外は既読域に47が再発しないので左から一度進めばよい。
- **計算量:** $O(N)$ 時間、返却語以外 $O(1)$ 空間。

<a id="text-longest-factor-with-vowel-to-consonant-bound"></a>

## 母音数が子音数の二倍以下の最長区間と個数を求める

英字列の非空部分文字列のうち、母音数が子音数の二倍以下のものについて、最大長とその長さの開始位置数を求める。

- **API:** `longest_vowel_limited_factor_count(s)`。大小を区別せずaeiouを母音とする。
- **根拠:** 子音を2、母音を−1とすると条件は区間和非負。接頭和の新最小位置だけを候補に積み、右から対応可能な最大右端で候補を消せば最大幅が決まる。その幅の全窓を再度検査して数える。
- **計算量:** $O(N)$ 時間・空間。

<a id="text-reletter-original-coverage-maximizing-preferred-symbol"></a>

## 辞書パターンの被覆位置だけを変更して指定文字頻度を最大化

英字語の大小を無視して辞書語の全出現を見つける。被覆された各字は大小を保ち別の字へ一回変更し、そのほかは変えない。指定文字の個数が最大、次に辞書順最小となる結果を求める。

- **API:** `recolor_original_forbidden_letter_coverage(s,patterns,preferred)`。空パターン不可。変更後の再マッチは行わない。
- **根拠:** Aho–Corasick失敗辺で各終点の最長一致を得る。同じ終点の短い一致は全てこれに含まれるので、区間の和集合を一回で得られる。各被覆位置で指定文字に変更し、元から指定文字ならそれ以外の最小字を選ぶ。
- **計算量:** 辞書総長Lとして $O(N+26L)$ 時間・空間。

<a id="text-read-target-from-exactly-two-disjoint-source-factors"></a>

## 非交差な2非空区間の連結で目標文字列に一致する構成

元語から二つの非空な非重複区間を順に選んで連結する。目標語と一致する場合、その元位置を求める。

- **API:** `spell_word_by_two_ordered_disjoint_factors(text,word)`。二つの区間は隣接可。元語の前後も無視できる。
- **根拠:** 前向きKMPで目標の各接頭辞の最早終了、両語を逆にして各接尾辞の最遅開始を得る。ある長さの接頭辞の最初の出現時はKMP一致長がその長さに最初に達する（それより長い一致なら以前に当該長を通る）。全ての分割点で左右境界を比べる。
- **計算量:** $O(N+M)$ 時間・空間（Mは目標長）。

<a id="text-longest-factor-free-of-a-forbidden-dictionary"></a>

互換用の見出しです。この手法は[統合先のガイド](BoundariesAndLetterWindows.hpp.html#text-longest-window-avoiding-any-dictionary-entry)と同じカタログ項目です。旧APIとこのリンク先は引き続き使えます。

## 辞書の語を一つも含まない最長の連続区間を求める

バイト列と非空語からなる禁止辞書に対して、どの禁止語も部分文字列として含まない最長の区間を求める。

- **API:** `longest_factor_avoiding_all_dictionary_literals(s,patterns)`。大小を区別する。辞書自体は空でもよい。
- **根拠:** 各右端でAho–Corasick失敗辺上の最短禁止語を得る。同終端では最短出現の開始が最も右にあり、左端はその直後に進めれば全出現を避けられる。以前の左端も保つ。
- **計算量:** 辞書総長L、バイト数256で $O(N+256L)$ 時間、$O(256L)$ 空間。

<a id="text-identify-all-single-erasure-indices-for-word-match"></a>

## 一文字消すと目標と一致する全位置を区間で返す

二語に対し、最初の語の一文字を削除して後者と一致する元位置を全て求める。

- **API:** `all_single_erase_positions_for_target(word,target)`。等しい削除結果でも元の位置を区別する。
- **根拠:** 削除位置の前は共通接頭辞、後ろは共通接尾辞に収まる必要があり、逆にこの二条件で十分。このため可能位置は一つの区間になり、長い同字ランでも列挙せず返せる。
- **計算量:** $O(N)$ 時間、$O(1)$ 空間。

<a id="text-maximin-palindromes-from-a-shared-letter-stock"></a>

## 文字多重集合から K 個の回文を作る最短長の最大化

文字の多重集合から、使わない文字があってもよいとして K 個の非空回文を構成する。各回文の長さの最小値を最大化する。

- **API:** `maximin_equal_length_palindrome_collection(s,k)`。Kは正。文字は任意のバイト。
- **根拠:** 同字対の総数Pから、全語の片側長は最大で $h=\lfloor P/K\rfloor$。全語にh組配ってなおK文字残れば全てに中心を置ける。長い語を切れば同じ最短長に揃えられるのでこれが上界でもある。
- **計算量:** $O(N+256)$ 時間、返却語以外 $O(256+N/K)$ 空間。

<a id="text-largest-even-decimal-after-one-digit-exchange"></a>

## 奇数の十進表記で異なる2桁位置を交換後に得られる最大偶数

先頭ゼロのない正の奇数の桁列について、相異なる二位置を一回だけ交換して得られる最大の偶数を求める。

- **API:** `greatest_even_decimal_by_one_swap(s)`。条件を満たさない入力は拒否。大整数への変換不要。
- **根拠:** 末尾は必ず偶数桁と交換する。末尾より小さい偶数があれば最初のものを増加させるのが辞書最大。なければ必ず減少する位置をなるべく右に送る。
- **計算量:** $O(N)$ 時間、結果語以外 $O(1)$ 空間。

<a id="text-substring-diversity-frequency-histogram"></a>

## 出現する文字種類数別に全区間の個数をまとめる

各 $k$ に対し、ちょうど $k$ 種の文字を含む非空部分文字列の個数を位置別に求める。

- **API:** `factor_diversity_histogram(s)`。バイト列、長さは32bit非負幅まで。
- **根拠:** 各右端で文字ごとの最後の位置を新しい順に保つ。ちょうどk種を見る左端の数は、k番目と次の最終位置の差。次字はその字を先頭へ移すだけなので、右端ごとに全種類数を更新できる。
- **計算量:** 種類数Aとして $O(AN)$ 時間、$O(A+256)$ 空間。

<a id="text-apply-many-centered-word-reversals-by-left-boundaries"></a>

## 同一中心を持つ多数の区間反転をまとめて適用する

元語と左端の列を与え、各左端から対称な右端までの区間を順に逆転する。全操作後の語を求める。

- **API:** `apply_concentric_interval_reversals(s,lefts)`。左端は0始まり。中央の空または一字の区間も可。
- **根拠:** 中心が固定で各反転は対応する鏡位置だけを交換する。外側から進み、ある対を覆う左端数の偶奇だけ管理すれば、各文字を高々一度の交換で配置できる。
- **計算量:** 操作数Qとして $O(N+Q)$ 時間、$O(N)$ 空間。

<a id="text-decode-six-named-byte-references-once"></a>

## 固定6種の名前付き参照だけを一度展開する

入力のバイト列からセミコロンで終わる指定6種の参照を認識し、対応する一字に置き換えた結果を求める。不明な表記はそのまま残す。

- **API:** `decode_six_named_byte_references(text)`。一度だけ展開したバイト列。認識する名前はamp, quot, apos, lt, gt, fraslだけ。数値参照や一般のHTML解析は対象外。fraslは競技問題の指定どおりASCIIの / にする。
- **根拠:** 入力だけを左から読み、認識できた参照の長さだけ消費する。各参照は他の参照の接頭辞でなく、生成した一字を再走査しないので入れ子風の表記を二重展開しない。
- **計算量:** $O(N)$ 時間・出力空間、出力以外の作業領域 $O(1)$。
- **出典:** [LC1410](https://leetcode.com/problems/html-entity-parser/)。

## 使用例

~~~cpp
#include "daily/string/ForbiddenWordWindowsAndMirrorBatches.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(decode_six_named_byte_references("&amp;lt;")==std::string("&lt;"));
    assert(advance_leftmost_lucky_digit_rewrite("477",100)=="477");
    assert(all_single_erase_positions_for_target("abba","aba")==std::make_optional(std::pair<std::size_t,std::size_t>{1,3}));
    assert(greatest_even_decimal_by_one_swap("527")=="572");
    auto w=maximin_equal_length_palindrome_collection("aaaaaa",3);
    assert(w->front()=="aa");
}
~~~
