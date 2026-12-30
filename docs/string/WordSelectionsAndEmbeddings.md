---
title: 文字列の選択・ワイルドカード補完・部分列出現数
documentation_of: ../../daily/string/WordSelectionsAndEmbeddings.hpp
---

独立した固定操作です。名前空間は `eez::daily`、添字は0始まり、区間は半開区間です。$N$ は入力長です。

<a id="text-subset-with-majority-letter"></a>

## 連結後に厳密過半数を占める文字が存在する最大文字列部分集合

語の列に対し、選んだ語の総文字数の半分を超えて現れる文字が存在するように、選ぶ語数を最大化する。

- **API:** `largest_strict_majority_word_subset(words)`。バイト列。どれも選べない場合は majority が空。
- **根拠:** 候補文字の個数を $a$、その他を $b$ とし、各語の利得 $a-b$ を降順に並べる。上位 $k$ 個の和は同数の任意の選択以上なので、和が正の最長接頭辞が最適。文字ごとに比較する。
- **計算量:** 出現文字数 $A$、総長 $T$、語数 $M$ に対し $O(A(T+M\log M))$ 時間、$O(M+256)$ 空間。

<a id="text-count-alternating-fillable-factors"></a>

## 交互列に補完できる部分文字列を数える

0・1・疑問符からなる語に対し、疑問符を埋めて隣り合う文字が異なるようにできる部分文字列の添字区間数を求める。

- **API:** `alternating_completable_substring_count(s)`。補完方法が複数でも区間は1回だけ数える。64ビットを超える結果は overflow_error。
- **根拠:** 位置の偶奇と文字の XOR を位相とする。固定文字で両位相が現れる区間だけ不可能。各終点について、両位相の最終出現の早い方を越えた始点を全て足す。
- **計算量:** $O(N)$ 時間、$O(1)$ 空間。

<a id="text-sum-embeddings-all-wildcard-assignments"></a>

## 全ての穴埋めについて指定部分列の出現数を合計する

有限アルファベット、穴のある語、目標語に対し、全完成語に含まれる目標部分列の添字の選び方の総和を指定法で求める。

- **API:** `sum_embeddings_over_wildcard_fillings(s,target,alphabet,hole,mod)`。穴と文字集合は互いに素、法は正の32ビット。空の目標なら補完数。
- **根拠:** 目標の先頭 $j$ 字を作った数を状態とする。穴を使わない遷移は全字の選択肢数倍し、使う遷移は必要な1字だけに限られる。
- **計算量:** 目標長 $M$ に対し $O(NM+N+M)$ 時間、$O(M)$ 空間。

<a id="text-maximize-pair-subsequence-under-replacements"></a>

## 置換予算内で指定2文字部分列の出現数を最大化する

語、2文字からなる目標、置換予算に対し、目標を部分列として選ぶ添字対の個数を最大化する。

- **API:** `most_pair_embeddings_after_changes(s,a,b,k,cell_cap)`。同じ文字2個の目標も可。DP表が上限を超えれば length_error。
- **根拠:** 異字なら処理済み部分の使用予算と第1字の数で最大対数を持つ。次の文字が第2字なら先行する第1字の数を加える。元の字と両目標字以外へ置換する利点はない。同字なら出現数を最大にして二項係数を取る。
- **計算量:** $K=\min(k,N)$ として異字 $O(N^2(K+1))$ 時間、$O(N(K+1))$ 空間。同字は $O(N)$ 時間、$O(1)$ 空間。

<a id="text-sweep-reverse-all-windows"></a>

## 全固定長区間の順次反転による辞書順最小結果と区間長

語に対し、幅を一つ決め全てのその幅の窓を左から順に反転するとき、結果が辞書順最小になる幅を求める。

- **API:** `least_word_after_window_reversal_sweep(s)`。同点は最小幅、空語には幅0。符号なしバイト順。
- **根拠:** 幅 $k$ では元の $k$ 文字目以降が順番に窓の左端として確定し、先頭 $k-1$ 字だけが移動部分に残る。その向きは反転回数 $N-k+1$ の偶奇で決まる。各候補の文字を直接参照して比較する。
- **計算量:** $O(N^2)$ 時間、出力以外 $O(1)$ 空間。

<a id="text-expand-from-finite-letter-reserve"></a>

## 文字別挿入個数上限付きの目標文字列への到達判定

元文字列、目標文字列、各文字の挿入可能個数が与えられる。元文字列の文字順を保ったまま上限内の文字を挿入し、目標文字列にできるか判定する。

- **API:** `expand_with_letter_inventory(s,goal,supply)`。各在庫は1回まで。重複する文字は同種として扱う。
- **根拠:** 元語を部分列として左詰めに配置する。完全に配置できたなら、残りに必要な各字数はどの配置でも目標頻数と元頻数の差で一定。在庫との照合が必要十分。
- **計算量:** 全入力長 $T$ に対し $O(T)$ 時間、出力を除き $O(256)$ 空間。

<a id="text-pair-words-by-vowel-count-and-tail"></a>

## 母音数と末尾母音に制約のある四語組を最大個数作る

語の列に対し、第1・第3語の母音数が等しく第2・第4語は母音数と末尾母音が等しくなる、互いに素な四語組を最大限作る。

- **API:** `maximum_vowel_pair_quartets(words,vowels)`。どの語も指定母音を1個以上含む。返す順は左上・右上・左下・右下。
- **根拠:** 母音数と末尾母音で揃う強い対を最大限先に作る。各母音数グループの残りを弱い対にすれば、そのグループの総対数も最大。強い対数と全対数の半分の小さい方を、強弱または強強の組合せで実現する。
- **計算量:** 総長 $T$、語数 $M$ に対し $O(T+M\log M)$ 時間、$O(M)$ 空間。

<a id="text-doubled-symbol-around-separator"></a>

## 同じ文字の隣接対で区切り字を挟む方法を数える

語と異なる二つの文字に対し、指定の区切り字より前と後で、もう一方の文字の隣接対を一つずつ選ぶ方法の個数を求める。

- **API:** `count_adjacent_pair_separator_pair(s,doubled,separator)`。隣接対の候補同士は重なっていてもよい。64ビットを超える答えは overflow_error。
- **根拠:** 各区切り位置の左にある対と右にある対は独立。その個数の積を全区切り位置で合計する。
- **計算量:** $O(N)$ 時間、$O(1)$ 空間。

<a id="text-reorder-avoid-alphabet-neighbors"></a>

## 隣接2字がアルファベットで隣同士にならないように並べ替える

英小文字列に対し、文字を並べ替えてどの隣接2字の順位差も1でなくできるかを判定し、可能ならその語を求める。

- **API:** `rearrange_without_consecutive_letters(s)`。等しい文字の隣接は可。
- **根拠:** 順位の偶奇ごとに分ける。同一組内は順位差1にならない。両組が非空なら有効な語には必ず安全な異偶奇の境界がある。そのような1対を探し両組の端に置いて連結すればよい。
- **計算量:** $O(N+26^2)$ 時間、$O(N)$ 空間。

<a id="text-midpoint-of-fixed-width-letter-ranks"></a>

## 等長文字列の辞書順位の算術平均に対応する文字列

同じ長さの英小文字列二つに対し、全等長語を辞書順で0から付番したとき、二つの順位の平均を切り捨てた位置の語を求める。

- **API:** `midpoint_alphabet_words(x,y)`。語順は任意。空語二つにも対応する。
- **根拠:** aを0とした26進数として右から加算し、先頭に生じた繰上がりも保持する。左から筆算で2で割れば、桁数が機械整数に収まらない場合も正確。
- **計算量:** $O(N)$ 時間、出力以外 $O(1)$ 空間。

## 使用例

~~~cpp
#include "daily/string/WordSelectionsAndEmbeddings.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(largest_strict_majority_word_subset({"aa","b","bb"}).indices.size()==3);
    assert(alternating_completable_substring_count("0?0")==6);
    assert(sum_embeddings_over_wildcard_fillings("a?","ab","ab")==1);
    assert(most_pair_embeddings_after_changes("aaa",'a','b',1)==2);
    assert(least_word_after_window_reversal_sweep("cba").result=="abc");
    assert(expand_with_letter_inventory("ab","aabb","ab")->supplied_at.size()==2);
    assert(maximum_vowel_pair_quartets({"a","e","pe","pa"}).size()==1);
    assert(count_adjacent_pair_separator_pair("vvovvv")==2);
    assert(!rearrange_without_consecutive_letters("ab"));
    assert(midpoint_alphabet_words("az","bb")=="ba");
}
~~~
