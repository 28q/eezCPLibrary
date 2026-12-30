---
title: 重み付き文字列選択と編集・区間判定
documentation_of: ../../daily/string/WordCatalogAndIntervals.hpp
---

独立した固定操作です。名前空間は `eez::daily`、添字は0始まり、区間は半開区間です。$N$ は入力長です。

<a id="text-least-cost-palindrome-from-dictionary"></a>

## 費用付き辞書文字列の任意回連結による最小非空回文費用

非空文字列辞書と各要素の使用費用が与えられる。各要素を任意回使用できるとき、1要素以上の連結が回文になる最小費用を求める。

- **API:** `cheapest_palindrome_block_concatenation(blocks,price,total_cap=5000)`。料金は非負。辞書総長は上限以内、最大単価と状態数から有限単純路の料金をuint64に収める。空の辞書に解はない。
- **根拠:** 左右外側から文字を相殺し、どちら側にどんな不一致未検査の残りがあるかを状態とする。短い側へ次の語を足し、比較可能な部分が全一致したときだけ遷移する。残りが回文なら中央が閉じる。残りは語またはその逆語の接尾辞なので有限状態、非負料金の最短路でよい。
- **計算量:** 総長 $T$、語数 $M$、最大長 $L$ で保守的に $O(TM(L+1)\log(TM+2))$ 時間、優先キューの陳腐項を含め $O(TM(L+1))$ 空間。

<a id="text-weighted-incomparable-substrings"></a>

## 互いの部分文字列にならない語を最大重みで選ぶ

重みつきの語列に対し、選んだ異なる添字の語が互いに連続部分文字列とならない部分集合の最大重みを求める。

- **API:** `max_weight_substring_incomparable_set(words,weight)`。空選択可。同一の綴りは異なる添字でも同時選択不可。最大流の容量条件は既存のDAGMaximumWeightAntichainと同じ。
- **根拠:** 等しい語では最大重みの代表だけ残す。KMPで真の包含を判定して短い語から長い語へ辺を張ると、ちょうど包含順序のDAGができる。既存の重み付き最大反鎖から元添字を復元する。
- **計算量:** 相異なる語数 $D$、辺数 $E$、入力語数 $M$、最大長 $L$、総長 $T$ で $O(T\log(M+2)+D^2(L+1)+D^2(D+E)+M\log(M+2))$ 時間、$O(T+D+E)$ 空間。

<a id="text-optimize-local-word-scores"></a>

## 長さ1〜3の部分文字列の出現重み和の最大値と非有界判定

アルファベットと長さ1〜3の各語片の整数点数に対し、作る非空語の全ての語片出現点数の和が有限最大か上限なしかを求める。

- **API:** `maximum_trigram_word_beauty(rules,alphabet)`。異なる1〜26文字、既定は英小文字。同じ語片の採点は加算。点数絶対値の和に上限があり、状態数倍がint64に入らなければ length_error。
- **根拠:** 次に1文字を足す得点は直前2文字で決まる。末尾1字・末尾2字を頂点にしたグラフで、先頭文字を必ず1つ選んでから最長路を緩和する。頂点数回目でも改善するなら到達可能な正閉路があり上限なし。
- **計算量:** 文字種数 $A$、状態数 $V=A+A^2$、規則数 $R$ として $O(AV^2+(R+AV)\log(R+2))$ 時間、$O(AV+R)$ 空間。

<a id="text-increasing-two-factor-cuts"></a>

## 左が右より辞書順で小さい全切断位置

語を二つの非空連続片に切ったとき、左片が右片より辞書順で小さい全ての切れ目を求める。

- **API:** `increasing_two_factor_cuts(s)`。辞書順は符号なしバイト。2個以上の片の狭義増加分割が存在するかも、結果が空かで判定できる。
- **根拠:** Z配列の位置値を両片長で切り詰めれば共通接頭辞長。どちらかが尽きたか、次の異字の大小を比較する。多片分割の第1片は第2片より小さいので、第2片以降を結合しても大小は変わらない。
- **計算量:** $O(N)$ 時間・空間。

<a id="text-shift-range-no-palindrome-query"></a>

## 区間の一斉文字シフト後に回文を含まないか調べる

英小文字列に対し、半開区間の全字を循環シフトする更新と、指定区間に長さ2以上の回文部分文字列がないかの照会を処理する。

- **API:** `ShiftedNoPalindromeIndex(s); shift(l,r,k); no_nontrivial_palindrome(l,r)`。負のシフト可。範囲違反は out_of_range。幅0または1なら必ず真。
- **根拠:** どんな非自明回文も中心部に長さ2か3の回文を持つ。これらの開始点を順序集合に保存する。区間シフトは隣接文字の差分の両境界だけを変えるので、長さ2・3の判定を定数個更新すればよい。
- **計算量:** 構築 $O(N\log(N+2))$、更新・照会 $O(\log(N+2))$ 時間、$O(N)$ 空間。

<a id="text-ordered-divisible-decimal-concatenations"></a>

## 連結した十進整数が法で割り切れる相異なる添字対数

十進表記の列と法に対し、二つの相異なる添字を順に連結した数が法で割り切れる順序対の数を求める。

- **API:** `divisible_ordered_decimal_joins(tokens,mod)`。各語は非空。先頭0は表記長として保存する。法は正のuint32。答えがuint64を超えれば overflow_error。
- **根拠:** 第2語の桁数 $d$ を固定すると、その必要剰余は $-x\,10^d$ と一意。桁数と剰余別の頻度を引き、同じ添字を数えた場合だけ1引く。
- **計算量:** 語数 $M$、桁数の異種数 $D$、総長 $T$ に対し $O(T+MD\log(M+2))$ 時間、$O(T+M)$ 空間。

<a id="text-anagram-palindrome-substitution-optimum"></a>

## 自由な並び替えを許し最少置換で最小回文を作る

バイト列に対し、文字の並べ替えは無料として、最少の1文字置換で作れる辞書順最小の回文を求める。

- **API:** `minimum_changes_then_smallest_palindrome(s)`。元と同じ長さ・バイト順。
- **根拠:** 奇数頻度が $H$ 個なら、1置換で2個まで偶数化できるので $\lfloor H/2\rfloor$ が下界。大きい側の奇数を小さい側の奇数へ移すと同じ最少手数で左半分が辞書順最小になり、余る奇数を中央に置ける。
- **計算量:** $O(N+256)$ 時間、出力を含め $O(N+256)$ 空間。

<a id="text-longest-palindrome-by-equal-width-blocks"></a>

## 等幅語片を一度ずつ使い最長回文を構成

等長の非空語片の列に対し、一部を選んで好きな順に連結して得られる回文の最長構成を求める。

- **API:** `longest_palindrome_of_fixed_blocks(words)`。同一綴りの別添字を許す。使わない語があってよい。
- **根拠:** 語片幅が揃うので、左右対称の位置は必ず互いの逆語。非自己回文は相手との少ない方の個数まで、自己回文は同種の2個ずつを使う。残る自己回文1個だけを中央に置ける。
- **計算量:** 片数 $M$、共通長 $L$ で $O(M L\log(M+2))$ 時間・$O(ML+M)$ 空間。

<a id="text-forward-or-reverse-bracket-coloring"></a>

## 正方向または逆方向で正則となる括弧部分列への最小彩色数

括弧列に対し、各色の部分列が順方向か逆方向の少なくとも一方で均衡するように最少色数で彩色する。

- **API:** `fewest_forward_or_reverse_balanced_groups(s)`。色番号は0始まり。空語は0色。逆読みでは記号自体は入れ替えない。
- **根拠:** 総収支が0でなければ不可能。高さ0以上にある辺を一色、0以下にある辺を他色にすると、各色は同じ符号の閉じた行程の連結なので順・逆で正しくなる。両符号に入る語は元も逆も正しくなく1色では不可能。
- **計算量:** $O(N)$ 時間、出力以外 $O(1)$ 空間。

<a id="text-equal-half-sum-ticket-concatenations"></a>

## 連結すると偶数長かつ前半・後半の桁和が等しい順序付き添字対数

十進表記の列に対し、2つの表記を順に連結すると偶数長となり、前半と後半の桁和が等しくなる順序対の個数を求める。

- **API:** `balanced_half_digit_joins(tickets)`。同じ添字を2回選べる。先頭0・空の切符可。uint64を超える答えは overflow_error。
- **根拠:** 長い方を固定し、短い方の長さを同じ偶奇に限る。長い切符の前半または後半の必要部分の桁和から、相手の全桁和が一意に決まる。両向きを長さ別頻度で数え、等長時は片方向だけで重複を避ける。
- **計算量:** 語数 $M$、長さの異種数 $D$、総長 $T$ に対し $O(T+MD\log(M+2))$ 時間、$O(T+M)$ 空間。

## 使用例

~~~cpp
#include "daily/string/WordCatalogAndIntervals.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(cheapest_palindrome_block_concatenation({"ab","ba"},{2,5})==7);
    assert(max_weight_substring_incomparable_set({"a","ab","bc"},{2,4,3}).weight==7);
    assert(maximum_trigram_word_beauty({ {"aa",1} },"a").unbounded);
    assert(increasing_two_factor_cuts("aba")==std::vector<std::size_t>({1}));
    ShiftedNoPalindromeIndex idx("abc"); assert(idx.no_nontrivial_palindrome(0,3));
    idx.shift(1,2,-1); assert(!idx.no_nontrivial_palindrome(0,3));
    assert(divisible_ordered_decimal_joins({"1","2","3"},3)==2);
    assert(minimum_changes_then_smallest_palindrome("aabbcd").palindrome=="abccba");
    assert(longest_palindrome_of_fixed_blocks({"ab","ba","cc"}).size()==3);
    assert(fewest_forward_or_reverse_balanced_groups("())(")->colors==2);
    assert(balanced_half_digit_joins({"1","2","12"})==3);
}
~~~
