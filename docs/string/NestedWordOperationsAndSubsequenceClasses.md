---
title: 入れ子の文字交換・部分列の一意性・再帰語の操作
documentation_of: ../../daily/string/NestedWordOperationsAndSubsequenceClasses.hpp
---

独立した固定操作です。名前空間は `eez::daily`、添字は0始まり、区間は半開区間です。$N$ は入力長です。

<a id="text-count-unique-embedding-index-subsequences"></a>

## 抽出位置が一意に決まる部分列を数える

整数文字列から非空部分列を選ぶ。値列を保つ添字の選び方がただ一通りであるものの個数を求める。

- **API:** `count_uniquely_embedded_subsequences(a)`。整数の値域に制約なし。空入力は0。
- **根拠:** 各選択位置は直前と直後の選択位置の開区間で同値の別位置に動かせてはならない。逆にこの条件なら左詰め・右詰めの貪欲埋め込みが一致する。隣の同値位置を境界として有効な直前状態の和をFenwick木で管理する。
- **計算量:** $O(N\log N)$ 時間、$O(N)$ 空間。

<a id="text-lex-min-word-under-one-nested-subsequence-mirror"></a>

## 一つの部分列を逆順にして辞書順を最小化する

バイト列から偶数長の部分列を一度選び、その文字だけ逆順に書き戻す。得られる辞書順最小語と互いに入れ子の交換対を求める。

- **API:** `least_word_by_one_subsequence_reversal(s)`。空の選択可。バイトは符号なし順。
- **根拠:** 未確定の先頭より小さい後方文字があれば最小のものが必須。同じ最小字なら最後の出現を選ぶと、それ以前の候補が許した内側交換を全て実行でき、元の大きな文字もより後ろに移る。小さくできない先頭を交換に入れる必要はない。
- **計算量:** $O(N\log N)$ 時間、$O(N)$ 空間。

<a id="text-longest-subsequence-of-unique-doubled-letters"></a>

## 同じ二文字の組を種類ごとに一度だけ使う最長部分列

整数文字列から、各種類を高々一組だけ使って同じ二文字の組を連結した部分列を選ぶ。最大長を求める。

- **API:** `longest_subsequence_of_distinct_equal_pairs(a,alphabet)`。文字は $0$ 以上 $K$ 未満、$0\le K\le20$。使わない種類も許す。
- **根拠:** 使用済み種類の集合ごとに、最後の使用位置が最も早い実現だけ残せば以後の候補を失わない。次に足す種類の二度目の出現は逆走査で前計算する。
- **計算量:** $O(KN+K2^K)$ 時間、$O(KN+2^K)$ 空間（空アルファベットは定数）。

<a id="text-count-ternary-factor-pairwise-different-populations"></a>

## 三文字の出現数が互いに異なる部分文字列を数える

A・B・C からなる文字列の非空区間のうち、三つの出現数（0も含む）が全て異なるものを位置別に数える。

- **API:** `count_factors_with_three_distinct_frequencies(s)`。他の文字は拒否。空入力は0。
- **根拠:** 各二種類の頻度が等しいことは対応する接頭辞差が両端で等しいこと。二つの等式の共通部分は必ず三種類の頻度が全て等しい区間なので、二差の組の出現数も管理して包除する。
- **計算量:** $O(N\log N)$ 時間、$O(N)$ 空間。

<a id="text-minimize-largest-column-balanced-distinct-word"></a>

## 各桁の文字数を均等にして最大語を最小化する

文字数 $B$、固定長 $L$ の相異なる $BN$ 語を作り、各桁で各文字がちょうど $N$ 回現れるようにする。辞書順最大語が最小となる構成を求める。

- **API:** `minimax_column_balanced_words(n,width,radix)`。$2\le B\le10$, 幅は正、$N=0$ なら空集合。数字0始まり。
- **根拠:** 最大の字で始まる相異なる語が必ずN個あり、最小からN番目より下には最大語を置けない。その最小N語の各々から、全桁に同じ巡回加算を施したB語を作ると、先頭で群が分離し各列は均等。下限が実現する。
- **計算量:** $O(BNL)$ 時間・出力空間。

<a id="text-burn-one-and-invert-its-left-neighbor"></a>

## 1を消し左隣を反転して目標の二進語に一致させる

等長二進語に対して、先頭以外の1を消して左隣を反転できる。目標語への最少回数を求める。

- **API:** `minimum_left_toggle_burns(s,t)`。空入力も可。毎回、右の1は必ず消える。
- **根拠:** 1は左へ一歩進むか、左の1と消える。粒子は交差できず、空き目標1には未処理の最左粒子を割り当てればよい。先に不要な粒子がある場合は次の粒子とそこで消す。より遠い粒子との組合せは途中の二軌跡を近い側同士に結び直せば距離が増えず、消滅を左に遅らせる必要もない。
- **計算量:** $O(N)$ 時間・空間。

<a id="text-letter-counts-of-fibonacci-concatenation-ranges"></a>

## 二つの語から作るフィボナッチ連結語で区間文字数を求める

初項 $X,Y$、以後 $F_i=F_{i-1}F_{i-2}$ とした語の指定項に対し、先頭 $H$ 字以下の区間に指定字が何度現れるかを求める。

- **API:** `FibonacciWordLetterCounts(x,y,term,horizon); size(); count(l,r,c)`。非空の英小文字種語、項番号1始まり。上限と添字はuint64。
- **根拠:** 親は左の項から始まるため、第二項以降で長さがH以上になれば以後の接頭辞は同じ。左部分全体を取るときだけ前計算頻度を足す。このとき左長は打切り未満で正確。初項では出現添字の二分探索を使う。
- **計算量:** 初項の総長 $L$、作った項数 $D=O(1+\log(H+1))$ として、構築 $O(L+26D)$ 時間・空間、問い合わせ $O(D+\log L)$。

<a id="text-winning-first-letters-substring-extension-game"></a>

## 部分文字列を一文字ずつ延ばす対戦の勝ち初手を求める

空語から始め、元の語の部分文字列である限り末尾へ一文字を足す。交互に操作して手詰まりの側が負けるとき、勝てる全ての初手を求める。

- **API:** `winning_first_letters_in_substring_game(s)`。任意バイト列。空のゲームでは手なし。
- **根拠:** 圧縮接尾辞木では辺の途中に分岐がなく、長さdの辺を選ぶと終点までd手が強制される。終点の勝敗とdの偶奇でその手が勝つか分かるので葉から順に判定する。
- **計算量:** 接尾辞木構築込み $O(N\log N)$ 時間、木完成後の追加空間 $O(N)$。構築時の一時領域は SuffixTree に従う。

<a id="text-count-dyck-words-under-balanced-factor-reflections"></a>

## 正しい括弧部分列の鏡映で得られる異なる語を数える

正しい括弧列から、正しい括弧列になっている連続区間を選び、逆順にして各括弧を反転できる。反復で得られる異なる語の個数を求める。

- **API:** `count_balanced_factor_mirror_words(s)`。空語も可。非Dyck語は拒否。括弧対数は法未満。
- **根拠:** 正しい区間は共通の親を持つ連続した部分木の並びであり、鏡映は無順序木形を変えない。隣接二木をまとめて鏡映し両内部を再び鏡映すれば二木だけを交換でき、各親で任意の子順序を独立に実現できる。子の形別多重度で割った多項係数を全節点（仮想根も含む）で掛ける。
- **計算量:** $O(N\log N)$ 時間、$O(N)$ 空間。子の形列を整列して比較辞書で共有し、問い合わせ側の各列長の合計は $O(N)$。

<a id="text-survivor-under-successor-stable-partition"></a>

## 直前文字別に後続字を安定分配し続けた最後の一字を求める

二文字 A,B の語から、Aの直後の全字とBの直後の全字を各々元の順で回収し、前者、後者の順につなぐ。長さ1になるまで繰り返した結果を求める。

- **API:** `last_letter_after_successor_partitions(s)`。語は非空。
- **根拠:** 末尾Aは保たれる。初めから昇順かつ末尾Bならこの性質も保たれる。それ以外で末尾にBがt個続くときは、その前のBAに由来するAの後ろにBがちょうどt−1個並び、やがて末尾がAになる。
- **計算量:** $O(N)$ 時間、$O(1)$ 空間。

## 使用例

~~~cpp
#include "daily/string/NestedWordOperationsAndSubsequenceClasses.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> a{1,2,1};
    assert(count_uniquely_embedded_subsequences(a)==5);
    assert(least_word_by_one_subsequence_reversal("cba").word=="abc");
    assert(minimum_left_toggle_burns("001","100")==2);
    assert(count_balanced_factor_mirror_words("(())()")==2);
    FibonacciWordLetterCounts f("a","b",10,10);
    assert(f.count(0,3,'b')==2);
}
~~~
