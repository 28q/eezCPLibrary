---
title: 倍数位置・周期・桁に制約のある文字列編集
documentation_of: ../../daily/string/DivisibilityAndPeriodEdits.hpp
---

独立した固定操作です。名前空間は `eez::daily`、添字は0始まり、区間は半開区間です。$N$ は入力長です。

<a id="text-uniform-nonmultiple-overwrite"></a>

## 指定整数の倍数添字以外への一括代入による等値化の最小回数

語と目標文字に対し、正整数を選び、その倍数でない位置を目標文字にする操作の最少回数と操作列を求める。

- **API:** `uniform_by_nondivisible_overwrites(s,target)`。この操作に限り位置は1始まり。空語は0手。戻り値は optional<vector<size_t>>。
- **根拠:** 1手で終わるには、選ぶ数の最大の倍数（後半にある）が既に目標文字であることが必要。その後半位置自体を選べば十分。該当しない場合も $N\ge3$ なら $N,N-1$ の順で全位置を書ける。
- **計算量:** $O(N)$ 時間、出力を除き $O(1)$ 空間。

<a id="text-divisible-letter-frequency-ceiling"></a>

## 各文字数が指定数の倍数となる次の語を求める

英小文字列と正整数に対し、同じ長さで入力以上かつ各文字の出現数が指定数の倍数となる辞書順最小の語を求める。

- **API:** `least_word_with_divisible_frequencies(s,k)`。半角英小文字、正の k。長さ0なら空語。
- **根拠:** 長さが倍数でなければ不可能。各接頭辞を維持し、右端から最初に増やせる字を試す。端数を埋めるのに必要な総字数を定数時間で更新し、残りは a、各不足分は昇順に並べる。
- **計算量:** $O(26N)$ 時間、出力を除き $O(26)$ 空間。

<a id="text-balanced-every-window-fill"></a>

## 全固定長区間で0と1の個数が等しい二値列補完

0・1・疑問符の列と窓幅に対し、各窓の0と1が同数になる辞書順最小の補完を求める。

- **API:** `complete_all_balanced_windows(s,k)`。幅が長さを超えるなら条件は空で、穴は全て0にする。幅0はエラー。
- **根拠:** 隣り合う窓の1の数が等しいので $s_i=s_{i+k}$。各剰余類の固定値をまとめ、最初の窓の0が半数になるように前から埋める。
- **計算量:** $O(N)$ 時間、結果を含め $O(N)$ 空間。

<a id="text-construct-adjacent-lcp-schedule"></a>

## 隣接語の共通接頭辞長を指定して語列を構成する

非負整数列に対し、隣接する各語対の最長共通接頭辞長が順に指定値となる二文字アルファベットの等長語列を構成する。

- **API:** `words_with_consecutive_lcps(lengths,output_cap)`。幅は最大指定値+1、指定なしは幅1の1語。出力総長が上限を超えれば length_error。
- **根拠:** 全て a の語から始め、次の語では指定位置の文字だけを反転する。それより前は同一でその位置は異なるので、LCPが指定値と一致する。
- **計算量:** 要求数 $M$、出力長 $Z$ に対し $O(M+Z)$ 時間、$O(Z)$ 空間。

<a id="text-delete-ten-inversion-shortlex"></a>

## 隣接10のうち1文字を削除する反復操作の最短辞書順最小列

二進語に対し、隣接する10からどちらか1字を消す操作で到達する最短の語のうち、辞書順最小のものを求める。

- **API:** `shortest_then_least_after_ten_deletions(s)`。空語可。
- **根拠:** 先頭の0列と末尾の1列は消せない。その間の1から0までの非空部分は少なくとも1字残る。隣接10の1を消すか、0の連続部を左の1で減らせば最後の0だけを残せる。
- **計算量:** $O(N)$ 時間、出力を除き $O(1)$ 空間。

<a id="text-erase-alphabet-neighbor-exposure"></a>

## 直前のアルファベット文字に隣接する文字を最多消去する

英小文字列に対し、直前のアルファベット文字が左右に隣接する文字だけ消せるとき、最多消去を達成する手順を求める。

- **API:** `erase_next_to_alphabet_predecessor(s)`。元の添字を返すので、消去後の添字変化を意識せずに扱える。
- **根拠:** 大きな文字から処理する。小さい文字を消す前に露出した大きい文字を消しても、小さい文字の消去に必要な隣の文字を奪わない。途中により小さい文字が介在する場合、その区間の最小文字は大きい両端だけでは消せないため、同じ段に新たな接触機会は生まれない。
- **計算量:** $O(26N)$ 時間、$O(N)$ 空間。

<a id="text-period-prefix-signed-balance"></a>

## 周期無限二値列の接頭辞の0個数−1個数が指定値になる個数

非空の二値列を無限に反復した列で、0の出現数−1の出現数が指定整数と等しい接頭辞の個数を求める。

- **API:** `count_repeated_word_prefix_balance(s,x)`。空接頭辞も含む。unbounded が真のとき finite_count は未使用（0）。
- **根拠:** 周期内の位置 $i$ ごとに収支は $p_i+tD$（$t\ge0$）。$D=0$ なら一致する位置が一つでもあれば無限、それ以外は位置ごとに非負整数解の存在を調べる。
- **計算量:** $O(N)$ 時間、$O(1)$ 空間。

<a id="text-periodic-decimal-ceiling"></a>

## 指定周期を持つ入力以上かつ等長の辞書順最小十進表記

非空の十進表記と周期に対し、入力以上かつ指定周期を持つ同じ文字数の辞書順最小表記を求める。

- **API:** `least_decimal_periodic_ceiling(s,k)`。$1\le k\le N$、先頭0可。周期は最小周期でなくてよい。
- **根拠:** 先頭 $k$ 桁を繰り返す。入力未満なら先頭ブロックを1増やしたものが次の候補。全桁9のブロックの場合は元より小さくならない。
- **計算量:** $O(N)$ 時間・空間。

<a id="text-construct-1337-embeddings"></a>

## 1337という部分列が指定数だけ現れる語を作る

非負整数に対し、部分列1337の添字の選び方が指定数に等しい1・3・7だけの語を求める。

- **API:** `word_with_1337_subsequence_count(n,output_cap)`。最短性は要求しない。0には空語。作る語が上限を超えれば length_error。
- **根拠:** 先頭の1は1個。各7の直前までに3が $j$ 個あれば、その7は $\binom{j}{2}$ 個を加える。残数以下の最大三角数を順に引き、逆順に3を補って7を置く。
- **計算量:** 出力長 $Z$、置く7の個数 $G$、出力上限 $B$ に対し $O(Z+G\log B)$ 時間、$O(Z)$ 空間。

<a id="text-least-positive-decimal-split-sum"></a>

## 十進数字列の二分割による正整数和の最小化

先頭0のない正の十進表記に対し、両片を先頭0のない正整数にする一つの切れ目のうち、和を最小にするものを求める。

- **API:** `minimum_positive_decimal_split(s)`。同じ最小和なら最も左の切れ目。
- **根拠:** 二片の長い側の桁数について、実現可能な最小値を $L$ とする。その分割の和は $2\cdot10^L$ 未満で、長い側が $L+2$ 桁以上なら必ずそれを超える。従って $L,L+1$ 桁となる高々4境界だけを多倍長加算する。
- **計算量:** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/string/DivisibilityAndPeriodEdits.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(uniform_by_nondivisible_overwrites("aba",'a')->size()==1);
    assert(least_word_with_divisible_frequencies("bbcd",2)=="bbdd");
    assert(complete_all_balanced_windows("?1?1",2)=="0101");
    assert(words_with_consecutive_lcps({1,0}).size()==3);
    assert(shortest_then_least_after_ten_deletions("1100")=="0");
    assert(erase_next_to_alphabet_predecessor("abc").size()==2);
    assert(count_repeated_word_prefix_balance("01",1).unbounded);
    assert(least_decimal_periodic_ceiling("12340",2)=="13131");
    assert(word_with_1337_subsequence_count(1)=="1337");
    assert(minimum_positive_decimal_split("1234")->sum=="46");
}
~~~
