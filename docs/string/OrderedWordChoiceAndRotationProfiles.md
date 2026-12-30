---
title: 文字列選択・巡回シフト比較・点編集付き部分文字列照合
documentation_of: ../../daily/string/OrderedWordChoiceAndRotationProfiles.hpp
---

独立した固定操作です。名前空間は `eez::daily`、添字は0始まり、区間は半開区間です。$N$ は入力長です。

<a id="text-choose-k-word-cards-for-least-free-concatenation"></a>

## ちょうど K 個の入力文字列の任意順連結による辞書順最小列

複数の文字列のうちちょうど K 個を選び、任意順に連結して得られる辞書順最小文字列を求める。

- **API:** `least_concatenation_of_exactly_k_word_cards(words,k)`。同じ内容の札も別の札。空札も許す。
- **根拠:** どの部分集合も $a+b<b+a$ の順が最適（隣接交換で悪化しない）。全札をこの順に整列して右から処理すれば、残り枚数ごとに現在札を先頭に付ける・見送るの辞書順最小で足りる。
- **計算量:** 札数 $M$・最大札長 $W$・総文字数 $L$ として $O((W+1)M\log M+(L+1)MK)$ 時間、$O(M+L+K(L+1))$ 空間。

<a id="text-count-ordered-cross-word-rotation-inequalities"></a>

## 二語の回転を各々選び前者が後者以下になる組数を求める

等長二語をそれぞれ独立に巡回させる。左回転量を0から長さ未満まで選んだ全ての順序対のうち、回転後の前者が後者以下となる組数を求める。

- **API:** `count_ordered_rotation_pairs_not_greater(a,b)`。長さが等しく、連結長 $4N$ がint添字に収まること。周期が同じでも位置ごとに数える。
- **根拠:** 各語の2周分をつないで接尾辞順位を作る。元の各開始点の先頭N字がその回転であり、N字一致のグループは順位順で連続する。各グループまでの前者の個数×そのグループの後者の個数を合計する。
- **計算量:** $O(N\log N)$ 時間、$O(N)$ 空間。

<a id="text-rewrite-unquoted-delimiter-with-positions"></a>

## 対になった引用符の外側にある区切り文字だけを置換する

文字列の引用符が現れるたび内外を切り替える。外側にある区切り文字を別の文字へ変換し、対象の元位置を求める。

- **API:** `rewrite_delimiters_outside_paired_quotes(s,delimiter,quote,to)`。既定で引用符の外のカンマをピリオドへ。エスケープや複数行CSVの構文解析ではない。
- **根拠:** 読み終えた部分の引用符数の偶奇だけが現在位置の保護状態を決める。元の引用符を変えず、偶数状態にある対象字だけを書き換える。
- **計算量:** $O(N)$ 時間、結果語と位置列以外 $O(1)$ 空間。

<a id="text-initial-all-mismatch-prefix-for-every-shift"></a>

## 各シフト幅での元列とシフト列の連続不一致接頭辞長

文字列とその非空接尾辞を先頭から重ねる。各ずらし幅について、対応する全ての位置の文字が異なる最長の先頭区間長を求める。

- **API:** `all_shifts_initial_derangement_lengths(s)`。普通のLCPの否定ではない。等しい文字対が一つでも出れば、そこで止める。
- **根拠:** 幅ごとに同字対が出るか末尾に達するまで走査する。そこより長い任意の先頭区間も最初の同字対を含むため無効。
- **計算量:** 最悪 $O(N^2)$ 時間、出力以外 $O(1)$ 空間。

<a id="text-dynamic-substring-of-globally-sorted-word"></a>

## 文字列の一点置換とソート結果に指定区間が含まれるかの照会

英小文字列への点置換のたび、指定区間の語が全文を同じ文字在庫で昇順整列した語に連続部分として現れるかを判定する。

- **API:** `DynamicSortedWordFactorIndex(s); assign(i,c); is_sorted_global_factor(l,r)`。半開区間、空語は常に真。
- **根拠:** 区間内が非減少であること、端の2字の間にある各字について全文での全出現が区間内であることが必要十分。降下辺と文字別の位置集合を持てば前者は次の降下、後者は各集合の両端で確認できる。
- **計算量:** 構築 $O(N\log N)$、更新 $O(\log N)$、照会 $O(26+\log N)$、空間 $O(N+26)$。

<a id="text-minimum-rotation-and-letter-repair-to-palindrome"></a>

## 巡回左シフトと一点置換による最小回文化費用

語と2種類の料金に対し、左へ1字巡回する操作と1位置を別の文字にする操作を使い、回文になる最少費用を求める。

- **API:** `minimize_left_rotation_and_palindrome_replacements(s,rotate,replace)`。料金は非負uint32。最小費用がuint64を超える場合は例外。
- **根拠:** 置換する位置を回転後に対応させられるので全回転を先に行ってよい。1周以上は不要で、回転を固定すると鏡の不一致対1つにつき置換1回が必要十分。各回転で合計が最小となるものを取る。
- **計算量:** $O(N^2)$ 時間、完成語以外 $O(1)$ 空間。

<a id="text-minimum-one-word-per-ordered-bag-assembly"></a>

## 順序付き文字列集合から各高々1個選ぶ目標文字列構成の最小選択数

順序付き文字列集合の列が与えられる。各集合から何も選ばないか1文字列を選んで末尾へ連結し、ちょうど目標文字列を得るための最小選択数を求める。

- **API:** `minimum_ordered_bag_word_assembly(target,bags)`。同じ袋から複数語は選べない。
- **根拠:** 処理済み袋と完成した接頭辞長を状態とし、袋を見送るか、その位置の目標と一致する袋の語を1個使う。1袋の遷移元は前段だけなので再利用せず、選択記録から復元できる。
- **計算量:** 目標長 $N$・袋数 $M$・全語の総長と語数の和 $V$ として $O((N+1)(M+V))$ 時間、$O((N+1)(M+1))$ 空間。

<a id="text-nearest-earlier-word-under-end-only-edits"></a>

## 既出文字列または空列との末尾追加・削除に関する最近傍距離

語が一つずつ与えられるたび、末尾への1字追加と1字削除で、空語またはそれまでに登録した語のどれかへ変換する最少回数を求める。

- **API:** `EarlierWordEndEditIndex; nearest_then_insert(s)`。英小文字。問合せ後に今回の語自身を登録する。番号は0始まり。
- **根拠:** 2語の距離は共通接頭辞より後ろの両側の文字数和。トライの各接頭辞にそこを通った最短の既出語と長さを記録し、新語の各接頭辞からの候補を比較する。
- **計算量:** 全入力文字数 $L$ に対し全体 $O(26L+M)$ 時間、$O(26L)$ 空間（$M$ 語）。

<a id="text-count-distinct-roots-of-square-subsequences"></a>

## 2回連結すると部分列に現れる異なる非空語の個数を求める

語 $S$ に対し、$TT$ が $S$ の部分列になる相異なる非空語 $T$ の個数を指定法で求める。

- **API:** `count_distinct_nonempty_square_subsequence_roots(s,mod)`。法は正のuint32。空語は除く。
- **根拠:** 最初のTを埋め込み終わる最早位置 $p$ で一意に分類する。前半の末尾字を含めた共通部分列数と、その位置を除いた共通部分列数の差を取る。異なる共通部分列DPでは追加字に対し、もう一方の最後の同字より前に付けられる語数から、前回の同字で既に作れた語数を引く。
- **計算量:** $O(N^3)$ 時間、$O(N^2)$ 空間。

<a id="text-first-conflict-of-letter-declarations-in-parenthesis-scopes"></a>

## 括弧スコープの文字宣言が初めて競合する位置を返す

小文字を現在スコープへの宣言、括弧をスコープの開始と終了として処理する。既に有効な同じ文字をもう一度宣言するか、範囲構文が壊れる最初の箇所を求める。

- **API:** `first_scoped_letter_conflict(s)`。入力末尾まで閉じない場合は、残った最も早い開き括弧の位置。
- **根拠:** 各文字の有効な宣言位置とスコープごとの宣言一覧を保つ。閉じ括弧でそのスコープの宣言だけ消すので、親の有効字を誤って解除しない。
- **計算量:** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/string/OrderedWordChoiceAndRotationProfiles.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(least_concatenation_of_exactly_k_word_cards({"b","ba","a"},2)=="ab");
    assert(count_ordered_rotation_pairs_not_greater("ab","ab")==3);
    assert(rewrite_delimiters_outside_paired_quotes("a,b,\"c,d\"")->word=="a.b.\"c,d\"");
    assert(all_shifts_initial_derangement_lengths("aba")[1]==0);
    DynamicSortedWordFactorIndex idx("abbdc"); assert(idx.is_sorted_global_factor(0,3));
    assert(minimize_left_rotation_and_palindrome_replacements("aab",2,5).cost==2);
    std::vector<std::vector<std::string>> bags{std::vector<std::string>{"a","ab"},std::vector<std::string>{"c"}};
    assert(minimum_ordered_bag_word_assembly("abc",bags)->choices.size()==2);
    EarlierWordEndEditIndex ix; ix.nearest_then_insert("abcd"); assert(ix.nearest_then_insert("abce").cost==2);
    assert(count_distinct_nonempty_square_subsequence_roots("abab")==3);
    assert(first_scoped_letter_conflict("a(a)")->previous==0);
}
~~~
