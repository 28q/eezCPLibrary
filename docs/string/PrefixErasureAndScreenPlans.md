---
title: 先頭削除・全文コピー・末尾追加による文字列変換
documentation_of: ../../daily/string/PrefixErasureAndScreenPlans.hpp
---

独立した固定操作です。名前空間は `eez::daily`、添字は0始まり、区間は半開区間です。$N$ は入力長です。

<a id="text-first-or-second-erasure-length-profile"></a>

## 先頭か2文字目の消去で残る異なる語を長さ別に数える

語の先頭または2文字目を繰り返し消せるとき、各長さで到達できる異なる語の個数を求める。

- **API:** `count_first_or_second_erasure_words_by_length(s)`。非空結果だけを数える場合は添字1以降を加える。
- **根拠:** 長さ $d>0$ の結果では、先頭1字以外は元語の末尾 $d-1$ 字に等しい。先頭の候補はそれより前にある任意の1字であり、それより前を先頭から、後ろの余分な字を2文字目から消して実現できる。
- **計算量:** $O(N)$ 時間、出力以外 $O(256)$ 空間。

<a id="text-deletion-free-swaps-avoid-source-prefix"></a>

## 任意交換と削除で元の等長接頭辞との全位置不一致にする最小削除数

語に対し、文字を自由に交換し、一部を削除して、同じ長さの元語接頭辞と全位置で文字が異なる語を作る最少削除数を求める。

- **API:** `minimum_deletions_to_disagree_with_prefix(s)`。任意のバイト。文字の個数は増やせない。
- **根拠:** 同じ字を禁じる場所の数が、その字以外の供給数を超えなければ割当可能。異なる禁止字を含む場所集合では全ての字が候補の和集合に入るので、これでHall条件を尽くす。最長の実現可能な接頭辞を決め、余裕0の制約を優先して使い割当を復元する。
- **計算量:** $O(256N)$ 時間、出力以外 $O(256)$ 空間。

<a id="text-sort-largest-subsequence-right-rotation"></a>

## 辞書順最大部分列の単位右回転による最小整列回数

語に対し、その時点の辞書順最大部分列を1つ右循環する操作だけで昇順にできるか、できるなら最少回数を求める。

- **API:** `sort_by_largest_subsequence_rotations(s)`。辞書順は符号なしバイト。操作番号 $j$ の選択位置は初回添字列の $j$ 以降。
- **根拠:** 右からそれまでの最大以上の位置を拾うと最大部分列になる。これを右回転すると最小字がその先頭で確定し、残る有効区間は元の添字列の接尾辞になる。同じ最大字だけが残れば進まない。したがって最終形は初回部分列の反転であり、それを整列確認すればよい。
- **計算量:** $O(N)$ 時間・空間。

<a id="text-sum-boundary-pair-collapsed-lengths"></a>

## 語の順序対すべてで境界の一致文字を消した後の長さを合計する

複数語に対し、順序対ごとに左語末尾と右語先頭が一致する間は双方を消し、残った総長を全組で合計する。

- **API:** `total_lengths_after_boundary_pair_collapses(words)`。英小文字。結果がuint64の範囲を超えると例外。
- **根拠:** 各対で消える組数は逆転した左語と右語の最長共通接頭辞長。右語を全て入れたトライで左語を逆から読み、各深さの通過語数を加えると全相手に対する一致長の和になる。
- **計算量:** 総文字数 $T$、語数 $M$、トライ節点数 $V$ として $O(M+T+26V)$ 時間、$O(26V)$ 空間。

<a id="text-backspace-by-case-class"></a>

## b と B による直近の小文字・大文字の削除付き文字入力

英字のキー列に対し、bは直近の小文字、Bは直近の大文字を消去するとき、最後の表示を求める。

- **API:** `edit_by_case_sensitive_backspaces(keys)`。該当する文字がなければそのキーは無視する。
- **根拠:** 逆向きに読み、大小それぞれ未処理の消去回数を持つ。通常字は自分の種類の消去を1個消費できれば飛ばし、そうでなければ保存する。最後に反転する。
- **計算量:** $O(N)$ 時間・空間。

<a id="text-sum-attainable-nonpalindromic-factor-lengths"></a>

## 区間中に非回文が存在する長さを重複なく合計する

語と複数の区間に対し、区間内に長さ $k$ の非回文部分文字列が存在する各 $k$ を1回ずつ足した値を求める。

- **API:** `NonpalindromicLengthSumIndex(s); sum(l,r)`。空区間の答えは0。uint64を超えると例外。
- **根拠:** 長さ $2\le k<n$ の全窓が回文なら、隣り合う2窓の対称性を合成すると2つ離れた文字が等しくなる。偶数長の全窓が回文ならさらに定数列。従って定数列・周期2・それ以外の3場合に分け、全長についてだけManacherで別判定する。
- **計算量:** 構築 $O(N)$ 時間・空間、各照会 $O(1)$ 時間。

<a id="text-minimum-binary-pieces-to-sort-by-rearrangement"></a>

## 連続部分文字列の順序変更で二値列を整列する最小分割数

二進語に対し、連続片に切り分け、各片内の順序を保って片を並べ替えた結果が昇順となる最少片数を求める。

- **API:** `minimum_pieces_for_sorted_binary_rearrangement(s)`。空語は0片。
- **根拠:** 10の境界を跨ぐ片は置けず、整列後の01境界は最大1個なので、異なる字を含む片は高々1個。0から1に変わる隣り合う二つのランだけを1箇所結合し、0片・混合片・1片の順に並べると下界に一致する。
- **計算量:** $O(N)$ 時間・空間。

<a id="text-shortest-superword-with-factor-and-subsequence"></a>

## 一方を部分文字列・他方を部分列として含む最短文字列

二語に対し、一方を連続部分文字列として、他方を部分列として含む最短の語を求める。

- **API:** `shortest_containing_factor_and_subsequence(factor,embedded)`。いずれも空語でよい。
- **根拠:** 部分列のうち連続ブロック内を使う文字は、部分列側の連続区間になる。区間の開始位置ごとにブロックへ貪欲に照合してその長さを最大化し、残りをブロック前後へ置けば最短となる。
- **計算量:** 両語長 $N,M$ に対し $O(NM+N+M)$ 時間、結果を含め $O(N+M)$ 空間。

<a id="text-minimum-two-display-append-copy-plan"></a>

## 二列の末尾文字追加と全体コピーによる指定二列の最小構成回数

二つの空文字列を保持する。一方の末尾への一文字追加、または一方の全文による他方の上書き操作を用いて、指定された二文字列を得る最小操作回数を求める。

- **API:** `minimum_two_display_typing(a,b)`。コピーしない場合の共有長は0。各操作は1秒。
- **根拠:** 最後のコピー直後は両画面が共通接頭辞であり、そこまでに少なくともその長さの追記と1回のコピーが必要。その後は残りを個別に追記する。共通接頭辞を最長まで使う手順とコピーなしを比べれば十分。
- **計算量:** $O(\min(N,M))$ 時間、$O(1)$ 空間。

<a id="text-maximize-decimal-decrement-left-swaps"></a>

## 隣接交換時に左移動する桁を1減らす十進数字列の辞書順最大化

十進桁列に対し、正の桁を1減らして左の桁と交換する操作を繰り返して得られる辞書順最大語を求める。

- **API:** `greatest_decimal_by_paid_left_steps(s)`。先頭0はそのまま扱う。戻り値の(from,to)はfromの桁をtoまで連続で左へ運ぶ。
- **根拠:** 先頭に採る桁は、隔てる桁との交差ごとに最低1減る。無駄な交差は除けるので、残った桁を元の順序に保ち、採る桁だけ左に通すのが不利にならない。値から距離を引いて最大化し、同点なら先の桁を採る。後の同点桁はその距離分だけ元値が大きく、後から先の桁の位置まで運んでも同値以上を保つ。
- **計算量:** $O(10N)$ 時間、証人を含め $O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/string/PrefixErasureAndScreenPlans.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(count_first_or_second_erasure_words_by_length("aba")[1]==2);
    assert(minimum_deletions_to_disagree_with_prefix("001").deletions==2);
    assert(sort_by_largest_subsequence_rotations("acb")->moves==1);
    assert(total_lengths_after_boundary_pair_collapses({"aba","ab","ba"})==20);
    assert(edit_by_case_sensitive_backspaces("aJb")=="J");
    assert(NonpalindromicLengthSumIndex("aba").sum(0,3)==2);
    assert(minimum_pieces_for_sorted_binary_rearrangement("1100").pieces.size()==2);
    assert(shortest_containing_factor_and_subsequence("xy","axyz").word=="axyz");
    assert(minimum_two_display_typing("ABC","ABX").seconds==5);
    assert(greatest_decimal_by_paid_left_steps("19").word=="81");
}
~~~
