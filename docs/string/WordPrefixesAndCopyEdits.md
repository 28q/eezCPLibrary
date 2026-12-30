---
title: 接頭辞関数の追記・区間ソート・文字列の構成
documentation_of: ../../daily/string/WordPrefixesAndCopyEdits.hpp
---

独立した固定操作です。名前空間は `eez::daily`、添字は0始まり、区間は半開区間です。$N$ は入力長です。

<a id="text-read-minimum-deletion-chain-tape"></a>

## 辞書順最小となる一字削除を反復した全中間文字列の連結から指定文字を照会

語に対し、残りから1字消して辞書順最小にすることを繰り返し、元語から長さ1まで順に連結したテープの指定位置の文字を求める。

- **API:** `nested_least_deletions_tape_letter(s,pos)`。0始まりのuint64添字。二次長のテープは展開しない。
- **根拠:** 1回の最良削除は最初に下降する左字、下降がなければ末尾。同じ選択を繰り返した指定長の語は、残り削除数の間だけ直前の大きい字を落とす単調スタックで得る。削除数が余れば末尾から切る。
- **計算量:** $O(N)$ 時間・空間。

<a id="text-canonical-sorted-binary-copy-intervals"></a>

## 各指定区間だけを昇順ソートする相異なる結果数

二進語と複数の区間に対し、各区間を元語の別々のコピーで昇順整列したとき、得られる異なる全体語の個数を求める。

- **API:** `distinct_independently_sorted_binary_intervals(s,intervals)`。各編集は元語に独立。空区間は変化なし。
- **根拠:** 変化する区間では最初の1と最後の0が逆転している。この両位置は結果の最初と最後の変更位置であり、間のソート結果は一意。変化なしは一つにまとめて、正規化した両端の対を数える。
- **計算量:** 質問数 $Q$ に対し $O(N+Q\log Q)$ 時間、$O(N+Q)$ 空間。

<a id="text-temporary-suffix-prefix-function-queries"></a>

## 共通の基底語へ一時追記した部分の接頭辞関数を求める

基底語と各問い合わせ語に対し、問い合わせ語を基底語の末尾に一時的に足したとき、新たな各位置の最長真境界長を求める。

- **API:** `TemporaryPrefixExtensionIndex(base); after(suffix)`。毎回同じ基底に戻す。英小文字。空の基底・問い合わせにも対応。
- **根拠:** 基底内の状態遷移を全字について表にする。境界が追記域へ入ればその追記で計算した失敗辺をたどり、基底内へ戻れば表で1回遷移する。追記域での後退は、その域へ前進した総数以下。
- **計算量:** 基底長 $N$ で構築 $O(26N)$ 時間・空間、追記長 $M$ ごとに $O(M)$ 時間・空間。

<a id="text-shortest-windows-with-requested-occurrence-counts"></a>

## 各検索語が指定回数出現する最短区間を一括で求める

本文と複数の検索語・必要回数の組に対し、各語が必要回数以上現れる最短の連続区間を求める。

- **API:** `minimum_windows_by_pattern_multiplicity(s,requests)`。英小文字、パターン非空。重なった出現も区別する。必要回数0なら空区間。
- **根拠:** 辞書の全出現を終点順に得る。最後の出現を決めれば、対象語の直近 $k$ 出現の最初から現在の終点までが最短。語ごとのキューでこの幅を比較する。
- **計算量:** 本文長 $N$、語数 $Q$、辞書総長 $T$、状態数 $V$、列挙出現総数 $H$ として $O(N+T+Q+26V+H)$ 時間。キューの合計長は最大で観測済み出現総数と必要回数の合計の小さい方。

<a id="text-least-minimum-hamming-histogram-repair"></a>

## 文字頻度を指定した最小置換回数の辞書順最小列

語と同じ総長の目標ヒストグラムに対し、目標頻数を満たすための置換数を最小化し、その中の辞書順最小語を求める。

- **API:** `least_word_with_target_histogram(s,want)`。wantは256バイトの個数。辞書順は符号なしバイト。
- **根拠:** 残りで維持できる最大一致数は各字の元残数と目標残数の小さい方の和。各位置で小さい候補から選び、既定の一致数にまだ届くかをこの和の定数個の修正で判定する。
- **計算量:** $O(256N)$ 時間、出力以外 $O(256)$ 空間。

<a id="text-min-replacements-for-ternary-no-palindrome-range"></a>

## 三文字アルファベットの区間で非自明回文をなくす最少置換を答える

三種類の文字からなる語に対し、各指定区間を長さ2以上の回文がない語に変える最少の文字置換数を求める。

- **API:** `TernaryNoPalindromeReplacementIndex(s,alphabet); minimum(l,r)`。alphabetは異なる3字。各照会は独立。
- **根拠:** 非自明回文の中心は長さ2か3の回文。避けるには直前2字のどちらとも異なる字を置く必要があり、三文字では次字が強制される。従って6種類の周期3語の区間との不一致数の最小値が答え。
- **計算量:** 構築 $O(6N)$ 時間・空間、1照会 $O(6)$ 時間。

<a id="text-budgeted-global-predecessor-demotions"></a>

## 同一文字の全出現の一括辞書順減少による予算内の辞書順最小列

英小文字列と予算に対し、指定した一種類の文字を全箇所でアルファベットの直前の文字に置換する操作で得られる辞書順最小語を求める。

- **API:** `minimum_word_with_global_letter_demotions(s,budget)`。aの前はzとする原問題でも最適解にこの繰り戻しは不要。
- **根拠:** aからzへの操作を省けばaは最小に留まる。選んだ下降辺を降順に1回ずつ実行すると、同じ辺を使う他のスケジュール以下の文字を全位置に与えられる。先頭から今の文字を最小にするために未使用辺に予算を払い、既に選んだ辺は共有する。
- **計算量:** $O(26N)$ 時間、出力以外 $O(26)$ 空間。

<a id="text-count-chaotic-interleavings-of-two-factors"></a>

## 二語から部分語を一つずつ選び同字を隣接させずマージする

二語に対し、各語から非空の連続部分語を選び、各部分語内の順序を保って混ぜた結果に隣接同字がない選び方を求める。

- **API:** `chaotic_substring_interleaving_count(x,y,mod)`。同じ綴りでも採った元の区間・順序が異なれば別。
- **根拠:** 両方の右端と、最後の字がどちらから来たかを状態とする。同じ元または別の元から1字進め、直前との不一致を確認する。もう片側から初めて字を採る遷移は、一方だけの隣接異字な接尾辞数から始める。
- **計算量:** $O(NM)$ 時間、$O(\min(N,M))$ 空間。

<a id="text-least-greater-fixed-width-observed-alphabet"></a>

## 元にある文字だけを使う指定長の厳密な辞書順後続語を求める

語と目標長に対し、元語に現れた字だけで作るちょうどその長さの語の中から、元語より厳密に大きい最小語を求める。

- **API:** `least_longer_rank_in_observed_alphabet(s,k)`。符号なしバイト。目標長0や空の元語には候補なし。
- **根拠:** 長くする場合は元語の後ろに最小字を足せばよい。それ以外では先頭から目標長だけを取り、より大きい許可字がある右端を最小限だけ増やし、残りを最小字にする。
- **計算量:** $O(N+K+256)$ 時間、出力以外 $O(256)$ 空間。

<a id="text-nearest-dictionary-by-delete-and-append"></a>

## 任意位置削除と末尾追加の最小回数による辞書最近傍文字列

元語と目標語一覧に対し、元語から任意位置を1字消すか末尾に1字加える操作の最小回数が最も小さい目標を求める。

- **API:** `nearest_by_deletion_and_right_appends(s,dict)`。同点は辞書順序で早いもの。空辞書は不可能。2の累乗への適用では目標1を使う上界から長さ $2N+1$ 桁までの累乗で足りる。
- **根拠:** 元の文字で最後まで残る列は目標語の接頭辞であり、残りは右に足す。元語の出現位置表で各目標の最長の埋込み可能な接頭辞を探し、削除数と追記数を加える。
- **計算量:** 辞書総長 $T$、語数 $M$ に対し $O(N+M+T\log(N+2))$ 時間、最長語長 $L$ として $O(N+L+256)$ 空間。

## 使用例

~~~cpp
#include "daily/string/WordPrefixesAndCopyEdits.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(nested_least_deletions_tape_letter("cab",5)=='a');
    std::vector<std::pair<std::size_t,std::size_t>> q{ {0,3},{0,2},{1,2} };
    assert(distinct_independently_sorted_binary_intervals("100",q)==3);
    assert(TemporaryPrefixExtensionIndex("aba").after("b")[0]==2);
    std::vector<MultiplicityWindowRequest> requests{ {"aa",3} };
    assert(minimum_windows_by_pattern_multiplicity("aaaaa",requests)[0]->second==4);
    std::array<std::size_t,256> counts{}; counts['a']=counts['b']=1;
    assert(least_word_with_target_histogram("bb",counts).word=="ab");
    assert(TernaryNoPalindromeReplacementIndex("aaa").minimum(0,3)==2);
    assert(minimum_word_with_global_letter_demotions("cba",2).result=="aaa");
    assert(chaotic_substring_interleaving_count("a","b")==2);
    assert(least_longer_rank_in_observed_alphabet("abc",3)=="aca");
    assert(nearest_by_deletion_and_right_appends("1052",{"1024"})->cost==2);
}
~~~
