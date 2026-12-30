---
title: 連結・部分列の配置・固定長区間被覆
documentation_of: ../../daily/string/WordSplicesAndWindowCovers.hpp
---

独立した固定操作です。名前空間は `eez::daily`、添字は0始まり、区間は半開区間です。$N$ は入力長です。

<a id="text-gap-multiplication-longest-runs"></a>

## 全文字間と両端への一斉文字列挿入後の最長同字連続長

語の列に対し、空語から始め、各段で現在の全ての文字の間と両端へ次の語を挿入した結果の、各文字の最長連続長を求める。

- **API:** `run_profile_after_gap_insertions(layers)`。展開不要。最終ランがuint64を超えると例外。途中だけの超過は後で切れれば許容。
- **根拠:** 挿入語が非単色なら、挿入語内のラン、または元の1文字を挟む両隣の接尾・接頭ランしかない。長さ $m$ の単色挿入語と同じ文字の元ラン長 $g$ だけは $g(m+1)+m$ に伸びる。この式を文字ごとに更新する。
- **計算量:** 段数 $B$、入力総長 $T$ に対し $O(T+26B)$ 時間、$O(26)$ 空間。

<a id="text-split-two-erased-subsequences-to-target"></a>

## 取り除いた部分列を2回分つないで目標を作れるか求める

元語から部分列を選んで除き、取り出した順に右へ連結する。高々2回の取り出しで目標語を作れるか求める。

- **API:** `split_for_two_extracted_subsequences(s,t)`。未使用位置を残してよい。片側を空にできる。
- **根拠:** 目標を前後2語に切り、元語を左から読む。前半に割り当てた長さを固定したとき、後半に割り当てた長さの最大値だけを保持できる。より先へ進んだ後半は、少なく進んだ解の残りの割当から十分な接尾辞だけ採れば追随できる。各元位置は不使用・前・後の一つ。
- **計算量:** 元長 $N$、目標長 $M>0$ で $O(NM^2)$ 時間、$O(M)$ 空間。空目標は切れ目0。

<a id="text-irreducible-anagram-interval-witness"></a>

## 真の非空接頭辞の文字多重集合が元と一致しない並べ替え

固定文字列の指定区間に対し、元と文字多重集合が同じで、真の非空接頭辞では一度も文字多重集合が元と一致しない並べ替えを求める。

- **API:** `IrreducibleAnagramIndex(s); swaps(l,r)`。単独語の構成は anagram_without_equal_proper_prefix_bags(s)。返す位置は元語の絶対添字。
- **根拠:** 両端が異なれば両端交換で足りる。両端同字Aで間に異なるB,Cがこの順にあれば、部分列A,B,C,AをC,A,A,Bにすれば全中間で袋が異なる。二種類以下かつ両端Aなら、Aの累積個数差は最初で正・最後の直前で負になる必要があり、途中で0を通る。各開始位置で2種目・3種目の初出を前計算する。
- **計算量:** 構築 $O(N)$ 時間・空間。区間照会 $O(1)$ 時間・空間。

<a id="text-minimum-two-endpoint-digit-agreements"></a>

## 上下限との同一桁数の和を最小にする区間内表記を求める

等幅の十進表記 $L\le R$ に対し、$L\le X\le R$ で、XとLの同一桁数およびXとRの同一桁数の合計を最小化する。

- **API:** `minimize_endpoint_digit_agreement(l,r)`。固定幅なので先頭0も桁に数える。
- **根拠:** 上下限の各接頭辞とまだ等しいかを状態にし、許容桁ごとに両端との一致分を足す。後ろから最小費用を求め、同点では小さい桁を採って復元する。
- **計算量:** $O(40N)$ 時間、$O(N)$ 空間。

<a id="text-longest-common-adjacent-modulo-digit-merge"></a>

## 隣接2桁を和 mod 10 で縮約して一致させる最大長

二つの十進語に対し、各語で隣接2桁を和の下1桁にまとめる操作を繰り返したとき、一致可能な最大長を求める。

- **API:** `longest_equal_decimal_merge_result(a,b)`。非空語の長さは0にできない。空語同士のみ答え0。
- **根拠:** 各結果桁は1個以上の連続桁の和を10で割った余り。末尾の総和が一致すれば、内部の切れ目では両語の累積和の余りが一致することが必要十分。内部剰余列のLCS長に1を足す。LCS行の隣接差をビット列にし、各行で各レベル間の最初の一致位置を一括更新する。
- **計算量:** $N\ge M$ として $O(N+M+N\lceil M/64\rceil)$ 時間、累積列込み $O(N+M)$ 空間。

<a id="text-minimax-inventory-distribution-into-words"></a>

## 全文字の K 個の非空文字列への分配で辞書順最大値を最小化

文字袋と個数 $K$ に対し、全ての文字を $K$ 個の非空語に配って各語を並べ替え、その中の辞書順最大語を可能な限り小さくする。

- **API:** `minimize_largest_distributed_word(s,k)`。空入力を0語へ配る場合も許す。
- **根拠:** 昇順の最初の $K$ 字を各語の先頭に配る。これらが異なるなら残りは最小で始まる語へ渡す。先頭が全て同じで残りが単色なら均等分配する。残りが多色なら昇順の残りを1語へ集める。残りの最小字を分散すると、その字以外を持つ語の先頭連長が短くなるか、より大きい字で始まる尾部ができるため改善しない。
- **計算量:** $O(N\log N)$ 時間、出力込み $O(N+K)$ 空間。

<a id="text-split-decimal-into-bounded-pieces"></a>

## 十進語を指定数値範囲の整数表記に分ける方法を数える

十進語と上下限の十進表記に対し、各片に先頭0がなく数値が閉区間内である連続分割の個数を求める。

- **API:** `decimal_bounded_piece_partitions(s,low,high,mod)`。0の1桁だけは有効。上下限は正規表記、法は正のuint32。空語の分割は1通り。
- **根拠:** 非零桁から始める片の許される長さは連続範囲になる。端の同じ桁数だけは境界表記との比較が要るが、Z配列が最初の相違桁を与える。各接尾辞の分割数の累積和から範囲内の答えを取り出す。
- **計算量:** 両境界の総桁数 $B$ として $O(N+B)$ 時間・空間。

<a id="text-least-sorted-bag-hitting-each-window"></a>

## 全固定長区間を1点以上選ぶ選択文字の昇順辞書順最小列

文字列と幅 $m$ に対し、全ての長さ $m$ 区間から少なくとも1位置が選ばれるようにし、選んだ文字を昇順にした語を辞書順で最小化する。

- **API:** `least_sorted_window_hitting_bag(s,m)`。幅は正。窓がなければ空選択。
- **根拠:** 全窓で少なくとも1字取れる最小の文字上限を決める。それ未満の文字は全採用すべきで、必須の上限文字より前へ挿入できる。残りの窓が初めて未被覆になるたび、その窓の最も右の上限文字を採ると以後を最も遠くまで覆い、必要個数が最少となる。
- **計算量:** バイト文字で $O(N\log 256+256)$ 時間、$O(N+256)$ 空間。

<a id="text-disjoint-alternating-template-fill-cost"></a>

## 固定幅の交互語を最多配置し必要な穴埋め数を最少にする

a・b・疑問符の語に対し、aで始まる長さ $m$ の交互語を互いに重ならない位置へ最多配置し、使用する疑問符の個数を最小化する。

- **API:** `maximum_alternating_word_packing(s,m)`。選んだ窓以外の穴は埋めなくてよい。
- **根拠:** 交互開始位相2種の最後の矛盾位置を保持すれば各右端で配置可能か判定できる。右端を使わない前の最良状態と、使って幅だけさかのぼった最良状態を、配置数優先・修復数次点で比べる。
- **計算量:** $O(N)$ 時間・空間。

<a id="text-balance-ternary-by-inserting-third-between-neighbors"></a>

## 異なる隣接2字の間に残る1字を挿入して3種類を等数にする

三文字語に対し、異なる隣接二文字に挟まれた隙間へ第三の文字を挿入する操作で、三種類の個数を等しくする。

- **API:** `equalize_by_insert_missing_third(s,alphabet)`。各位置はその時の語の0始まり挿入位置。最少手数は主張しない。
- **根拠:** 最少個数の文字Z、他の2字X,Yを取り、XYの隙間を選ぶ（なければ異色の隙間へ1字挿入して作る）。XY→XZXYならX,Zを、XY→XYZYならY,Zを1個ずつ増やしつつXYを維持できる。それぞれ現在の個数差 $c_Y-c_Z,c_X-c_Z$ 回繰り返せば等数。初手不要なら追加数は $2N-6c_Z$、必要なら元からZがあり $2N+3-6c_Z\le2N$。
- **計算量:** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/string/WordSplicesAndWindowCovers.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(run_profile_after_gap_insertions({"a","b","a"})[0]==3);
    assert(split_for_two_extracted_subsequences("ababcd","abcba").has_value());
    assert(IrreducibleAnagramIndex("abca").swaps(0,4)->size()==2);
    assert(minimize_endpoint_digit_agreement("199","201").cost==2);
    assert(longest_equal_decimal_merge_result("5147","44441")==2);
    assert(minimize_largest_distributed_word("baacb",2)->maximum=="abbc");
    assert(decimal_bounded_piece_partitions("135","1","15")==2);
    assert(least_sorted_window_hitting_bag("cbabc",3).sorted_word=="a");
    assert(maximum_alternating_word_packing("bb?a?",1).writes==2);
    assert(equalize_by_insert_missing_third("LI")->writes.size()<=4);
}
~~~
