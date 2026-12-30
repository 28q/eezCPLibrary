---
title: 接頭辞への単射割当・一致順序・出現頻度の最大化
documentation_of: ../../daily/string/NamedWordPrefixesAndBoundaryPlans.hpp
---

独立した固定操作です。名前空間は `eez::daily`、添字は0始まり、区間は半開区間です。$N$ は入力長です。

<a id="text-assign-distinct-nonempty-prefixes-minimum-total-length"></a>

## 辞書文字列間で重ならない非空略称の最小総長割当

相異なる非空語それぞれを、その語の非空接頭辞に短縮する。短縮後も全て相異なるように残す総文字数の最小を実現する長さを求める。

- **API:** `minimum_total_distinct_name_prefix_lengths(words)`。他の元語の全文と一致する略称も許す。
- **根拠:** トライ木の子の達成長を併合する。語が終端する節点はその語に必要。使われない非根の節点はその部分木で最長の割当を一つここまで縮める。深さ順に並べたベクトルは最長を縮める更新で成分ごと最小となり、併合と祖先での同じ更新でも優越性を保つ。
- **計算量:** 総長L・語数D。小さい集合を大きい集合に合わせ $O(L\log^2(D+2))$ 時間、$O(L+D)$ 空間。

<a id="text-count-dyck-words-containing-bracket-literal"></a>

## 指定した括弧列を途中に含む正しい括弧語を数える

括弧対の数Nと括弧語Pを与える。Pを連続部分として一度以上含む長さ2Nの正しい括弧語を数える。

- **API:** `count_dyck_words_containing_literal(pairs,pattern)`。Pは正しい括弧列でなくてもよい。空パターンは全ての語に含まれる。
- **根拠:** 現在の深さとPの一致接頭長を状態にして括弧を一字ずつ置く。一度Pに達した状態は吸収するので複数出現や重なりでも一語一回となる。深さが負にならず最後に0であれば正しい。
- **計算量:** パターン長Mに対して $O(N^2(M+1))$ 時間、$O(N(M+1))$ 空間。

<a id="text-match-complement-alphabets-for-question-and-star"></a>

## ? と * の対になる文字集合によるワイルドカード照合

? は指定集合に属する1文字、* は同集合に属さない文字からなる任意長列、その他はリテラルを表す。各入力文字列のパターン一致可否を求める。

- **API:** `DisjointClassStarPattern(pattern,good); matches(s)`。バイト単位。星は高々一個、空列にも一致する。
- **根拠:** 星以外の消費長は全て1なので、本文長が決まると星の対応部分も決まる。前後を固定して照合し、中間で許可集合の補集合への所属を確認する。
- **計算量:** 前処理 $O(P+A)$、照合 $O(N+P)$、保持 $O(P+256)$（Pはパターン長、Aは指定文字数）。

<a id="text-order-masked-dictionary-for-prescribed-first-matches"></a>

## 各クエリに対する最初の一致候補の指定を満たす辞書順序

同じ幅の辞書行には任意一字に合う穴を置ける。本文語とその最初の一致先としたい行の一覧に対し、全条件を満たす辞書順序を一つ求める。

- **API:** `order_dictionary_patterns_for_first_matches(patterns,requests)`。幅W≤12。辞書行は相異なる。穴は下線。入力語は穴を含まない。
- **根拠:** 各入力のマスク2のW乗通りを調べ、一致する他の行全てに対して指定行が先であるという辺を張る。指定行自身が合うことと制約グラフが非巡回であることが必要十分。
- **計算量:** 辞書D・照会Q・辺Eで $O((D+Q2^W)W\log(D+1)+E)$ 時間、$O(DW+E)$ 空間。

<a id="text-maximize-factor-length-times-allowed-ending-frequency"></a>

## 許可終端での部分文字列出現数とその長さの積の最大化

本文と禁止終端マスクを与える。非空部分語の長さと、禁止されていない位置で終わるその語の出現数の積を最大化する。

- **API:** `longest_times_allowed_end_frequency(s,forbidden)`。マスク0は許可、1は禁止。正の達成値がなければ空区間と0。
- **根拠:** 逆順テキストの許可始点を接尾辞順位上で累積する。圧縮接尾辞木の辺の内部では出現集合が変わらず、深いほど積が大きいから全節点だけで十分。許可されている実際の代表終端も復元する。
- **計算量:** 索引込み $O(N\log N)$ 時間・空間。

<a id="text-shortest-abbreviation-with-two-prefix-suffix-cuts"></a>

## 二通り以上に切れる接頭辞と接尾辞の最短略語を求める

二語S,Tに対し、非空なSの接頭辞と非空なTの接尾辞の連結として異なる二分位置を二つ以上持つ最短語を求める。

- **API:** `shortest_ambiguous_prefix_suffix_abbreviation(s,t)`。分ける二片は各々非空。
- **根拠:** 二箇所で切れるなら間の全境界でも切れるため、隣接する二つの境界があれば十分。それらの間の一文字を共有し、左片の1文字以上と右片の1文字以上を残す。Sの各該当位置に対しTで最も右の適格な一致位置が最短。
- **計算量:** $O(N+M)$ 時間、出力以外 $O(256)$ 空間。

<a id="text-group-preorder-arity-forest-labels-by-depth"></a>

## 前順走査の節点名・子数列から深さ別の森を復元

英字名,子数の組を各木の前順で並べたカンマ区切り表記を与える。元の兄弟順を保って深さ別に名前を取り出す。

- **API:** `preorder_arity_labels_by_depth(text)`。複数根および空の森を許す。子数は非負整数。
- **根拠:** まだ子を待つ祖先の残数をスタックに保存する。子を置く前に使い切った祖先を除くとスタック長が新しい深さとなる。最後の不足や余計な区切りも検出する。
- **計算量:** 入力長Nで $O(N)$ 時間・空間。

<a id="text-minimum-letter-changes-to-eliminate-all-nontrivial-palindromes"></a>

## 長さ2以上の回文を残さない最少置換と修復語を求める

英小文字列を一文字ずつ置換して、長さ2以上の連続回文がどこにもない語にする。最少置換箇所と結果を求める。

- **API:** `minimum_replacements_avoiding_short_palindromes(s)`。26英小文字を使用。
- **根拠:** 全ての非自明回文は長さ2か3の回文を内包する。各元文字について距離3以上で最大数の位置を残す問題になり、最左から距離を空けて採用するのが最適。残さない位置には左右2文字との衝突を避ける字を入れられる。
- **計算量:** $O(N)$ 時間、出力 $O(N)$ 空間。

<a id="text-find-a-factor-violating-full-alphabet-frequency-balance"></a>

## すべての区間で文字頻度差が1以内か反例区間を求める

本文中に一度でも現れる文字を対象とする。全ての非空部分文字列で任意の二字の出現数の差が1以内かを判定し、違反すればその区間を求める。

- **API:** `factor_disproving_full_alphabet_balance(s)`。ある区間内で現れない文字も0回として比較。
- **根拠:** 種類数をDとする。長さDの区間に全種類が1回ずつ現れるなら、隣の窓は同じ字を出し入れするため語は順列の繰り返しの一部になる。よって任意長でも出現数差は1以下。そうでない長さDの窓には0回と2回以上の文字がある。
- **計算量:** $O(N)$ 時間、$O(256)$ 空間。

<a id="text-assign-distinct-team-names-with-collective-primary-ban"></a>

## 同じ第一候補の一括使用禁止を守る略号を割り当てる

各対象に第一と第二の略号候補を与える。全て相異なる略号を選び、ある対象が第二を使った場合は同じ第一候補をもつ誰も第一を使わない条件を満たす割当を求める。

- **API:** `assign_team_codes_with_reserved_primaries(codes)`。各略号は任意の文字列。候補が同じ文字列でも選んだ方式を区別。
- **根拠:** 第一候補の重複群は一人だけ第一にしても第二を使う者が残るので全員が第二に確定。確定した第二を第一とする対象も第二に確定する。確定した第二同士が重ならなければ残りは全員第一で条件を満たす。
- **計算量:** 略号長上限W・対象数Dで $O(D(W+1)\log(D+1))$ 時間、$O(D(W+1))$ 空間。

## 使用例

~~~cpp
#include "daily/string/NamedWordPrefixesAndBoundaryPlans.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto w=shortest_ambiguous_prefix_suffix_abbreviation("sarana","olahraga");
    assert(w && w->size()==4);
    assert(count_dyck_words_containing_literal(2,"((")==1);
    assert(!factor_disproving_full_alphabet_balance("abcab"));
}
~~~
