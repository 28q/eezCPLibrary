---
title: 単交換の区間・語の四辺と文字規約の編集
documentation_of: ../../daily/string/WordQuotaRepairsAndBlockStatistics.hpp
---

独立した固定操作です。名前空間は `eez::daily`、添字は0始まり、区間は半開区間です。$N$ は入力長です。

<a id="text-longest-balanced-binary-factor-after-a-global-swap"></a>

## 一度の任意交換後に0と1が同数となる最長区間を求める

二進列の任意二位置を高々一度交換できる。交換後に0と1が同数になる連続区間の最大長と交換位置を求める。

- **API:** `longest_balanced_factor_after_one_swap(s)`。先に交換し、その後に区間を選ぶ。交換不要なら添字対なし。
- **根拠:** 区間の1と0の差は0または±2が必要。差が2なら区間の外に不足側の字が1個あればよい。これは長さが全体の少数側の個数の二倍以下である条件と同値。この長さ制限内の同差・差2の最古の接頭和を使う。
- **計算量:** $O(N)$ 時間・空間。

<a id="text-count-adjacent-word-pieces-with-matching-alphabet-sizes"></a>

## 隣接する二つの語片が同じ種類数の文字を持つ切り方を数える

左端、切れ目、右端を選ぶ。両側の非空な連続部分に現れる文字の種類数が等しくなる三点の組を数える。

- **API:** `count_adjacent_factor_pairs_with_equal_diversities(s)`。英小文字、長さ100万以下。
- **根拠:** 切れ目の左にある各字の最後の位置を降順、右で最初の位置を昇順に並べる。連続順位の位置差は、ちょうどその順位個の種類を含む端点数を与える。同じ種類数で左右の端点数の積を足す。
- **計算量:** 文字種A=26として $O(NA\log A)$ 時間、$O(N+A)$ 空間。

<a id="text-count-palindromic-five-digit-index-extractions"></a>

## 長さ5の回文になる数字添字の選び方を数える

数字列から5箇所を昇順に選び、選ばれた5桁が回文である場合の数を求める。

- **API:** `count_five_digit_palindrome_extractions(s)`。先頭0可。同じ5桁でも添字が違えば別。
- **根拠:** 真ん中の添字を固定し、左の二桁abと右の二桁baの個数の積を足す。中心を一つ動かす際は一桁頻度から対応する二桁頻度だけ更新する。
- **計算量:** $O(10^2N)$ 時間、$O(10^2)$ 空間。

<a id="text-choose-one-interval-of-cyclic-predecessors-for-least-word"></a>

## 一区間の英字を一段ずつ戻し辞書最小にする

英小文字列から非空区間を一つ選び、各字を直前の字に変える（aはz）。結果が辞書順で最小となる区間を求める。

- **API:** `least_word_predecessor_interval(s)`。操作は高々一回ではなく一回必須。
- **根拠:** aは変更すると悪化し、他の字は改善する。先頭のaを飛ばして最初の非aから次のaの直前まで伸ばす。全てaなら最後の一字だけを変える。
- **計算量:** $O(N)$ 時間、$O(1)$ 空間。

<a id="text-enumerate-four-distinct-dictionary-words-as-frame-edges"></a>

## 辞書語四本で四隅の字が一致する枠を全列挙する

等長で異なる辞書語から上・左・右・下に置く相異なる四語を選ぶ。左右辺は上から下、上下辺は左から右に読み、各隅の二文字が一致する全配置を求める。

- **API:** `enumerate_distinct_word_rims(words,emit)`。語長は非零。配置の内部は空で、行と列全体の一致を要求しない。
- **根拠:** 先頭字で分類した候補から左辺と右辺を選ぶと、下辺の最初と最後の字が決まる。この二字の対で分類した辞書から既使用語を除いて列挙する。
- **計算量:** D語・語長W・出力Tとして $O(DW\log D+D^3+T)$ 時間、$O(DW)$ 補助空間（バイト種数固定）。

<a id="text-enumerate-nonadjacent-one-words-under-index-sum-budget"></a>

## 1が隣接せず1の添字和が予算内の二進語を列挙する

長さNの二進語を、1が隣接せず1の全添字の和が指定上限を超えないように構成し、全て列挙する。

- **API:** `enumerate_cost_limited_nonadjacent_one_words(n,cap,emit)`。0始まり添字、N≤64。通知されるビューはコールバック中だけ有効。
- **根拠:** 構成した接頭辞に0を加えることは常に可能。1は直前が0または先頭で、残予算が現在の添字以上のときだけ選べる。各合法接頭辞は少なくとも一つ完成する。
- **計算量:** 出力数Tとして $O(NT+1)$ 時間、$O(N)$ 補助空間。

<a id="text-greatest-word-under-equal-neighbor-promotions"></a>

## 同じ隣接文字の合成で得る辞書最大の語を圧縮して求める

aをX個並べる。同じ隣接文字二つを次の英字一つに置き換えられる（zは不可）。得られる辞書最大語を求める。

- **API:** `greatest_word_from_adjacent_double_promotions(copies)`。Xはuint64。元の語や大量のzを展開しない。
- **根拠:** i段階上の字は元のaをちょうど2のi乗個必要とし、その個数の連続ブロックを二分木で合成すれば得られる。最も大きな字を先頭に置けるだけ置くことが、後続の文字に優先する。
- **計算量:** $O(26)$ 時間・空間。

<a id="text-count-cased-symbols-in-nested-multiplier-formula"></a>

## 括弧と後置倍率で表したラベル列の個数を集計する

大文字で始まり小文字を続けられるラベル、非空の括弧群、正整数の後置倍率からなる表記を与える。各ラベルの展開後の総数を展開せず求める。

- **API:** `count_symbols_in_grouped_formula(s)`。不正な括弧・ゼロ・先頭ゼロは拒否し、個数や積がuint64を超えれば例外。
- **根拠:** 右から読むと各ラベルや閉じ括弧の倍率が先に分かる。閉じ括弧で外側倍率を積み、開き括弧で以前の積に戻す。その時点の積がラベルの寄与。
- **計算量:** ラベル種類D・最大名長Wとして $O(N+NW\log(D+1))$ 時間、$O(N)$ 空間。

<a id="text-count-positive-decimal-words-from-allowed-digits-below-bound"></a>

## 指定した数字だけで表せる上界以下の正整数を数える

10進数字の集合とuint64の上界を与える。先頭ゼロのない通常表記で、指定数字だけを使う1以上の整数の個数を求める。

- **API:** `count_positive_decimals_using_digits_at_most(bound,digits)`。0は許容できるが、単独の0および先頭ゼロは対象外。重複指定可。
- **根拠:** 上界の桁と同じ、既に小さい、まだ数字が始まっていない、に分けて各桁を伸ばす。未開始は結果に数えないためuint64最大値の全桁許容でも正しく収まる。
- **計算量:** 上界の桁数Lとして $O(10L)$ 時間、$O(1)$ 補助空間（uint64）。

<a id="text-minimum-fixed-ascii-format-and-run-repair-edits"></a>

## 文字種・長さ・連続制限を全て満たす最少編集数を求める

文字列に挿入、削除、置換を1手で行える。長さ6～20、小文字・大文字・数字を各一つ以上含み、同字が三連続しないという固定規約を全て満たすまでの最少手数を求める。

- **API:** `minimum_ascii_word_policy_edits(s)`。ASCIIで規約適合を評価する固定の編集距離。実在の認証情報や認証サービスは扱わない。
- **根拠:** 長さが適正なら各ランの長さを3で割った商の和だけ置換すればよく、不足する文字種も同じ置換で補える。短い場合は必要な挿入を兼用。長い場合は必須削除を、長さを3で割った余りが0のランに1回、1のランに2回、残りには3回ずつの順に使うと置換削減量が最大。
- **計算量:** $O(N)$ 時間、$O(1)$ 空間。

## 使用例

~~~cpp
#include "daily/string/WordQuotaRepairsAndBlockStatistics.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto h=longest_balanced_factor_after_one_swap("100001"); assert(h.r-h.l==4);
    assert(count_adjacent_factor_pairs_with_equal_diversities("aba")==2);
    auto symbols=count_symbols_in_grouped_formula("K4(ON(SO3)2)2");
    assert(symbols.at("O")==14);
    assert(count_positive_decimals_using_digits_at_most(100,"1357")==20);
}
~~~
