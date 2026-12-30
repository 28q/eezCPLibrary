---
title: ワイルドカード補完・部分列追加・区間並べ替え
documentation_of: ../../daily/string/WildcardEmbeddingsAndShuffles.hpp
---

独立した固定操作です。名前空間は `eez::daily`、添字は0始まり、区間は半開区間です。$N$ は入力長です。

<a id="text-wildcard-minimum-completion-embedding"></a>

## 指定語が部分列になる最小の穴埋めを求める

英小文字と疑問符からなる語、目標語に対し、全ての穴を埋めて目標を部分列として含む辞書順最小の完成語を求める。

- **API:** `least_wildcard_filling_embedding(s,t)`。穴は英小文字1文字。既存の文字は固定する。
- **根拠:** 後ろから貪欲に合わせると、各接尾辞で埋め込める目標の最長接尾辞が分かる。左から穴を処理し、残りの位置で間に合えばa、間に合わないときは目標の次字を置けばよい。
- **計算量:** $O(N+M)$ 時間、$O(N)$ 空間。

<a id="text-select-whole-words-for-cycle-reward"></a>

## 文字列選択による周期パターンの部分列出現得点最大化

順序つき語列と異なる字からなる周回パターンに対し、一部の語を順に連結する。パターンを貪欲に周回して完了に使った字を加点し、他のパターン字を減点した最大スコアを求める。

- **API:** `maximum_completed_cycle_block_score(blocks,pattern)`。途中までの最後の周回は得点しない。既定のパターンはnarek。
- **根拠:** 関連字を全て先に1点減点、長さ $D$ の周回を完了するたびに $2D$ 点返すと同じ得点になる。現在待っているパターン位置別に最大値を保ち、各語を捨てる・全部流すの2通りを遷移する。
- **計算量:** 語数 $B$、総文字数 $T$ で $O(D(B+T))$ 時間、$O(D+256)$ 空間。

<a id="text-overlapping-identical-word-factorizations"></a>

## 同じ文字列2個の真の重なりで作れる全ての元文字列長

語に対し、同じ二つの語を同じ向きにずらして非空かつ真に重ね、指定語を得られる全てのコピー長を求める。

- **API:** `overlapping_twin_factor_lengths(s)`。同一位置に重ねる場合、接触するだけの場合は除く。
- **根拠:** コピー長を $k$ とすると $N/2<k<N$ かつ長さ $k$ の接頭辞と接尾辞が等しいことが必要十分。接頭辞関数の失敗辺を長い順にたどり、この範囲だけを出力する。
- **計算量:** $O(N)$ 時間・空間。

<a id="text-substitute-to-a-whole-word-interleaving"></a>

## 2語の順序を維持したマージにする最少文字置換を求める

二語と候補語に対し、候補の文字を最少回数置き換えて、二語の全ての文字を各語内の順序のまま混ぜた語にする。

- **API:** `repair_ordered_two_source_interleaving(a,b,t)`。同じ文字でも出典は区別する。
- **根拠:** 両入力から使った接頭辞長の組を状態とする。末尾がA由来・B由来の2候補に、候補語の対応字との不一致を加える。各最小遷移の選択を保存すれば末尾から復元できる。
- **計算量:** 両方非空なら $O(NM)$ 時間・状態、片方が空なら $O(N+M)$ 時間・状態。数値は $O(M)$ 語、復元には状態ごと1ビット。

<a id="text-exact-factor-balance-span-with-inventory"></a>

## 全区間の |#0−#1| の最大値が指定値となる二値列構成

0と1の在庫と整数 $k$ に対し、在庫を使い切り、連続部分語について0と1の個数差の絶対値の最大がちょうど $k$ になる二進語を作る。

- **API:** `binary_inventory_at_exact_balance_span(zeros,ones,k)`。空在庫の最大値は0とする。
- **根拠:** 多い側を $a$、少ない側を $b$ とする。非空なら $1\le k\le a$ かつ $a-b\le k$ が必要。多い側を $k$ 個置き、残りの多い側は少ない側と対にし、最後に少ない側の余りを置けば、累積差は幅 $k$ の区間から出ず両端を訪れる。
- **計算量:** 出力長 $N$ に対し $O(N)$ 時間、出力以外 $O(1)$ 空間。

<a id="text-shortest-palindromizing-shuffle-interval"></a>

## 1区間内だけの並べ替えによる最短回文化区間

英小文字列に対し、一つの連続区間内だけを任意に並べ替えて全文を回文にできる最短区間を求める。

- **API:** `shortest_interval_shuffle_to_palindrome(s)`。奇数長・偶数長を許し、既に回文なら空区間。
- **根拠:** 選択区間と鏡像区間の外の文字対は元から一致している必要がある。鏡像にだけある位置は選択側の在庫から同字を要求し、残りは対に分ける（中央が選択内なら1字余ってよい）。不一致と文字個数の累積表で各窓を判定する。実行可能な窓の拡大も可能なので長さを二分探索できる。
- **計算量:** $O(26N\log N)$ 時間、$O(26N)$ 空間。

<a id="text-append-to-miss-a-subsequence-index"></a>

## 文字列への最短末尾追加で指定列の部分列から外す構成

固定の本文と複数の問い合わせ語に対し、許可文字を右に足し、本文の部分列でなくする最小の追記長と実例を求める。

- **API:** `ShortestAbsentAppendIndex(s,k); minimum(t), extension(t)`。許可文字はaから先頭 $1\le k\le26$ 個。
- **根拠:** 問い合わせを貪欲に埋めた最初の終端だけを考えればよい。残りの本文にない字ならそれを足せば終了。全てある場合、最も遅く初出する字を次に選ぶと残り本文が他の選択の接尾辞になり、その先の必要長は最小になる。
- **計算量:** 構築 $O(kN)$ 時間・空間、長さ $M$ の照会 $O(M)$ 時間、証人を作る場合は追記長分も必要。

<a id="text-count-dyck-breaking-open-close-removals"></a>

## 開き括弧と閉じ括弧を1個ずつ消して不正となる対を数える

正しい括弧列から開き括弧・閉じ括弧を各1個消すとき、残りが正しい括弧列でなくなる位置対を数える。

- **API:** `count_open_close_erasures_breaking_dyck(s)`。入力は正しい括弧列。総数がuint64を超えると例外。
- **根拠:** 開きを先に消し、閉じを後で消すと、その間だけ深さが1下がる。その間に元の深さ0がある場合に限り壊れる。深さ0に戻る区切りごとに、その前の成分の開きを集計し、後ろの各閉じと組ませる。
- **計算量:** $O(N)$ 時間、$O(1)$ 空間。

<a id="text-least-full-bag-permutation-covering-subsequence"></a>

## 指定部分列を含む文字多重集合の辞書順最小並べ替え

必須部分列と使用する文字の多重集合が与えられる。多重集合の全文字を並べ替え、指定部分列を含む辞書順最小文字列を求める。

- **API:** `least_bag_order_embedding(required,bag)`。辞書順は符号なしバイト。
- **根拠:** 埋込みに必要な字を取り分け、余分は昇順に扱えばよい。次に置けるのは必須列の先頭か余分の最小で、小さい方を採る。同字なら必須側を先に消費しても、逆順で使う解の同字の役割を交換できる。
- **計算量:** $O(N+M+256)$ 時間、出力以外 $O(256)$ 空間。

<a id="text-cyclic-shift-or-price-to-fill"></a>

## 循環シフトとの論理和を重ねて全ビットを立てる最小費用を求める

二進円環に対し、現在の列と $d$ 個右に循環した列の論理和を取る操作に費用 $d$ がかかるとき、全てを1にする最小費用を求める。

- **API:** `minimum_cyclic_shift_union_price(s)`。各操作では変更前の列を使う。空列の費用は0。
- **根拠:** 費用合計 $C$ なら、新しく1になる場所は元の1から選んだシフト量の部分和だけ右にある。従って最長の0ランの終端へはその長さ以上かかる。毎回1だけ右へ広げれば、まさにその回数で全てに達する。
- **計算量:** $O(N)$ 時間、$O(1)$ 空間。

## 使用例

~~~cpp
#include "daily/string/WildcardEmbeddingsAndShuffles.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(least_wildcard_filling_embedding("??b","cb")=="acb");
    assert(maximum_completed_cycle_block_score({"nar","ek"})==5);
    assert(overlapping_twin_factor_lengths("ababa")==std::vector<std::size_t>{3});
    assert(repair_ordered_two_source_interleaving("ab","cd","acxd")->changes==1);
    assert(binary_inventory_at_exact_balance_span(3,2,2).has_value());
    assert(shortest_interval_shuffle_to_palindrome("baba")->second==2);
    assert(ShortestAbsentAppendIndex("abacaba",3).minimum("b")==2);
    assert(count_open_close_erasures_breaking_dyck("()()")==1);
    assert(least_bag_order_embedding("ba","aabc")=="abac");
    assert(minimum_cyclic_shift_union_price("0110")==2);
}
~~~
