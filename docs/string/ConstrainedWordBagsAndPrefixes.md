---
title: 回文構成・文字多重集合・削除制約
documentation_of: ../../daily/string/ConstrainedWordBagsAndPrefixes.hpp
---

独立した固定操作です。名前空間は `eez::daily`、添字は0始まり、区間は半開区間です。$N$ は入力長です。

<a id="text-prescribed-distinct-palindrome-counts-at-prefixes"></a>

## 複数の接頭辞で異なる回文の個数を指定して語を作る

長さと接頭辞長ごとの条件に対し、各指定接頭辞に含まれる相異なる非空回文部分文字列の数が指定値になる英小文字列を構成する。

- **API:** `realize_distinct_palindrome_prefix_counts(n,checkpoints)`。接頭辞長は昇順で1以上、条件数は23以下。
- **根拠:** 1字追加で増える回文は高々1個（最長の新回文接尾辞のより短い回文接尾辞はその接頭辞にも現れる）。長さ3以下の個数は長さ自身。以後、必要な増分だけ未使用字のランを足し、余分な長さはabcを巡回して埋める。新字ランの両脇は異なり、それを両側へまたぐ回文はない。
- **計算量:** $O(N+Q)$ 時間、出力以外 $O(1)$ 空間。

<a id="text-count-binary-factors-with-all-positions-palindromically-covered"></a>

## 各位置が長さ2以上の回文に覆われる二進区間の数を求める

2種類の文字からなる語で、区間内の各位置がその区間に完全に含まれる長さ2以上の回文の一部になっている区間の数を求める。

- **API:** `count_binary_factors_covered_by_nonsingle_palindromes(s,x='A',y='B')`。区間全体が回文である必要はない。長さ2以上の全区間数がuint64に収まる場合。
- **根拠:** 同じ文字が続く位置は長さ2で覆える。内部の単独ランは両隣が同字で覆え、端の単独ランも3ラン以上あれば隣のラン全体をまたいで覆える。従って不適なのは2ランちょうどで片側が1字の場合だけ。各境界の左右ラン長 $a,b$ から $a+b-1$ 個を引く。
- **計算量:** $O(N)$ 時間、$O(1)$ 空間。

<a id="text-shortest-ternary-factor-with-strict-dominant-designated-letter"></a>

## 指定字が他の各字より多い長さ2以上の最短区間を求める

3文字アルファベットの語で、第1字が残り2種類のそれぞれより厳密に多い長さ2以上の連続区間のうち、最短のものを求める。

- **API:** `shortest_factor_with_strictly_dominant_first_letter(s,alphabet="abc")`。アルファベットの3字は相異なる。最短が複数なら最左。
- **根拠:** 最短な適合区間の両端は指定字a。連続する2個のaだけで勝たないなら各間に同じ敵字が2個以上あるが、aが $p$ 個で全体が勝つなら敵は計 $2(p-1)$ 個以下。よって全ての間がbbまたはccで、両方が現れなければ勝てない。その切れ目に長さ7の解があるので7までの全窓で足りる。
- **計算量:** $O(N)$ 時間、$O(1)$ 空間。

<a id="text-reorder-bag-to-pack-two-fixed-literal-words"></a>

## 文字の多重集合から二パターンの非交差出現数を最大化

文字在庫と固定の非空語 $X,Y$ に対し、全在庫を並べ替えて、互いに位置が重ならない $X,Y$ のコピーの個数を合計最大にする。

- **API:** `maximize_two_literal_copies_by_bag_reordering(bag,x,y)`。英小文字。どちらかのコピー数が0でもよい。
- **根拠:** $X$ の個数を固定すれば、残る各文字の在庫を $Y$ での必要数で割った最小が $Y$ の最大個数。全候補を試し、選んだ各コピーを並べてから余りを置けば達成する。
- **計算量:** $X$ の最大コピー数 $H$ に対し $O(N+|X|+|Y|+26H)$ 時間、完成語以外 $O(26)$ 空間。

<a id="text-maximize-opposite-case-pairs-by-case-changes"></a>

## 大文字小文字の変更予算内で対応する文字ペアを最多にする

大小英字列と予算に対し、予算以下の大小変換後に同じ字母の大文字と小文字を重複なく対応づけたペアの最大数を求める。

- **API:** `maximize_opposite_case_pairs_with_budget(s,budget)`。各変換は1位置の大文字小文字を交換する。
- **根拠:** 既存の異ケース同字は全て無料で組める。残りは各字母につき片側のケースだけなので、その2個につき1個のケースを変えるとさらに1ペアになり、それ以上は増えない。各字母の余剰に予算を配る。
- **計算量:** $O(N+26)$ 時間、$O(N+26)$ 空間。

<a id="text-repeatedly-strip-longest-prefix-found-later"></a>

## 後方にも現れる最長接頭辞を繰り返し消す全手順を求める

現在語の先頭と、その後方の任意位置から始まる語で一致する最長の非空部分を先頭から消す。消せなくなるまでの各消去と一致先を求める。

- **API:** `strip_longest_prefix_occurring_again(s)`。後方コピーと消す接頭辞が重なってよい。
- **根拠:** 元の各開始位置を右から処理し、後に始まる接尾辞の順位を集合で管理。辞書順で最も長く接頭辞が一致する候補は直前直後の順位のいずれかで、SuffixIndexで比較できる。その長さだけ開始点を跳ばして手順を復元する。
- **計算量:** $O(N\log N)$ 時間、$O(N)$ 空間。基盤SuffixIndexの添字範囲に従う。

<a id="text-allocate-equal-width-words-minimizing-order-statistic"></a>

## 等長 N 文字列への文字分配による辞書順第 K 位の最小化

全ての文字を幅 $L$ の $N$ 語に分配し、完成語を整列した際の第 $K$ 語が辞書順最小になる割当を求める。

- **API:** `allocate_fixed_width_words_minimizing_rank(bag,n,width,k)`。$K$ は1始まり。語数と幅は正。
- **根拠:** 上位K語の最大を最小化すればよい。既に接頭辞が第K語より小さい行の残りは後回しにできる。第K語とまだ同じ接頭辞を持つ行にのみ、各列で未使用の最小字群を昇順に配ると次の第K語の字が最小になり、同点行数も最小になる。残りの枠を埋めて整列する。
- **計算量:** 総文字数 $V=NL$ として $O(V\log V)$ 時間、$O(V+N)$ 空間。

<a id="text-split-two-role-bit-columns-into-complementary-balanced-halves"></a>

## 半数の添字を選び第1二値列の選択和と第2列の非選択和を一致

等長の二値列 A,B について、全添字のちょうど半数を選んだ集合 S を作り、選択した A の要素和と選択しなかった B の要素和が等しくなる選択を求める。

- **API:** `equal_size_complementary_role_split(a,b)`。各添字を選ぶか否かは両ビット列で共通。元長が奇数なら不可能。
- **根拠:** 条件を移項すると、選択側の2列の1数の和は第2列の全1数に等しい。各位置の重みは0・1・2。選ぶ重み2の個数を試せば重み1・0の個数も決まり、在庫内なら該当添字を取り出せる。
- **計算量:** $O(N)$ 時間・空間。

<a id="text-minimize-last-survivor-mandatory-digit-swap-then-pop"></a>

## 必ず異なる2桁を交換して末尾を落とす操作で最後の1桁を最小化する

十進語で、2桁以上ある間は異なる2位置を必ず交換した後に末尾を1桁削除する。最後の1桁として得られる最小値を求める。

- **API:** `minimum_last_survivor_after_mandatory_digit_swap_and_pop(s)`。空語不可。桁値が同じ位置同士の交換は許す。
- **根拠:** 初めから2桁なら強制交換で元の後ろの桁しか残らない。3桁以上なら最小桁を2番目に置き、以降も2番目以外の2位置を交換して守れる。最後の強制交換で最小桁が先頭に来て残る。
- **計算量:** $O(N)$ 時間、$O(1)$ 空間。

<a id="text-palindrome-via-exact-single-alphabet-step-everywhere"></a>

## 全ての文字をちょうど1段だけ動かして回文を作る

各英小文字をアルファベットで一つ前または一つ後の文字へ必ず変える。全文が回文になる変更があれば一例を求める。

- **API:** `palindrome_after_every_letter_steps_exactly_once(s)`。aとzの端で循環しない。奇数長の中央も必ず変える。
- **根拠:** 鏡位置の2字が同じ値になるにはそれぞれの移動先候補の共通部分が必要十分。各鏡位置対は他の対と独立なので、各対で共通の文字を一つずつ選べばよい。
- **計算量:** $O(N)$ 時間、答えの語以外 $O(1)$ 空間。

## 使用例

~~~cpp
#include "daily/string/ConstrainedWordBagsAndPrefixes.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(realize_distinct_palindrome_prefix_counts(4,{std::pair{3u,3u},std::pair{4u,3u}}));
    assert(count_binary_factors_covered_by_nonsingle_palindromes("AABBB")==6);
    assert(shortest_factor_with_strictly_dominant_first_letter("abbacca")->second==7);
    auto p=maximize_two_literal_copies_by_bag_reordering("abbbaaccca","ab","aca");
    assert(p.first+p.second==3);
    assert(maximize_opposite_case_pairs_with_budget("aaBB",1).pairs==1);
    assert(strip_longest_prefix_occurring_again("abcabdc").remaining_from==3);
    assert((*allocate_fixed_width_words_minimizing_rank("abcdef",3,2,2))[1]=="bc");
    assert(equal_size_complementary_role_split("0011","0101"));
    assert(minimum_last_survivor_after_mandatory_digit_swap_and_pop("12")=='2');
    assert(palindrome_after_every_letter_steps_exactly_once("ac")=="bb");
}
~~~
