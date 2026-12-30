---
title: 二値列の局所編集・隣接削除・二列の部分列配置
documentation_of: ../../daily/string/BinaryRepairsAndIndexedRewrites.hpp
---

独立した固定操作です。名前空間は `eez::daily`、添字は0始まり、区間は半開区間です。$N$ は入力長です。

<a id="text-point-assignment-alternating-deletion-queries"></a>

## 点置換のたびに指定区間を交互列へ直す最少削除数を求める

文字列への点置換と区間問合せに対し、区間内で同じ文字が隣り合わなくなるまでに必要な最少削除数を求める。

- **API:** `AlternatingRunDeletionIndex(s); assign(i,c); min_erases(l,r)`。任意バイトに対応。最少削除数の問合せ自体は本文を変更しない。
- **根拠:** 同字ランからは高々1字しか残せず各ランの先頭を残せば最適。答えは隣接同字の辺数なので、その指標をFenwick木に載せる。点の変更で変化し得る辺は両側の2本だけ。
- **計算量:** 構築 $O(N\log N)$、更新・照会 $O(\log N)$、空間 $O(N)$。

<a id="text-single-bit-raise-adjacent-pair-reset-plan"></a>

## 0→1 の一点置換と隣接11→00 による二値列変換

等長の二値列に対し、0→1 の一点置換と隣接11→00 の置換操作によって一方を他方に変換する最短手順を求める。

- **API:** `binary_raise_or_reset_adjacent_ones(s,t)`。Stepのerase_pairが真ならindexとその右を同時に0、偽ならindexを1にする。
- **根拠:** 消去の回数を $E$、最初と最後の1数の差を $d$（最後から最初を引く）とすると昇格は $d+2E$ 回で、$E$ を最小化すればよい。元1から目標0の各位置を辺で覆う必要がある。連続する必要位置を2個ずつ組み、余りを任意の隣と組むと最少。選択辺の端を昇格して消去し、最後に必要な1を立てる。
- **計算量:** $O(N)$ 時間・空間。

<a id="text-repair-two-forbidden-binary-subsequences"></a>

## 011と110のどちらも部分列に持たない最小反転語を作る

二進列に対し、011と110がいずれも部分列として現れない語へ変える最少点反転数を求める。

- **API:** `repair_no_011_or_110_subsequence(s)`。禁止は連続部分文字列でなく飛び飛びの部分列。
- **根拠:** 0を含むとき、その各0の左右にはそれぞれ高々1個の1しか置けない。従って1が高々1個か、先頭と末尾にだけ1があるか、0のない全1かのいずれか。3形態へのHamming距離を比較する。
- **計算量:** $O(N)$ 時間、返す語以外 $O(1)$ 空間。

<a id="text-equalize-binary-rows-with-swap-cross-flip"></a>

## 列内交換・同位置の行間交換・反転を使い二行を一致させる

同長の二進列2本と3種類の料金に対し、各列内の2位置交換、対応位置の2列間交換、任意の1ビット反転で両列を一致させる最少費用を求める。

- **API:** `minimum_binary_row_column_repair_cost(s,t,flip,swap,cross)`。料金は0以上のuint32。合計はuint64で検査。
- **根拠:** 不一致01・10を逆向きに組めば列内交換1回、同向きなら一方の行間交換を加えてから列内交換1回で直る。いずれも2反転と安い方を選ぶ。最短性は、不一致数を $D$、向きの個数差を $I$、反転数を $f$ とすると列内交換は少なくとも $(D-f)/2$ 回、行間交換は少なくとも $(|I|-f)/2$ 回（負なら0）必要なことによる。多数側から反転する組合せでこの下界は同時に達成される。
- **計算量:** $O(N)$ 時間、$O(1)$ 空間。

<a id="text-count-target-shuffles-of-two-nonempty-subsequences"></a>

## 二語それぞれの非空部分列を混ぜて目標を作る埋め込み数を求める

二語 $A,B$ と目標語 $T$ に対し、両方の語から1文字以上を選び、語内順序を保って混ぜて $T$ を作る方法を数える。

- **API:** `count_two_source_partial_embeddings(a,b,t,mod)`。法は正のuint32。使わない位置があってよいが、片方の語だけの方法は除く。
- **根拠:** 各語の直近の選択位置（未使用には番兵）を状態とし、次の1字をどちらから選ぶかで遷移。各列または行の直前までの全状態の和を累積すれば、1層あたり表のサイズに比例する。最後は両位置が番兵でない状態を合計。
- **計算量:** 各長さを $A,B,T$ として $O((A+1)(B+1)(T+1))$ 時間、$O((A+1)(B+1))$ 空間（空入力を含む）。

<a id="text-least-subsequence-retaining-each-letter-at-least-once"></a>

## 各文字を少なくとも1個残す削除による辞書順最小列

英小文字列で、現在2個以上ある文字の好きな1個を消せる。0回以上の削除で得られる辞書順最小の語を求める。

- **API:** `least_subsequence_preserving_all_present_letters(s)`。各字をちょうど1個残す制約ではない。たとえば aab は aab のままの方が ab より小さい。
- **根拠:** 未採用文字の最終出現のうち最も早い位置を越えてはならない。それまでで最小の字を最も早い場所から取り、最終出現制約を更新する。全種を採用した後はそこで止める方が短い接頭辞として小さい。
- **計算量:** $O(26N)$ 時間、$O(N+26)$ 空間。

<a id="text-longest-factor-palindrome-after-one-erasure"></a>

## ちょうど1文字消すと回文になる最長連続区間を求める

文字列に対し、区間内の1文字を消すと回文になる最長の非空連続区間を求める。

- **API:** `longest_one_erasure_palindromic_factor(s)`。1文字の区間も空語へ削除してよい。
- **根拠:** 消した字が端なら残った1文字短い区間が回文であることが必要十分。内側なら両端が等しく、内側の区間が1消去可能でなければならない。回文・1消去可能の2種類を長さ順に更新し、直前2層だけ持つ。
- **計算量:** $O(N^2)$ 時間、$O(N)$ 空間。
- **関連:** [同じ最適値を求める旧API](WordMultiplicityAndEditingProfiles.hpp.html#text-longest-factor-palindromic-after-exactly-one-erasure)。

<a id="text-count-binary-words-glued-from-odd-monochrome-runs"></a>

## 奇数長同値区間の境界を異値にした連結による二値列数

奇数長の単色語を出発点とし、端の文字が異なる2語だけを連結できる。長さ $N$ の異なる完成二進語の個数を求める。

- **API:** `count_words_glued_at_unlike_odd_runs(n,mod)`。空語は生成しない。$N$ はuint64、法は正のuint32。
- **根拠:** 新しい境界でランは融合しないので各ラン長が奇数であることが必要十分。最初の字を決めれば語と奇数の順序付き和が一対一。先頭の項が1ならそれを除き、3以上なら2減らすとFibonacci漸化式になる。2次行列の累乗で計算する。
- **計算量:** $O(\log(N+2))$ 時間、$O(1)$ 空間。

<a id="text-priority-close-equal-letter-merges"></a>

## 現在の添字差が K 以下の同字対の右要素の辞書順選択削除

文字列で現在位置の距離が $K$ 以下の同字対を選び、右側を消す。左端が最小、次に右端が最小の対を毎回使った後の語を求める。

- **API:** `merge_leftmost_close_equal_letters(s,k)`。英小文字。距離は元添字の差でなく現在残っている字の位置差。
- **根拠:** 各左端では同字の次出現だけ調べればよい。生存数をFenwick木で持つ。1削除で距離が縮む各字種の連続同字対は、その位置をまたぐ1対だけなので各字種の直前出現の候補だけ更新し、最小の有効左端を取り続ける。
- **計算量:** $O(26N\log N)$ 時間、$O(N+26)$ 空間。

<a id="text-disjoint-single-use-wildcard-rewrite-cover"></a>

## 重ならない1回限りのワイルドカード置換で目標語を作る

同長の二語と、入力側だけにワイルドカードを含められる等長の置換候補が与えられる。使用区間を重ねずに目標語を作る最少費用を求める。

- **API:** `cheapest_disjoint_wildcard_word_rewrites(s,t,rules)`。* は任意の1字。費用は基本料金＋ワイルドカード数。検査した到達接頭辞費用がuint64を超える場合は例外。
- **根拠:** 使用位置が重ならないため左から順に処理できる。先頭から位置までを作る最少費用を持ち、等しい1字をそのまま残すか、原文に一致し対応する目標区間をそのまま書くルールを一度使う。
- **計算量:** 規則長合計を $L$ として $O(N(L+1))$ 時間、規則数 $R$ に対し $O(N+R)$ 補助空間。

## 使用例

~~~cpp
#include "daily/string/BinaryRepairsAndIndexedRewrites.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    AlternatingRunDeletionIndex idx("AAB"); assert(idx.min_erases(0,3)==1);
    idx.assign(1,'B'); assert(idx.min_erases(0,2)==0);
    assert(binary_raise_or_reset_adjacent_ones("11","00")->steps.size()==1);
    assert(repair_no_011_or_110_subsequence("0110").first==1);
    assert(minimum_binary_row_column_repair_cost("01","10",10,2,3)==2);
    assert(count_two_source_partial_embeddings("ab","cde","ace")==1);
    assert(least_subsequence_preserving_all_present_letters("aab")=="aab");
    auto p=longest_one_erasure_palindromic_factor("abca"); assert(p.second-p.first==4);
    assert(count_words_glued_at_unlike_odd_runs(4)==6);
    assert(merge_leftmost_close_equal_letters("abba",2).word=="ab");
    std::vector<DisjointWildcardRewrite> rules{DisjointWildcardRewrite{"a*","xy",3}};
    assert(cheapest_disjoint_wildcard_word_rewrites("ab","xy",rules)->cost==4);
}
~~~
