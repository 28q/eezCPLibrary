---
title: 文字列集合の分割・文字制約の数え上げ・整形
documentation_of: ../../daily/string/WordCorpusCountsAndLayouts.hpp
---

独立した固定操作です。名前空間は `eez::daily`、添字は0始まり、区間は半開区間です。$N$ は入力長です。

<a id="text-sum-word-frequency-products-over-dictionary-phrases"></a>

## 辞書文字列の連結における文字頻度の単項式評価の総和

文字頻度を変数とする単項式のリストに対し、辞書から重複を許してd語選んだ全ての句での評価値の和をdごとに求める。

- **API:** `sum_letter_monomials_over_dictionary_phrases(dict,terms,k)`。英小文字。単項式は相同文字を別因子として並べ、次数10以下。空単項式は定数1。
- **根拠:** 各因子をどの追加語に由来させるかで積を展開する。最後の一語が受け取る因子部分集合を全ての割当てについて足すと、同じ文字の係数も含めて多項式の展開と一対一になる。
- **計算量:** 総辞書長L、語数M、各単項式の次数dで $O(L+\sum(M2^d+K3^d))$ 時間、最大次数Dで $O(M+2^D+K)$ 空間。

<a id="text-minimize-shared-vocabulary-of-two-sentence-languages"></a>

## 文字列集合を二群に割り振る共通要素数の最小化

集合の列と異なる群に属することが確定した最初の2集合が与えられる。他の集合をどちらか一方の群に割り当てたとき、両群の和集合の共通部分の要素数を最小化する。

- **API:** `minimum_shared_bilingual_vocabulary(sentences)`。少なくとも二文。文中の同じ単語を何度使っても1種類。
- **根拠:** 各語を容量1の入口と出口に割り、文から語入口・語出口から文に十分大きな容量の辺を置く。両側の文に属する語だけが費用1で分断され、それ以外の語に費用は不要。固定二文間の最小カットに等しい。
- **計算量:** 文数と異語数からなる頂点数V、出現回数と異語数からなる辺数EでDinic $O(V^2 E)$、語辞書の文字列比較を別途要する。空間 $O(V+E)$ と辞書文字列。

<a id="text-find-dictionary-words-with-endpoints-fixed-and-interior-scrambled"></a>

## 両端以外を並べ替えた形で本文に現れる辞書語を求める

辞書語の最初と最後の字を固定し内部のみ並べ替える。本文中にいずれかのこの形で連続出現するかを各語について判定する。

- **API:** `dictionary_hits_with_scrambled_interiors(text,words)`。英小文字、辞書語は非空。ハッシュ衝突に依存せず一致を判定する。
- **根拠:** 長さ・両端・全字の出現頻度が同じなら内部だけの置換で一致し、必要性も明らか。語長ごとに本文の窓頻度を更新し、初めて出た署名を削除しても既得の語は失われない。
- **計算量:** 総辞書長L、長さ種類H、辞書語数M、本文長Nで $O(26(L+HN)\log(M+1))$ 時間、$O(26M)$ 補助空間。

<a id="text-unrank-binary-words-with-short-interval-popcounts"></a>

## 短い各区間の1の個数を指定してK番目の二進列を構成する

長さNと複数の短区間ごとの1の正確な個数を与える。全条件を同時に満たす二進列を辞書順に並べたときのK番目を求める。

- **API:** `unrank_bit_word_with_short_range_counts(n,rules,rank)`。半開区間の長さ1..16。Kは1始まりの正の64ビット値。
- **根拠:** 直前W−1個のビットが分かれば、新しい位置を末端とするすべての条件を検査できる。後続の通り数をKで飽和させ、先頭0分の通り数と順位を比較して順に復元する。
- **計算量:** 最大区間幅W、規則数Rで $O((N+R)2^W)$ 時間、$O(N2^W+R)$ 空間。

<a id="text-expect-palindromes-along-random-single-erasures"></a>

## 一様ランダムな反復一点削除後の回文状態数の期待値

毎回残る位置から一様に一つ選び、空語まで削除する。各削除の直後にできる語が回文の回数の期待値を求める。

- **API:** `expected_palindromes_after_random_erasures(s)`。初期語は数えず、削除して得る空語は回文。三次時間のためN≤2500を明示する。
- **根拠:** 長さkに残る添字集合は一様である。区間内の長さkの回文部分列数は片端ずつ除いた和から重複を引き、両端が一致すれば長さk−2を包んだ分を足す。長さごとの結果を二項係数で割って合計する。
- **計算量:** $O(N^3)$ 時間、長さ層を回して $O(N^2)$ 空間。

<a id="text-enumerate-single-stack-transcriptions-between-words"></a>

## 一つのスタックで指定語を出力する全ての入出力手順を列挙する

入力語を左からスタックに取り入れ、末尾から出力できる。指定語になる入出力操作列を辞書順で全て列挙する。

- **API:** `enumerate_word_stack_transcriptions(source,target,emit)`。iはpush、oはpop。コールバック引数のstring_viewは呼出中だけ有効。
- **根拠:** pushは未読文字があれば可能。popはスタック先頭が目標の次字と一致するときだけ可能。分岐をこの順で全探索すれば正しい列を漏れ・重複なく辞書順に出力する。
- **計算量:** 長さN、訪問した操作接頭辞数Pで $O(P)$ 時間とコールバック費用、$O(N)$ 補助空間。Pは最悪指数的。

<a id="text-align-ragged-token-lines-with-minimal-padding"></a>

## 行ごとの単語列を最少の空白で縦に揃える

単語数が異なってよい複数行を与える。各行のj番目の語を共通の最小開始列に揃え、行末空白を作らず整形する。

- **API:** `align_ragged_word_columns(lines)`。既存の空白でトークンに分割する。列幅はバイト数。
- **根拠:** j列目の開始からその列の最大語長と1個の空白だけ次を離せば全行で重ならない。最長語を持つ行が必要な幅を下から制限し、最小である。
- **計算量:** 入力長I・出力長Oで $O(I+O)$ 時間・空間。

<a id="text-recode-postfix-tree-as-reverse-breadth-first"></a>

## 後置記法の二分構文木を逆幅優先列に変換する

小文字を葉、大文字を二項演算子とする後置記法を与える。これを構文木にして根からの幅優先順を逆にした記号列に変換する。

- **API:** `reverse_level_order_of_postfix_tree(s)`。値を評価せず構造だけを変換する。木にならない記述は例外。
- **根拠:** 記号ごとに葉を積むか直近二根を左右の子として新根を積むと、連続する後置表現の根を保てる。最後の根から子を左・右の順でキューに入れて逆出力する。
- **計算量:** $O(N)$ 時間・空間。

<a id="text-rank-lines-by-whole-ascii-keyword-occurrences"></a>

## 独立した単語としてのキーワード出現数が最大の行を選ぶ

指定キーワードと複数の文を与える。英字以外で区切って大文字小文字を同一視し、キーワードが現れる延べ回数が最大の行を全て求める。

- **API:** `most_keyword_rich_lines(keywords,lines)`。キーワード重複は一つにまとめ、同一行の繰り返しは数える。
- **根拠:** 各行を極大な英字列に分ければ丸ごとの一語のみ数えられる。現在最大の行だけを保ち、同点なら後ろに足すので元順も保てる。
- **計算量:** 総入力長L、キーワード種類Kで $O(L\log(K+1))$ 時間、辞書と最長単語と出力分の空間。

<a id="text-lay-out-sorted-names-column-major-with-a-line-cap"></a>

## 幅制限に収まる最多列で名前を縦順に整列する

名前一覧と行幅、列間隔を与える。名前を辞書順にし、縦に読み進める順で、共通列幅と最多列数を満たす表に配置する。

- **API:** `sorted_column_major_directory(names,width,gap)`。各名前は非空で単独で行幅に収まる。名前の長さはバイト数。
- **根拠:** 最大名長wを使えば、C列の必要幅はCw+(C−1)gap。許される最大列数から行数を切上げで求め、順位iをi mod 行数の行に置く。
- **計算量:** M語、比較1回の最長文字数W、入出力長Lで $O(MW\log M+L)$ 時間、$O(L+M)$ 空間。

## 使用例

~~~cpp
#include "daily/string/WordCorpusCountsAndLayouts.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(minimum_shared_bilingual_vocabulary({ {"a"},{"b"},{"a","b"} })==1);
    assert(unrank_bit_word_with_short_range_counts(3,{ {1,2,1} },2)=="011");
    assert(reverse_level_order_of_postfix_tree("abC")=="baC");
}
~~~
