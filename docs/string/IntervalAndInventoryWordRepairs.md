---
title: 区間反転・文字頻度の偶奇・削除数別出現数
documentation_of: ../../daily/string/IntervalAndInventoryWordRepairs.hpp
---

独立した固定操作です。名前空間は `eez::daily`、添字は0始まり、区間は半開区間です。$N$ は入力長です。

<a id="text-one-nonempty-complement-window-for-palindrome"></a>

## 非空区間を一度だけ反転して回文にする

二進語の一つの非空区間で全ビットを反転する。回文になる区間を一つ求める。

- **API:** `nonempty_binary_flip_to_palindrome(s)`。空語には非空操作を行えない。
- **根拠:** 左半分に射影すると、一つの区間が鏡の片側だけ覆う位置の集合は空か連続である（中央をまたげば中央寄りの二つの接尾区間の対称差）。不一致の左位置が単一ランならそこだけ反転し、既に回文なら全体を反転する。
- **計算量:** $O(N)$ 時間、$O(1)$ 補助空間。

<a id="text-shortest-single-erase-equalizing-two-letter-counts"></a>

## 二文字の頻度を等しくする最短区間削除

二文字からなる語から一つの区間を消し、残った二文字の出現数を等しくする。最短の消去区間を求める。

- **API:** `shortest_erase_to_balance_two_letters(s,plus,minus)`。二文字は相異なる。全消去しかないかは返す長さで識別できる。
- **根拠:** 二文字を±1に写し、消す区間和が全体の和と一致すればよい。右端の接頭和から総和を引いた値を持つ最も遅い左端を辞書から探す。
- **計算量:** $O(N\log N)$ 時間、$O(N)$ 空間。

<a id="text-count-anagrams-confining-each-symbol-to-one-index-parity"></a>

## 各文字が一方の添字偶奇だけに現れる並べ替えを数える

種類別個数に対し、同一文字の全出現位置が同じ偶奇となる相異なる並べ替えの数を求める。

- **API:** `count_anagrams_with_single_parity_per_letter(counts)`。個数は非負、総数Nは法未満。0個の種類を割当の二択として数えない。
- **根拠:** 片側の席数に個数の和が一致する種類の部分集合をDPで数える。それぞれの選択の並べ方は両側の席数の階乗積を全種類の個数の階乗積で割った一定値。
- **計算量:** 正の種類数A・配列長Kとして $O(K+AN)$ 時間、$O(N)$ 補助空間。

<a id="text-dynamic-minimum-swaps-for-ordered-interval-concatenation"></a>

## 点反転後に指定区間の連結を辞書順最大にする最小任意交換回数

二進語に区間のリストを固定する。各点反転後、列挙順に区間を連結した語を、元語の任意交換で辞書順最大にする最少交換数を求める。

- **API:** `DynamicOrderedIntervalWordMaximum(s,intervals); flip(i); swaps()`。区間は半開。重複、空区間、範囲外に一度も現れない元位置を扱える。
- **根拠:** 元位置の優先順位は連結列での初出だけで決まる。範囲に初めて含まれた順で順位を固定し、1個数と被覆数の小さい方までの0の個数をFenwick木で数える。一回の交換でそのうち一個を埋められる。
- **計算量:** 区間数Mとして構築 $O((N+M)\log N)$、操作 $O(\log N)$、空間 $O(N)$。

<a id="text-count-word-pairs-with-a-palindromic-combined-inventory"></a>

## 連結して並べ替えると回文になる文字列の添字対数

文字列リストから相異なる2添字を選び、両者の文字を任意に並べ替えて回文を作れる添字対の個数を求める。

- **API:** `count_pairs_with_palindromic_concatenation_anagrams(words)`。英小文字26種。空語や重複入力も添字ごとに扱う。
- **根拠:** 回文を作れる必要十分条件は、奇数個の種類が高々一つ。語ごとの偶奇マスクを作り、先行マスクのうち完全一致または1ビットだけ違う数を足す。
- **計算量:** 総文字数L、語数Wとして $O(L+26W\log(W+1))$ 時間、$O(W)$ 空間。

<a id="text-common-one-insertion-completions-of-two-distinct-words"></a>

## 二文字列に各1文字挿入して一致する完成文字列の全列挙

相異なる等長二語にそれぞれ一字を追加する。両方から得られる共通の完成語を重複なく列挙する。

- **API:** `common_single_insertion_completions(a,b)`。二語の長さは同じで、異なること。一語の全挿入結果数はABC171Fの別カード。
- **根拠:** 最初の相違までの共通接頭辞を両方から貪欲に取ってよい。相違位置では一方の文字が他方だけへの挿入字となるため、先に使う側の二通りで全候補が固定される。それぞれを部分列照合し、先頭の相違字で候補同士も区別できる。
- **計算量:** $O(N)$ 時間・空間。

<a id="text-count-disjoint-interval-families-each-containing-a-pattern"></a>

## どの区間も指定語を含む非重複区間族を数える

本文に対して一つ以上の非空区間を互いに交わらないように選ぶ。全区間が指定リテラルを内部に含む区間族の数を求める。

- **API:** `count_disjoint_factor_families_containing_literal(text,pattern)`。空の指定語は不可。区間同士は隣接してもよい。
- **根拠:** KMPで出現位置を得る。右端rの最後の区間は、rまでに終了した最新の出現の開始位置以前を左端に選べる。各左端より前の区間族の数（空を含む）の累積和で一括加算し、最終結果から空選択を引く。
- **計算量:** $O(N+M)$ 時間・空間（Mは指定語長）。

<a id="text-best-disjoint-literal-copies-by-exact-deletion-budget"></a>

## 削除数別の目標部分文字列の非交差出現数最大化

元の語からちょうどd個の文字を消す。残る語で重ならずに出現する指定語の最大個数を、全てのdに対して求める。

- **API:** `maximum_nonoverlapping_occurrences_by_exact_deletions(s,p)`。指定語は非空。予算上限でなく各削除数を厳密に扱う。
- **根拠:** 各開始位置から指定語を部分列として最も早く完成できる位置を得る。1コピーを使うとき、その貪欲な範囲は他のどの実現より短く、浮く範囲の必要削除は後で払える。位置・削除数DPで通常文字を残す/消すか、1コピーを完成させる。
- **計算量:** $O(N^2)$ 時間・空間。

<a id="text-minimum-digit-edit-cost-for-k-equal-places"></a>

## 同一数字が K 桁以上となる最小桁値変更費用の辞書順最小列

十進語の各桁を別の数字に変え、変化量の絶対値を払う。少なくともK桁を同じ数字にする最小費用と、同費用で辞書順最小の結果を求める。

- **API:** `least_cost_to_repeat_a_digit(s,k)`。先頭ゼロ可、K=0可。
- **根拠:** 最終数字を十通り固定し、近い値の桁から使う。同じ変更量なら桁を小さくする変更を左から優先し、大きくする変更は右から実行すれば辞書順最小。各候補を費用・辞書順で比較する。
- **計算量:** 十進固定で $O(N)$ 時間・空間。

<a id="text-find-factor-with-even-number-of-distinct-substrings"></a>

## 相異なる部分文字列が偶数個の区間を一つ求める

元語の非空区間で、その区間が持つ相異なる非空部分文字列数が偶数となるものを求める。

- **API:** `factor_with_even_distinct_substring_count(s)`。元の文字アルファベットは任意。
- **根拠:** 同じ二連字は2種類の部分語を、相異なる三連字は6種類を持つ。どちらもなければ元語は二文字の交互列（または長さ1以下）で、その長さmの任意の因子には各長さm未満で2種類、長さmで1種類しかなく必ず奇数。
- **計算量:** $O(N)$ 時間、$O(1)$ 補助空間。

## 使用例

~~~cpp
#include "daily/string/IntervalAndInventoryWordRepairs.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(nonempty_binary_flip_to_palindrome("10010"));
    assert(count_disjoint_factor_families_containing_literal("ababa","aba")==5);
    assert(common_single_insertion_completions("reading","trading").size()==1);
    auto p=least_cost_to_repeat_a_digit("898196",5);
    assert(p->cost==4 && p->word=="888188");
}
~~~
