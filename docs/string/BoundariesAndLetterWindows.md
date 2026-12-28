---
title: 文字列の両端編集・辞書制約と部分列配置
documentation_of: ../../daily/string/BoundariesAndLetterWindows.hpp
---

独立した固定操作です。名前空間は `eez::daily`、添字は0始まり、区間は半開区間です。$N$ は入力長です。

<a id="text-erase-uniform-pairs-of-end-blocks"></a>

互換用の見出しです。現在のカタログでは [統合先の解説](ConstrainedWordErases.hpp.html#uniform-double-ended-peeling) に一本化しています。旧APIとこのリンク先は引き続き使えます。

## 両端から同じ文字の非空ブロックを消して最短にする

語に対し、同じ文字だけでできた左右の非空な端ブロックを互いに重ならないように一つずつ選び同時に消す操作で、残る語長を最小にする。

- **API:** `shortest_after_matching_end_run_erasures(s)`。空語・1字にも対応。削り切れる場合は空区間。
- **根拠:** 両端が同字で途中に異字がある場合、片側のrunを残したままではその次の種類同士を消せない。従って左右のrunを全て消す選択が最適。残りが1色なら長さ2以上で両側に分けて全部消せる。
- **計算量:** $O(N)$ 時間、$O(1)$ 空間。

<a id="text-greatest-fragment-of-any-k-cut"></a>

## 指定個数への全分割で現れうる最大の1片を選ぶ

語と正の個数に対し、非空の連続片へその個数ちょうどに切り分けたとき、いずれかの分割で得られる辞書順最大の片を求める。

- **API:** `largest_fragment_among_k_pieces(s,k)`。符号なしバイト順。候補が同じ綴りなら任意の有効区間。
- **根拠:** $k=1$ の場合は全文。そうでない場合、各開始位置から採れる最長片は、接尾辞を $N-k+1$ 字で切ったもの。この長さでの切詰めは辞書順を逆転させない。二候補の不一致までの一致区間をまとめて飛ばす最大接尾辞法で最良の開始位置を得る。
- **計算量:** $O(N)$ 時間、$O(1)$ 空間。

<a id="text-minimum-span-three-ordered-literals"></a>

## 3個のリテラルが順に非重複で現れる最短区間を求める

語と順序付きの3リテラルに対し、それぞれの出現がこの順で重ならず、両方の間隙を任意長としてよいときの最短区間を求める。

- **API:** `shortest_three_literal_gap_match(s,left,middle,right)`。各片は空でもよい。全て空なら先頭の空区間。
- **根拠:** 中央片の出現ごとに、左片のうち最後に置けるものと右片のうち最初に置けるものが最短。KMPの三つの昇順出現列を単調ポインタで結び付ける。
- **計算量:** パターン総長 $P$ に対して $O(N+P)$ 時間・空間。

<a id="text-count-divisible-by-terminal-decimal-digit"></a>

## 末尾の非零桁で割り切れる十進区間を数える

十進語に対し、部分文字列の末尾の桁が非零かつその桁で表記値が割り切れる区間の個数を求める。

- **API:** `count_decimal_substrings_divisible_by_last_digit(s)`。先頭0を含む区間も区間位置ごとに数える。答えがuint64を超えれば overflow_error。
- **根拠:** 法1から9ごとに、現在位置で終わる各剰余の区間数を保つ。桁 $d$ を加えると剰余は $(10r+d)\bmod m$ に移り、長さ1の区間も始まる。末尾桁の法で剰余0だけを答えに加える。
- **計算量:** $O(N)$ 時間、$O(1)$ 空間（十進で45剰余状態）。

<a id="text-swap-word-initials-to-new-names"></a>

## 二語の頭文字を交換して両方とも未登録になる順序対を数える

相異なる名前の集合に対し、二つの名前の頭文字を交換するとどちらも元集合にない名前になる順序付きの選び方を求める。

- **API:** `count_legal_initial_swap_name_pairs(names)`。各名前は非空で頭文字は英小文字。重複した入力はエラー。
- **根拠:** 接尾辞ごとに、それを持つ頭文字の集合を集める。二つの頭文字を固定したら両者に共通の接尾辞は使えず、片方にだけある接尾辞同士の選択は独立。積を両順序分足す。
- **計算量:** 語数 $M$、異なる接尾辞数 $D$、最長語長 $L$ に対し $O(ML\log(M+2)+26^2D)$ 時間、文字保存を含め $O(ML+26^2)$ 空間。

<a id="text-pack-two-disjoint-palindromic-embeddings"></a>

## 互いに文字位置を使い回さない二つの回文部分列の長さ積を最大化する

語に対し、共通の添字を使わない二つの回文部分列を採るとき、長さの積の最大値を求める。

- **API:** `maximum_disjoint_subsequence_palindrome_product(s,max_n)`。既定長上限21、絶対上限24。入力が短く2列を採れないときは0。
- **根拠:** 各ビット集合が表す語について両端とその内側から回文性を求める。各集合に含まれる最長回文部分集合も小さい方から更新する。1本目の回文集合を固定し補集合の最長回文と組にする。
- **計算量:** $O(N2^N)$ 時間、$O(2^N)$ 空間。

<a id="text-longest-window-avoiding-any-dictionary-entry"></a>

英小文字専用のこのAPIに加え、一般のバイト列向けの[別実装と旧API](ForbiddenWordWindowsAndMirrorBatches.hpp.html#text-longest-factor-free-of-a-forbidden-dictionary)も利用できます。

## 禁止辞書のいずれも部分語に含まない最長の連続区間を返す

英小文字列と英小文字の禁止語一覧に対し、禁止語を含まない最長の連続部分文字列を求める。

- **API:** `longest_window_without_dictionary_factor(s,forbidden)`。空の禁止語があれば正長の有効区間なしとして空区間を返す。
- **根拠:** Aho–Corasick の各状態で、その失敗祖先にある最短禁止語の長さを事前に求める。右端を伸ばすたび最も遅い禁止語の開始位置より左端を先に進める。それ以外の左端制限は既に単調に保たれている。
- **計算量:** 状態数 $V$、辞書総長 $T$、語数 $M$ として $O(N+T+M+26V)$ 時間、$O(M+26V)$ 空間。

<a id="text-suffix-best-dictionary-entry"></a>

## 最長の接尾辞を共有し同点なら最短の辞書語を選ぶ

辞書と問い合わせ語に対し、共通接尾辞長が最大で、次に辞書語長が最小、最後に元添字が最小の候補を求める。

- **API:** `LongestSuffixDictionaryChoice(words); choose(s)`。英小文字。空語も登録・照会できる。
- **根拠:** 逆順トライの各節に、その部分木で最短かつ最初の候補を保存する。問い合わせの末尾から到達した最深節は最大の共通接尾辞長に対応し、保持された候補が残りの優先順も満たす。
- **計算量:** 総語長 $T$、語数 $M$、節数 $V$ に対し構築 $O(T+M+26V)$ 時間・$O(26V)$ 空間。照会は語長に線形。

<a id="text-complete-windows-with-local-letter-limit"></a>

## 各出現文字が同じ指定回数で近接字の飛び幅も小さい区間を数える

英小文字列と正整数に対し、区間内の各文字種がちょうど指定回数現れ、隣接文字の順位差も上限以下である区間数を求める。

- **API:** `count_uniform_repetitions_with_local_jumps(s,k,max_jump)`。順位はaからzの0–25。飛び幅上限の既定値2。
- **根拠:** 文字種数 $d$ を固定すると長さは $dk$。飛び幅が大きすぎる隣接辺を越えずにその長さの窓を走査し、頻度がちょうど $k$ の文字種数が $d$ なら、他の文字を置く余地はなく条件が成立する。
- **計算量:** $O(26N)$ 時間、$O(26)$ 空間。

<a id="text-minimum-width-of-anagram-tiles"></a>

## 等幅に切った全ブロックの文字袋が一致する最小幅を求める

語に対し、同じ長さの連続ブロックに切り分けると全て互いにアナグラムになる最小のブロック幅を求める。

- **API:** `shortest_equal_anagram_block_width(s)`。バイト単位。全体を1枚にする幅は非空なら常に有効。
- **根拠:** 候補は全長の約数だけ。小さい順に先頭ブロックの頻度を他の各ブロックと比較し、一致した最初の幅を返す。
- **計算量:** $D$ を長さの約数数として $O(256ND)$ 時間、$O(256)$ 空間。

<a id="text-equalize-distinct-letter-counts-by-one-cross-swap"></a>

## 二語の間で一字ずつ交換し文字種数を等しくする

二つのバイト列から一字ずつ選び、一度だけ交換する。交換後の二列の異なる文字数が等しくなる位置の組を求める。

- **API:** `one_cross_swap_balancing_alphabets(a,b)`。0始まりの位置対。実現不能または一方が空ならなし。同じ値の文字同士の交換も一手。全てのバイト値に対応する。
- **根拠:** 交換で文字種数が変わるのは、最後の一個を失う種類と、元々なかった種類を得る場合だけ。両語に出現する種類の各組を試し、同字は変化なしとして別に扱う。代表として各字の最初の出現位置を返せばよい。
- **計算量:** 固定バイト alphabet で $O(N+M+256^2)$ 時間・$O(256)$ 空間。
- **出典:** [LC2531](https://leetcode.com/problems/make-number-of-distinct-characters-equal/)。

## 使用例

~~~cpp
#include "daily/string/BoundariesAndLetterWindows.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(one_cross_swap_balancing_alphabets("abcc","aab"));
    auto r=shortest_after_matching_end_run_erasures("cabaabac"); assert(r.first==r.second);
    assert(largest_fragment_among_k_pieces("dbca",2)->second==3);
    assert(shortest_three_literal_gap_match("xxabca","a","b","c")->first==2);
    assert(count_decimal_substrings_divisible_by_last_digit("12936")==11);
    assert(count_legal_initial_swap_name_pairs({"coffee","donuts","time","toffee"})==6);
    assert(maximum_disjoint_subsequence_palindrome_product("bb").product==1);
    auto q=longest_window_without_dictionary_factor("abcdef",{"cd"}); assert(q.second-q.first==3);
    assert(LongestSuffixDictionaryChoice({"abcd","bcd","xbcd"}).choose("cd")==1);
    assert(count_uniform_repetitions_with_local_jumps("igigee",2)==3);
    assert(shortest_equal_anagram_block_width("abba")==2);
}
~~~
