---
title: 括弧・語の選択・辞書照合
documentation_of: ../../daily/string/WordSelectionAndBrackets.hpp
---

独立した固定操作です。名前空間は `eez::daily`、添字は0始まり、区間は半開区間です。$N$ は入力長です。

<a id="text-one-error-consensus"></a>

## 全候補と1文字以内で一致する共通語

等長の語の列に対し、各語と異なる位置が高々1個の語を1つ求める。

- **API:** `one_mismatch_consensus(words)`。バイト単位。空リストは空文字。長さ不一致は invalid_argument。
- **根拠:** 先頭語との相違が3個以上の語があれば三角不等式に反する。相違2個の語があれば、解は先頭語のその2位置の一方だけを相手に合わせた2候補に限られる。相違1以下しかなければ先頭語自身が解。
- **計算量:** $O(MN)$ 時間、出力を含め $O(N)$ 空間（$M$ 語・各長 $N$）。

<a id="text-two-subseq-balanced-superword"></a>

## 二つの括弧列を部分列に含む最短の正しい括弧列

二つの括弧列に対し、両方を部分列として含む正しい括弧列のうち最短のものを1つ求める。

- **API:** `shortest_balanced_common_superword(a,b,state_cap=32000000)`。丸括弧のみ。状態数が上限を超えれば length_error（不可能扱いにはしない）。
- **根拠:** 両部分列の消費位置と括弧の深さを状態とし、次の開閉1文字ごとに幅優先探索する。各入力の全記号は対応する開閉を1つずつ補えば2倍長で埋め込めるので、最短解の深さは長さの和以下。
- **計算量:** 時間・空間 $O((N+1)(M+1)(N+M+1))$。

<a id="text-three-run-mirror-subsequence"></a>

## 同一文字の左右同長部分と一種類の中央文字からなる最長部分列

バイト列に対し、同一文字の左右両翼と、1種類の中央文字からなる回文部分列の最長長を求める。

- **API:** `longest_three_block_mirror(s)`。形は $a^k b^m a^k$。片方の指数は0でもよい。
- **根拠:** 両翼文字と本数を固定すると、その文字の左端・右端から必要本数ずつを取るのが最も広く中央を空ける。中央で出現最多の文字を採用する。両端を動かしながら頻度を更新する。
- **計算量:** $O(256N+256)$ 時間、$O(N+256)$ 空間。

<a id="text-balanced-depth-coloring"></a>

## 括弧列の正則部分列への彩色で最大括弧深さを最小化

正しい括弧列と色数に対し、各色の部分列が正しく、各色の最大深さの最大値が最小となる彩色を求める。

- **API:** `balanced_depth_groups(s,g)`。$g>0$。不正な括弧列は invalid_argument。色は0始まり。
- **根拠:** 各対の開く直前の高さを色数で割った余りを色にする。対応する閉じも同色。最深位置で重なる $D$ 対を $g$ 色に分ける下界 $\lceil D/g\rceil$ を達成する。
- **計算量:** $O(N)$ 時間、出力以外 $O(1)$ 空間。

<a id="text-palindrome-count-word-redistribution"></a>

## 単語間で文字を交換して回文の個数を最大化

語列に対し、任意の二文字を入れ替えて各語の長さを変えずに作れる回文の最大個数を求める。

- **API:** `max_palindromes_after_word_swaps(words)`。バイト単位。空の語も回文として数える。
- **根拠:** 全体の同文字対を集める。長さ $L$ の語の回文には $\lfloor L/2\rfloor$ 対が必要十分。対を確保した残りは奇数長の中央や未採用語へ自由に分配できる。必要対数の昇順に採るのが最適。
- **計算量:** 総文字数 $T$、語数 $M$ に対し $O(T+M\log M)$ 時間、$O(M+256)$ 空間。

<a id="text-vowel-priority-dictionary"></a>

## 完全一致・大小文字・母音置換の順で辞書を補正

英字の辞書と照会語に対し、完全一致、大小無視、母音の同一視の優先順で辞書の最初の候補を返す。

- **API:** `CaseVowelDictionary(words).lookup(w)`。ASCII英字のみ。母音は a,e,i,o,u。空語可。
- **根拠:** 同じキーに対し登録順の最初だけ保存する写像を、原表記・小文字・母音マスクの3種類用意する。照会ではこの順に最初のヒットを返す。
- **計算量:** 最大語長 $L$・語数 $M$ で構築 $O(M L\log(M+2))$、照会 $O(L\log(M+2))$、格納 $O(M(L+1))$。

<a id="text-line-block-comment-erasure"></a>

## 行コメントと複数行コメントを取り除いて行を復元

ソース行の列に対し、固定規則の行コメントとブロックコメントを消去し、残った非空行を求める。

- **API:** `erase_literal_comment_lines(lines)`。競プロ用の限定文法。文字列リテラル・エスケープ・入れ子は解釈しない。1要素中の改行と閉じないブロックは invalid_argument。
- **根拠:** 通常とブロック内の2状態を走査する。通常時の // は行末まで破棄し、ブロックが終わるまでは行境界をまたいで出力バッファを保持する。
- **計算量:** 総文字数 $T$・行数 $M$ に対し $O(T+M)$ 時間、出力を含め $O(T+M)$ 空間。

<a id="text-minimum-length-palindrome-packing"></a>

## 長さ下限付き回文区間を非交差で最多採用

文字列と正の長さ下限に対し、互いに重ならない下限長以上の回文区間を最大個数選ぶ。

- **API:** `pack_long_palindromic_spans(s,k)`。$k>0$。候補がなければ空。
- **根拠:** 回文の両端を同じ回数ずつ落として長さ $k$ または $k+1$ にでき、他と干渉しない。Manacherでこの2長だけを検査し、終端が最も早い区間から貪欲に採用する。
- **計算量:** $O(N)$ 時間・空間。

<a id="text-disjoint-alphabet-word-selection"></a>

## 重複文字のない連結語を作る単語の選択

小文字語の列に対し、一部を入力順に連結し、どの文字も2度現れない語の最長長を求める。

- **API:** `max_disjoint_letter_word_concat(words,cap=22)`。同じ文字集合の有効語をまとめた後の候補数が cap を超えると length_error。小文字 a–z のみ。
- **根拠:** 内部重複のある語を除き、候補を26ビットの文字集合にする。互いに交わらない候補を全列挙し総ビット数を最大化。同じマスクを2枚同時に使えないので重複除去してよい。
- **計算量:** 総文字数 $T$、入力語数 $M$、有効異種数 $V$ として $O(T+M\log(M+2)+V 2^V)$ 時間、$O(M+26)$ 空間。

<a id="text-doubled-prefix-minimum"></a>

## 末尾削除と語の倍化で指定長の辞書順最小語

非空のバイト列と目標長に対し、末尾1文字の削除と現在の語の2回連結を繰り返し、指定長の辞書順最小列を求める。

- **API:** `minimum_doubled_truncated_word(s,k)`。辞書順は符号なしバイト順。$k=0$ は空文字。
- **根拠:** 各到達語は元の語の非空接頭辞の連結である（切り詰めと倍化で閉じる）。各接頭辞を無限反復した語の最小を $B$ とすると、どの接頭辞 $P$ にも $PB\ge B$ が成り立つため、これらを連結しても長さ $K$ の答えは $B$ の先頭 $K$ 文字を下回らない。一方、その最小接頭辞だけを倍化すれば達成できる。現候補の周期より小さい文字ならそこまでを新候補に、大きければ残りの接頭辞を打ち切る。等しい間、候補語の始点はその巡回シフトの中で最大なので、途中で切って先頭へ戻っても改善しない。
- **計算量:** $O(\min(N,K)+K)$ 時間、出力以外 $O(1)$ 空間。

## 使用例

~~~cpp
#include "daily/string/WordSelectionAndBrackets.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(one_mismatch_consensus({"abc","adc","acc"}) == "abc");
    assert(shortest_balanced_common_superword("(",")") == "()");
    assert(longest_three_block_mirror("abbbacc")==5);
    assert(balanced_depth_groups("(())",2)==std::vector<std::size_t>({0,1,1,0}));
    assert(max_palindromes_after_word_swaps({"ab","ba","z"})==3);
    assert(CaseVowelDictionary({"KiTe","kite"}).lookup("KETO")=="KiTe");
    assert(erase_literal_comment_lines({"a/*","*/b//c"})==std::vector<std::string>({"ab"}));
    assert(pack_long_palindromic_spans("abacc",2).size()==2);
    assert(max_disjoint_letter_word_concat({"un","iq","ue"})==4);
    assert(minimum_doubled_truncated_word("baac",7)=="baabaab");
}
~~~
