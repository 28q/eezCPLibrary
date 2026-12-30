---
title: 文・書誌・記録の索引と固定形式の判定
documentation_of: ../../daily/string/DocumentIndexesAndLiteralRecords.hpp
---

独立した固定操作です。名前空間は `eez::daily`、添字は0始まり、区間は半開区間です。$N$ は入力長です。

<a id="text-inflect-literal-dictionary-plurals-with-exceptions"></a>

## 例外辞書と優先順位付きの語尾規則で複数形を作る

英小文字の単語と例外の単複対応を与える。例外、子音+y、指定の語尾、その他の優先順で固定規則の複数形を返す。

- **API:** `inflect_deli_plural(s,irregular)`。英語一般を推定せず、末尾o/s/ch/sh/xにはesを付ける問題の限定規則。
- **根拠:** 例外の一致で終了し、それ以外の語では最後の一字か二字が決める互いに優先順のある分岐をそのまま適用すればよい。
- **計算量:** 語長N、例外数E、結果長Rで $O(N\log(E+2)+R)$ 時間、出力 $O(R)$ 空間。

<a id="text-validate-nested-capacity-token-records"></a>

## 符号付き入れ子表記の対応と直接子の重み和制約の検査

負整数をその絶対値を重みとする節点の開始、同じ正整数を終了とする非空列が与えられる。入れ子の対応が正しく、各節点の直接の子の重み和が自身の重みより小さいか判定する。

- **API:** `invalid_capacity_nesting_position(tokens)`。一つ閉じた後に次の外側容器を置ける。0は不可。
- **根拠:** 現在の親に子を入れる時にその容量だけ余裕を減らし、厳密不等式を壊せばその場で却下。閉じる時は直近の開きだけに対応する。残量で比較し子の合計のオーバーフローを避ける。
- **計算量:** $O(N)$ 時間、最大深さDで $O(D)$ 空間。

<a id="text-batch-reshelve-returned-titles-by-current-predecessor"></a>

## 返却された本を著者順で戻すための直前の本を順に求める

著者・書名で並ぶ蔵書と、貸出・返却・再配置の記録を与える。再配置のたび、返却置場の各本を正しく置くための直前の本を求める。

- **API:** `BatchedBookReshelving(author_title); borrow(t); return_book(t); shelve()`。書名は一意。貸出中・返却待ち・棚上の三状態を区別する。
- **根拠:** 固定の全順序に番号を付けて棚上と返却待ちを順序集合に分ける。小さい番号から挿入すれば、新しく戻した本も前方候補に含む正しい直前本が得られる。
- **計算量:** 蔵書N冊、返却待ちR冊で構築 $O(N\log N)$、貸出・返却 $O(\log N)$、再配置 $O(R\log N)$ の比較と文字列コピー費用。

<a id="text-index-document-lines-for-fixed-boolean-word-queries"></a>

## 単語照会の文書条件と表示行を分けて索引する

文書ごとの行列に対し、指定単語・両方・いずれか・不含を照会する。条件を満たす文書の該当行を、否定なら文書全行を求める。

- **API:** `TermDocumentLines(docs); query(op,a,b)`。英字を小文字化。ANDは同じ行でなく同じ文書に両方あればよい。指定の4形式のみ。
- **根拠:** 単語ごとの文書別行リストを作る。ANDは文書集合の積を先に取り、その各文書内では二つの語のいずれかを含む行を表示する。ORは文書ごと和、NOTは文書単位の補集合。
- **計算量:** 構築は総文字数L・文書数D・異語数Vで $O(L\log(V+D+1))$、照会は参照した投稿数Pと出力長Tに対して $O((D+P)\log(D+1)+T)$ に語検索を加える。

<a id="text-histogram-word-lengths-with-line-break-hyphenation"></a>

## 行末ハイフンでつながる語を含め英字数の分布を求める

複数行の文章で、語中のハイフンとアポストロフィを数えず、行末ハイフンは次行に繋ぐ。各語長が何回現れるかを求める。

- **API:** `joined_word_length_histogram(lines)`。英字以外は上記二記号を除き区切り。入力行そのものは改変しない。
- **根拠:** 進行中の語の英字数だけ保持する。行末でハイフンが残る場合以外は語を確定して頻度を増やすため、折り返した一語を二重に数えない。
- **計算量:** 総長L・異なる語長Hで $O(L\log(H+1))$ 時間、$O(H)$ 空間。

<a id="text-minimize-alternating-name-values-with-per-class-caps"></a>

## 母音・子音の交互列で評価値と辞書順を最小にする

英大文字の各値をAから周期9の1..9とし、母音・子音は別の使用上限を持つ。母音始まりの交互列で両群の総値を最小化し、同点で辞書最小にする。

- **API:** `least_alternating_name_by_letter_values(n,vowel_limit,consonant_limit)`。既定の一字当たりの上限は母音21回・子音5回。作れない長さは例外。
- **根拠:** スロット数は各群独立に固定され、より安い字に空きがあれば交換で改善する。同値は小さい字から詰めて採用し、選ばれた文字を群ごとに辞書順に並べる。
- **計算量:** 固定英字で $O(N\log(N+1))$ 時間、$O(N)$ 空間。

<a id="text-replay-fixed-target-letter-guess-record"></a>

## 文字の初出列における目標文字全充足・非目標文字数閾値の初到達判定

目標文字列の相異なる文字集合と入力文字列が与えられる。再出現した入力記号を無視し、目標文字が全て現れる時点と、目標外文字種数が上限に達する時点のどちらが先かを求める。

- **API:** `replay_literal_letter_guesses(word,guesses,limit)`。答え・履歴は両方明示される。推測の提案や未知語の復元はしない。
- **根拠:** 答えの異なる字と入力済みの字を別に記録し、新しい入力だけで残り種類数か外れ数を更新する。最初の終了条件成立時点で打ち切る。
- **計算量:** $O(N+G)$ 時間、バイト文字で $O(1)$ 補助空間。

<a id="text-create-keyword-in-context-title-index"></a>

## キーワードの出現ごとに前後の書名を示す索引を作る

書名一覧と除外語集合に対し、除外語でない各語の出現をキーワード順に並べ、その位置だけを大文字にした元書名を添える。

- **API:** `keyword_in_context_title_index(titles,lowercase_stop)`。同一キーワードでは書名の入力順、同じ書名内では出現順。バイト位置を返す。
- **根拠:** 各英字の連続区間は一つの候補。小文字化した語・書名番号・位置というキーで並べることで、同点条件を保ち、各出現を一度だけ強調できる。
- **計算量:** 出現数H・最大語長W・出力長T・入力長L・除外語数Dで $O(L\log(D+1)+WH\log(H+1)+T)$ 時間。

<a id="text-find-rows-agreeing-in-two-table-fields"></a>

## 表の異なる二行で一致する二列を証拠付きで検出する

文字列の長方形テーブルで、異なる二つの行と二つの列を取り、二行の値が両列でそれぞれ一致する例を求める。

- **API:** `find_repeated_pair_of_table_fields(table)`。空の値と同じ行内容も可。行全体の一致は必要としない。
- **根拠:** 各文字列を整数IDにし、列対を固定して行順に二つの値の組を記録する。同じ組が二度出ることと求める四箇所の一致は同値。
- **計算量:** 行R・列Cで $O(C^2 R\log(R+1))$ の整数比較に文字列辞書構築を加え、入力ID $O(RC)$ と各列対 $O(R)$ の作業領域。

<a id="text-minimize-width-of-overlapping-height-two-strips"></a>

## 二整数列の相対シフトで重なりの和を3以下とする最小外幅

各値が1または2の二整数列が与えられる。一方を整数だけ相対シフトし、重なる各位置の和が3以下になるようにする。両列の占める全幅の最小値を求める。

- **API:** `minimum_width_of_sliding_tooth_strips(a,b)`。反転不可。正のシフトは第2列を右へ動かす。
- **根拠:** 分離してただ接する配置より幅が長いシフトは不要。それらの間の各シフトで厚さ2同士の衝突がないことを検査し、外接区間長の最小を選ぶ。
- **計算量:** 長さN,Mで $O(NM+N+M)$ 時間、$O(1)$ 補助空間。

## 使用例

~~~cpp
#include "daily/string/DocumentIndexesAndLiteralRecords.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(inflect_deli_plural("city",{})=="cities");
    assert(!invalid_capacity_nesting_position({-7,-3,3,7}));
    assert(minimum_width_of_sliding_tooth_strips("212","121").width==3);
}
~~~
