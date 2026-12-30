---
title: 各文字を連続区間にする連結・辞書順構成・両端挿入
documentation_of: ../../daily/string/WordTrainAndFrontier.hpp
---

独立した固定操作です。名前空間は `eez::daily`、添字は0始まり、区間は半開区間です。$N$ は入力長です。

<a id="text-distinct-rhyming-suffix-matching"></a>

## 相異なる非空共通接尾辞を割り当てる文字列の最大ペア数

文字列群の一部の添字を、互いに添字が重ならないペアに分ける。各ペアに両文字列に共通の非空接尾辞を一つ割り当て、ペア間の指定接尾辞も互いに異ならせる。選択する文字列数を最大化する。

- **API:** `most_words_with_distinct_rhymes(words)`。同じ綴りも別添字として扱う。空語は使えない。
- **根拠:** 逆向きトライで深い接尾辞から処理し、各非根節点で残りが2つ以上なら1ペアを作る。そのペアを見送って祖先へ余分な2語を渡しても、各祖先で残数差は2か0で、追加の1ペアを作った時点で差は消える。深いところを先に採って最適。
- **計算量:** 語数 $M$・総長 $T$、バイト集合で $O(T+M)$ 時間、$O(T+1)$ 空間。

<a id="text-single-run-letter-train"></a>

## 文字列のブロック順変更で各文字の出現を連続区間にする構成

入力の文字列を壊さずに全て1回ずつ任意順で連結する。各文字の全出現が一つの連続区間をなす並べ替えを求める。

- **API:** `single_run_word_train(blocks)`。空語片可。結果は0始まりの添字列。
- **根拠:** 語片内のランが同字を再訪すれば不可能。異なる両端を持つ片は始字から終字への有向辺、内部字はその片に独占される。各字の入出辺は高々1個で、閉路は不可能。残る道をたどり各接続点に単文字片を挟めば全条件を満たす。
- **計算量:** 語数 $M$、総長 $T$ として $O(T+256M)$ 時間、$O(T+M+256)$ 空間。

<a id="text-greatest-online-deque-word"></a>

## 一文字ずつ前か後ろに付けて最大語を作る

文字列に対し、左から1文字ずつ取り、それまでの列の先頭か末尾に付けて得られる辞書順最大語を求める。

- **API:** `greatest_front_back_insertion_word(s)`。符号なしバイト順。元の読み順は変えない。
- **根拠:** 固定長の2候補の順序は同じ文字を前・後ろに付けても保たれるので、各段の最大語だけを持つ。その先頭は既出最大文字であり、新文字がそれ以上なら先頭へ、小さければ末尾へ置くのが有利。
- **計算量:** $O(N)$ 時間・空間。

<a id="text-missing-column-alphabet-word"></a>

## 位置別使用文字制約付きの辞書にない辞書順最小文字列

非空の等長語辞書に対し、第i文字に辞書第i列に現れる文字のみを使い、辞書に含まれない辞書順最小の語を求める。

- **API:** `first_missing_column_word(observed)`。空辞書は nullopt。バイト順は符号なし。
- **根拠:** 各列の相異なる既出文字を昇順にし、直積を桁上がり順に1個ずつ生成する。初めて未掲載に当たるまでの成功照合は掲載語数以下なので、直積を作り切る必要はない。
- **計算量:** 辞書サイズ $M$、語長 $L$ で $O((M+1)(L+1)\log(M+2))$ 時間、バイト集合固定で $O((M+1)(L+1))$ 空間。

<a id="text-lex-interval-forbidden-factor-count"></a>

## 辞書順区間から禁止語を含まない列を数える

等長の英小文字列の下限・上限と禁止語に対し、辞書順閉区間内で禁止語が連続出現しない語の個数を求める。

- **API:** `count_pattern_free_lex_interval(low,high,forbidden)`。空の禁止語は全ての語で出現するため0。下限が上限を超えると invalid_argument。
- **根拠:** KMPで末尾と一致する禁止語接頭辞長を状態にし、禁止語が完成する遷移を除く。下限・上限にまだ一致するかを各1ビットで並行管理する。
- **計算量:** 長さ $N$・非空禁止語長 $M$ で $O(26M(N+1))$ 時間、$O(26M)$ 空間。

<a id="text-fixed-length-letter-quota-subsequence"></a>

## 特定文字の最低個数を満たす固定長最小部分列

文字列・抽出長・注目文字と最低個数に対し、注目文字を必要数以上含む固定長部分列の辞書順最小値を求める。

- **API:** `smallest_subsequence_with_quota(s,length,symbol,required)`。符号なしバイト順。required=0 可。
- **根拠:** 小さい文字を見るたび、残り長と注目文字供給が足りる限り大きな末尾を捨てる。非注目文字を積む際は残り必須数の枠を確保する。これら以外の交換不能な末尾を捨てれば完成条件を壊すため、貪欲が辞書順最小。
- **計算量:** $O(N)$ 時間、出力を含め $O(K)$ 空間。

<a id="text-delete-into-distinct-adjacent-pairs"></a>

## 各二文字組を異字にして最多のペアを残す

文字列に対し、位置を削除して偶数長にし、第1・2文字、第3・4文字のように区切った各組が異字となる最長部分列を求める。

- **API:** `longest_unequal_adjacent_pairs(s)`。空列可。異なるペアの境界では同じ文字も許す。
- **根拠:** 最も早い開始文字を残し、それと違う文字を最初に見つけた時点で1組を閉じる。それより早く最初の有効組を閉じることはできず、残りを最長に保てる。最後の未完成1文字は落とす。
- **計算量:** $O(N)$ 時間、出力以外 $O(1)$ 空間。

<a id="text-independent-round-uniform-erasure"></a>

## 重ならない非隣接位置の同時削除による等値化の最小回数

文字列の隣接しない添字を複数選び、その文字を同時に削除する。非空の同値列にする最少操作回数を求める。

- **API:** `min_independent_delete_rounds(s)`。各回後に列は詰まる。同率なら最小の符号なしバイトを選ぶ。
- **根拠:** 残す文字を固定するとその出現は全部残してよい。間の不要ラン長 $g$ は1回で少なくとも $\lfloor g/2\rfloor$ 残り、交互に消せば達成できる。最長ギャップのビット長だけの日数で全ランを並行処理できる。
- **計算量:** 出現文字種数 $A$ で $O(AN+256)$ 時間、$O(256)$ 空間。

<a id="text-sum-all-decimal-plus-placements"></a>

## 桁の隙間に加号を置く全式の値の総和

非空の十進桁列に対し、隙間ごとに加号を入れるか選んで作る全ての式について、値の総和を求める。

- **API:** `sum_all_plus_insertions_exact(s); sum_all_plus_insertions_mod(s,mod=998244353)`。先頭0の項も表記位置で区別する。法は正のuint32。
- **根拠:** 個数 $C$、式値総和 $S$、末項の総和 $L$ を持つ。新桁 $d$ を独立の項にする場合と末項に連結する場合を足すと、新値は $2S+9L+2Cd$、末項は $10L+2Cd$、個数は $2C$。
- **計算量:** 法版は $O(N)$ 時間・$O(1)$ 空間。正確版は定数倍の多倍長演算のみで $O(N^2)$ 桁時間・$O(N)$ 桁空間。

<a id="text-rotated-copy-tape-probe"></a>

## S→S+right_rotate(S,1) の反復による指定位置の文字

非空初期列に対し、現在の列を右に1つ巡回シフトした列を末尾に連結する操作を無限に繰り返す。1始まりの指定位置の文字を求める。

- **API:** `rotated_append_tape_byte(seed,k)`。位置は正の uint64。全展開長を整数に保存しない。
- **根拠:** 2倍区間の後半の第1字は前半末尾、それ以降の第j字は前半の第j−1字へ写る。倍化段を1つずつ戻せば初期語の位置になる。長さが位置より大きくなる直前で停止するため、境界近くでも倍の計算をあふれさせない。
- **計算量:** $O(\log(K+1))$ 時間、$O(1)$ 空間。

## 使用例

~~~cpp
#include "daily/string/WordTrainAndFrontier.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(most_words_with_distinct_rhymes({"CAT","HAT","BAT","SAT"})==4);
    auto train=single_run_word_train({"aa","ab","bc"}); assert(train && train->size()==3);
    assert(greatest_front_back_insertion_word("CAB")=="CAB");
    assert(first_missing_column_word({"ab","ba"})=="aa");
    assert(count_pattern_free_lex_interval("aa","az","b")==25);
    assert(smallest_subsequence_with_quota("leet",3,'e',1)=="eet");
    assert(longest_unequal_adjacent_pairs("aabcc")=="ab");
    assert(min_independent_delete_rounds("abca").rounds==2);
    assert(sum_all_plus_insertions_exact("125")=="176" && sum_all_plus_insertions_mod("125",7)==1);
    assert(rotated_append_tape_byte("abc",4)=='c');
}
~~~
