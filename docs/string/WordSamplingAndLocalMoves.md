---
title: 等差添字列・部分列・部分文字列の局所操作
documentation_of: ../../daily/string/WordSamplingAndLocalMoves.hpp
---

独立した固定操作です。名前空間は `eez::daily`、添字は0始まり、区間は半開区間です。$N$ は入力長です。

<a id="text-normalize-leftmost-wa-to-ac"></a>

## 最左 WA→AC の反復適用後の文字列

語と相異なる三文字に対し、先頭二文字の組を見つけるたび左端から後ろ二文字の組へ置き換えた最終語を求める。

- **API:** `normalize_chase_pair(s,left,mover,trail)`。既定の規則は WA→AC。規則はこの固定形1種類で任意の書換え系ではない。
- **根拠:** moverの直前にleftが $r$ 個並ぶと、moverがその先頭まで移動し、その右は $r$ 個のtrailになる。それ以外の文字が境界になるため、leftの連続数だけ保留して1走査で描ける。
- **計算量:** $O(N)$ 時間、出力以外 $O(1)$ 空間。

<a id="text-implicit-case-complement-doubling"></a>

## 大文字小文字を反転して倍化した語の指定文字を読む

非空の英字列に対し、元の語の後ろに大小文字反転版を追記し続けた無限語の指定位置を求める。

- **API:** `repeated_case_complement_letter(validated_base,zero_based)`。添字は0始まりのuint64。基底語を一度英字に検証して繰り返し使う。関数は参照する字が英字かだけを確認。
- **根拠:** 基底語単位のブロック番号が倍化の右側に入るたび大小が反転する。その回数の偶奇はブロック番号の1ビット数の偶奇と同じ。
- **計算量:** 1照会 $O(1)$ 時間・空間（64ビット）。

<a id="text-distinct-subsequences-with-source-spacing"></a>

## 隣接位置を同時に選ばずに作れる異なる部分列を数える

語に対し、元の添字で隣り合う文字を両方とも採用しないで作れる、異なる非空部分列の個数を求める。

- **API:** `distinct_nonadjacent_source_subsequences(s,mod)`。同じ綴りは添字が異なっても1回。法は正。
- **根拠:** 新しい字 $c$ で終わる結果は2位置前までの全候補に $c$ を足した集合。過去の $c$ 終端語はこの集合に含まれるので、その個数を古い終端数と差し替える。
- **計算量:** $O(N)$ 時間、$O(256)$ 空間。

<a id="text-online-blacklist-prefix-word-stock"></a>

## 禁止接頭辞または語が追加されるたび有効語数を答える

二つの空の文字列袋に対し、一方へ禁止接頭辞を加え、もう一方へ候補語を加える操作後の、禁止接頭辞を持たない候補語数を求める。

- **API:** `PrefixBlockedWordInventory; add_word(s); block_prefix(s); count()`。候補は重複登録可。禁止の追加は冪等。空接頭辞は全語を禁止。
- **根拠:** トライの各節に、その部分木でまだ禁止されていない語数を保つ。新しい禁止接頭辞の有効数を祖先から引く。以後、その節より下の更新は既に禁止なので計数に触れない。
- **計算量:** 長さ $L$ の追加は $O(L+1)$ 時間。全トライ節数 $V$ に対し $O(26V)$ 空間。

<a id="text-least-after-one-left-interval-rotation"></a>

## 一区間を左に1回回して辞書順最小にする

語に対し、一つの連続区間を左に1文字回す操作で得られる辞書順最小の語を求める。

- **API:** `least_after_one_left_interval_rotation(s)`。長さ1の区間で変えないことも可。空なら区間は空。
- **根拠:** 最初の厳密な降順境界で左字を外せば、最も早い位置を改善する。それ以前の等字段から外しても効果は同じ。その字より小さいか等しい文字は前に出し、初めて大きい字の直前で戻すのが最適。
- **計算量:** $O(N)$ 時間、結果込み $O(N)$ 空間。

<a id="text-count-windows-without-given-subsequence"></a>

## 指定語を部分列に含まない区間を数える

二語に対し、第1語の非空区間のうち、第2語を部分列として含まない区間の個数を求める。

- **API:** `count_substrings_avoiding_subsequence(s,t)`。空の目標なら0。答えがuint64に収まらなければ overflow_error。
- **根拠:** 右端を伸ばす際、目標の各接頭辞について埋込み可能な最も右の開始位置を更新する。現在字と一致する目標位置だけを降順に更新すれば使い回しはない。全目標の開始位置より後で始まる区間だけを足す。
- **計算量:** 両語で同字となる位置対数を $H$ として $O(N+M+H)$ 時間、$O(M+256)$ 空間。

<a id="text-count-intervals-with-at-most-one-mirror-mismatch"></a>

## 高々1文字の置換で回文にできる区間を数える

語に対し、0または1回の文字置換で回文になる非空部分文字列の総数を求める。

- **API:** `count_substrings_repairable_by_one_mirror_change(s)`。長さ1も数える。異なる添字は別。決定的な照合。
- **根拠:** 奇数・偶数中心ごとに、元語と反転語の外向きの最長一致長を取る。最初の不一致を1組だけ飛ばし、もう一度最長一致長を取れば有効な最長半径が得られる。内側は全て有効。
- **計算量:** SuffixIndex の構築込み $O(N\log N)$ 時間、$O(N+(N/64)\log N)$ 空間。構築後の各中心は $O(1)$。

<a id="text-exact-sum-all-decimal-substrings"></a>

## 全ての連続桁列が表す整数の総和を十進表記で返す

十進文字列に対し、その全ての非空連続部分列を整数として読んだ値の和を求める。

- **API:** `exact_sum_of_decimal_substrings(s)`。先頭0を許す。空なら0。桁列の係数の累積がuint64を超える場合は overflow_error。
- **根拠:** 1始まりの位置 $i$ の数字は、それを含める左端の $i$ 通りに応じ、桁 $0$ から $N-i$ まででそれぞれ $i$ 回現れる。低位から有効係数の和を縮めつつ10進の繰上げを伝える。
- **計算量:** $O(N)$ 時間・空間。

<a id="text-shortest-word-with-two-strided-readings"></a>

## 二つの等差添字列を部分列に持つ最小文字列長

二つの非空語に対し、一つの語から同じ先頭を起点にそれぞれ異なる等間隔でサンプリングして両方を得られるとき、その最短の全長を求める。

- **API:** `shortest_common_regular_sampling_length(a,b)`。読む位置は $0,L/N,\ldots$ と $0,L/M,\ldots$。全長は両語長の公倍数。答えがuint64を超えれば overflow_error。
- **根拠:** 最短候補は $\operatorname{lcm}(N,M)$。両方が触る位置には $g=\gcd(N,M)$ 個だけ重なりがあり、対応する文字を比較すればよい。より大きい公倍数でも重なる添字対は同じ。
- **計算量:** $O(\gcd(N,M)+\log\min(N,M))$ 時間、$O(1)$ 空間。

<a id="text-convert-c-and-slide-a-right"></a>

## CをAかBに変換しABをBAにして目標語へ移す

ABC三文字の二語に対し、元語のCをAまたはBに変え、隣接ABをBAにする操作で目標語にできるかを判定する。

- **API:** `convert_c_then_slide_a_right(x,y)`。返す回数は返した変換で達成できるもの。Cの選択全体に対する最少回数は保証しない。
- **根拠:** 目標のCは保つしかなく境界として分割できる。各片で不足するAの個数だけ、元のCを左からAに変えるとどのAも最も左に置ける。Aは右にしか動かないので、その各位置が対応する目標位置以下であることが必要十分。右側のAから順に目標まで動かせば実現する。
- **計算量:** $O(N)$ 時間、出力込み $O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/string/WordSamplingAndLocalMoves.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(normalize_chase_pair("WWA")=="ACC");
    assert(repeated_case_complement_letter("aB",3)=='b');
    assert(distinct_nonadjacent_source_subsequences("aaa")==2);
    PrefixBlockedWordInventory inv; inv.add_word("abc"); assert(inv.block_prefix("a")==0);
    assert(least_after_one_left_interval_rotation("caba").word=="abac");
    assert(count_substrings_avoiding_subsequence("aba","aa")==5);
    assert(count_substrings_repairable_by_one_mirror_change("abc")==6);
    assert(exact_sum_of_decimal_substrings("123")=="164");
    assert(shortest_common_regular_sampling_length("ab","axy")==6);
    assert(convert_c_then_slide_a_right("CB","BA")->adjacent_swaps==1);
}
~~~
