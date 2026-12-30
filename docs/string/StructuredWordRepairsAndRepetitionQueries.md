---
title: 半回文分割・周期文字列の照合・部分文字列数
documentation_of: ../../daily/string/StructuredWordRepairsAndRepetitionQueries.hpp
---

独立した固定操作です。名前空間は `eez::daily`、添字は0始まり、区間は半開区間です。$N$ は入力長です。

<a id="text-match-pattern-with-once-per-position-letter-map"></a>

## 各字を一度だけ指定の別字に変えられるパターンの全一致位置を求める

パターンの各位置で、許された有向の一文字置換を高々一回だけ行える。本文の部分文字列に一致する全開始位置を求める。

- **API:** `matches_after_single_step_letter_substitutions(text,pattern,rules)`。パターンは非空。置換の推移閉包は取らない。
- **根拠:** 入力字ごとに、その字へ直接変えられるパターン位置をビット化する。本文の各字で一致中の接頭辞を一位置シフトし、その字のマスクとの積を取る。最終ビットの立つ位置が全一致。
- **計算量:** 語長M、本文長N、規則数Rで $O(R+256M+N\lceil M/64\rceil)$ 時間、マスク $O(256\lceil M/64\rceil)$。

<a id="text-fewest-binary-power-five-word-pieces"></a>

## 二進表記の5の冪だけに分ける最少語片数を求める

二進語を、先頭ゼロのない5の非負整数冪の二進表記だけに分割する。最少片数を達成する切れ目を求める。

- **API:** `fewest_binary_power_of_five_pieces(s)`。1は $5^0$。空入力は0片。固定64bit以内という仮定はない。
- **根拠:** 二進各桁に5を掛け繰上げを処理し、長さN以下の全冪をトライ木に登録する。各開始点から一致する冪の終点にだけ遷移する最短路DPで切れ目も記録する。
- **計算量:** $O(N^2)$ 時間・空間。

<a id="text-grade-fixed-digit-expression-under-reparenthesization"></a>

## 加算乗算式の正答と括弧の付け違いに対応する答えを分類する

一桁非負整数と +, * の式を与える。掛け算優先の正答と、順番を保って括弧だけを変更して達成できる解答を区別する。

- **API:** `grade_add_multiply_parenthesizations(expression,limit); points(answer)`。解答範囲は0からlimit。公開フィールドcorrect_score_valueは正答をlimit+1で打ち切った値。構文は交互の一桁と二演算に限定。
- **根拠:** 区間の最後の演算子で二分し、左右の到達値を全結合する。上限超過は一つの番兵として残す。加算乗算は非負なので0倍を正しく処理すれば再び上限以下になる場合も失わない。
- **計算量:** 項数D・上限Vで $O(D^3(V+2)^2)$ 時間、$O(D^2(V+2))$ 空間。各解答 $O(1)$。

<a id="text-minimum-edits-for-semi-palindromic-partition"></a>

## 各区間の添字剰余別部分列を回文にする K 分割の最小置換回数

語をちょうどK片に分ける。各片の長さの真の正約数dを一つ選び、各添字をdで割った余りごとの文字列が回文になるようにする。最少置換数を求める。

- **API:** `minimum_semipalindrome_partition_changes(s,k)`。片長は2以上。約数は片ごとに独立。
- **根拠:** d固定で最初と最後のd字ブロックの同じ列の不一致数を、内側の最適変更数へ足す。各距離の不一致接頭和でブロック対を定数時間にし、全dの最小を区間費用とする。最終段は通常のK分割DP。
- **計算量:** $O(N^2\log N+KN^2)$ 時間、$O(N^2)$ 空間。

<a id="text-partition-word-into-pieces-with-exact-marker-count"></a>

## 指定文字が各区間にちょうど K 個となる連続分割数

指定文字と正整数 K が与えられる。文字列を非空連続区間に分割し、各区間で指定文字の出現数が K となる分割数を求める。

- **API:** `count_partitions_with_exactly_k_markers(s,k,marker)`。印以外は全て中立文字。全印数が0のときは0。
- **根拠:** 印の順序は保たれるのでK個ずつの組分けは一意。ある組の最後の印と次の組の最初の印の間だけで境界を選べ、候補数は両位置の差。各境界の選択は独立。
- **計算量:** $O(N)$ 時間、$O(1)$ 空間。

<a id="text-locate-a-repeated-word-in-another-finite-repetition"></a>

## A の X 回反復内の B の Y 回反復の最左出現位置

語AをX回連結した有限語の中で、語BをY回つなげたものが部分文字列となる最左位置を求める。

- **API:** `first_power_substring_in_power(a,b,x,y)`。空の探す語は位置0。展開長がuint64を超えたら例外。回数分の展開はしない。
- **根拠:** 開始位相はAの一周分で十分。比較長を両語長の和から最大公約数を引いた値以下に抑え、KMPで探す。そこまで一致すればFine–Wilfの周期性より両無限周期語は同位相から一致する。有限長で収まる位相だけを調べる。
- **計算量:** $O(\lvert A\rvert+\lvert B\rvert)$ 時間・空間。

<a id="text-reorder-all-fixed-width-blocks-to-match-word"></a>

## 等長ブロックの並べ替えによる二文字列の一致構成

二語をそれぞれK個の等幅ブロックに切る。元の全ブロックを各一度使い目標語と完全一致する順序を一つ求める。

- **API:** `reorder_equal_width_word_blocks(source,target,blocks)`。等長の非空語と、その長さを割り切る正のK。重複ブロックは元添字を区別。
- **根拠:** 等しいブロックを同じ袋に入れ、目標の順に一致する袋から一枚取る。各値の在庫が同じことが必要十分で、同じ袋内の選択は他の袋に影響しない。
- **計算量:** $O(N\log(K+1))$ 時間、$O(K)$ 補助空間。比較には元語のビューを使用。

<a id="text-count-distinct-square-substrings-without-hashing"></a>

## 同じ語を二回連結した相異なる連続部分語を数える

本文に連続して現れる $XX$（Xは非空）を、位置が異なっても同じ語なら一つと数える。

- **API:** `count_distinct_contiguous_square_words(s)`。バイト順。乱択ハッシュは使わない。
- **根拠:** 半長hを固定すると、開始位置とh個後ろのLCPがh以上の位置だけが候補。候補の半語を接尾辞順位順に見て、直前の候補とh字違うものだけを数える。異なる半長間は重複しない。
- **計算量:** 接尾辞索引構築後 $O(N^2)$ 時間、索引以外 $O(1)$ 空間。

<a id="text-enumerate-distinct-minimal-parenthesis-erasure-results"></a>

## 最少個の括弧を消して得る正しい文字列を全列挙する

一般文字と丸括弧を含む語から括弧だけを最小回数削除し、残る括弧を正しく対応させる。相異なる全ての結果語を求める。

- **API:** `all_minimum_parenthesis_deletion_results(s)`。明示全列挙用に28バイト以下。空語も解として返す。
- **根拠:** 左から走査して対応しない左右括弧を数えると、それぞれの最少削除数が決まる。その個数だけ消すDFSで、深さが負になる枝や残り字数で閉じきれない枝を除き、同じ完成語を集合で統合する。
- **計算量:** 探索 $O(2^N)$ 節点。異なる完成語数Dとして比較・格納を含め最悪 $O(2^N N\log(D+1))$ 時間、$O(N(D+1))$ 空間。

<a id="text-count-hyphenated-words-across-text-chunk-boundaries"></a>

## 分割入力にまたがるハイフン語の完全一致回数を数える

順に届く断片をつなぎ、英小文字と左右の小文字に挟まれたハイフンのみでできる極大語を数える。断片境界にまたがる語や連結ハイフンも扱う。

- **API:** `ChunkedHyphenatedWordCounter; append(chunk); finish(); count(word)`。一連の入力後にfinishする。countは確定済みの語だけを返す。
- **根拠:** 語末かもしれないハイフンを保留し、次が小文字なら連結し、それ以外なら区切りとして語を確定する。断片境界では保留を解消しないので連結してから数えた場合と一致する。
- **計算量:** 総入力長N、語種類D、最長語長Wで、辞書の文字比較込み構築 $O(N+(N+1)W\log(D+1))$、語照会 $O(W\log(D+1))$、保持 $O(N)$。

## 使用例

~~~cpp
#include "daily/string/StructuredWordRepairsAndRepetitionQueries.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(count_distinct_contiguous_square_words("abcabcabc")==3);
    assert(minimum_semipalindrome_partition_changes("abcac",2)==1);
    assert(first_power_substring_in_power("abc","bca",3,2)==1);
    auto g=grade_add_multiply_parenthesizations("3+5*2");
    assert(g.points(13)==5 && g.points(16)==2);
}
~~~
