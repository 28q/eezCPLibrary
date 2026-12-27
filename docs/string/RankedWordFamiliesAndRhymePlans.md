---
title: ラン言語の抽出・語順の選択・押韻の組合せ
documentation_of: ../../daily/string/RankedWordFamiliesAndRhymePlans.hpp
---

独立した固定操作です。名前空間は `eez::daily`、添字は0始まり、区間は半開区間です。$N$ は入力長です。

<a id="text-count-distinct-extractions-with-self-describing-runs"></a>

## 各ランの長さがその値に等しい抽出結果を数える

正整数列から、各同値ランの長さがその値である非空列を抽出する。非連続部分列または連続区間として現れる、異なる値列の個数を求める。

- **API:** `SelfDescribingRunWords::distinct_subsequences(a); distinct_factors(a)`。値は任意の正整数。出現位置だけが違う同じ結果は一度だけ数える。
- **根拠:** 非連続版は各語の最左埋め込みの末尾でのみ数える。新たな v のランを完了するとき、直近v回の最初の位置とその一つ前の出現の間で終わる既存語を足す（前の出現がなければ空語も可）。区間版は開始と終了のランだけ切ってよいので、各開始ランの最大トークン長を逆算する。この長さで切った接尾辞を整列し、直前とのLCPを差し引く。
- **計算量:** 非連続版 $O(N)$ 時間・空間。ラン数を $R$ として区間版 $O(N+R\log R)$ 時間、別途 SuffixIndex の構築領域。

<a id="text-unrank-bounded-width-positive-binary-words"></a>

## 長さ上限付き二進表記の辞書順から語を選ぶ

先頭ゼロを持たない幅 $N$ 以下の全ての正の二進表記を辞書順に並べる。二進表記で指定した第 $X$ 語を求める。

- **API:** `kth_bounded_width_binary_word(width,rank)`。順位は1始まり、先頭1の非空二進語。百万桁も機械整数に変換しない。
- **根拠:** 接頭辞木の先行順で節点を選ぶ。下にh桁残るとき、右部分木は順位 $2^h+1$ から始まる。右選択は上位1ビット除去、左は順位を1減らす。借りで0が1に変わる総回数は、当初の0と以後1を0にした回数に抑えられる。
- **計算量:** $O(N)$ 時間・空間（範囲外入力の検査は順位文字数に比例）。

<a id="text-longest-palindrome-subsequence-after-budgeted-reletters"></a>

## 文字の置換予算で作れる最長回文部分列を求める

文字列の高々 $K$ 箇所を任意の一字に変えられる。編集後に取り出せる最長の回文部分列長を求める。

- **API:** `longest_palindromic_subsequence_after_replacements(s,edits)`。同字対の費用0、異字対は1。元列全体を回文にする必要はない。
- **根拠:** 両端の一方を捨てるか、二端を対にして不一致費用を払う。内部の必要予算と部分列長だけを持つ区間DPを、左端ごとに二行で更新する。
- **計算量:** $K'=\min(K,\lfloor N/2\rfloor)$ として $O(N^2(K'+1))$ 時間、$O(N(K'+1))$ 空間。

<a id="text-count-fixed-meter-lines-with-rhyme-classes"></a>

## 音節長と脚韻の指定に従う詩の個数を求める

各語の音節長と韻クラス、各行の合計音節長、行ごとの韻記号を与える。同じ記号の行は同じクラスの語で終わるように、語を繰り返し選ぶ詩の個数を求める。

- **API:** `count_rhyme_class_poems(words,syllables,scheme)`。同じ属性の異なる語は別候補。各語と行の音節数は正。異なる記号同士は同じ韻でも可。
- **根拠:** 音節長ごとの語列数に最終語を足して韻クラス別の行数を得る。m行を持つ韻記号の選択数は各クラスの行数のm乗の和。異なる記号は独立なので積を取る。
- **計算量:** 語数 $W$、行長 $K$、行数 $M$、異なる韻記号 $D$、クラス $C$ として $O(WK+W\log W+M\log(D+1)+DC\log(M+1))$ 時間、$O(K+C+D)$ 空間。

<a id="text-reduce-three-symbol-fission-factors"></a>

## 等字対の消去と他二字への分裂で一字にできるか調べる

三種類の文字からなる語に対して、隣接等字を消すか、一文字を残り二文字（任意順）に分裂できる。指定区間を一字にできる場合、その文字を求める。

- **API:** `ThreeLetterFissionIndex(s,alphabet); single(l,r)`。アルファベットは異なる3字。既定COW。空区間は一字にできない。
- **根拠:** 文字を1,2,3に対応させたXORは両操作で不変。隣り合う異字xyはxをzyに分裂してyyを消せば残りの字zにできる。等字対も消せるので0または1字まで必ず縮められ、不変値が唯一の答えを決める。
- **計算量:** 構築 $O(N)$ 時間・空間、各区間 $O(1)$ 時間。

<a id="text-trim-and-reletter-exposed-endpoints"></a>

## 両端削除と露出文字の変更だけで目標語にする

元語の先頭か末尾を一字削除するか、その位置を任意の一字に書き換える。目標と一致する最少手数と保存した区間を求める。

- **API:** `cheapest_end_trims_and_replacements(s,t)`。空目標を許す。長さ1なら左右で同じ一字を二重に数えない。
- **根拠:** 最後に残す文字は必ず長さが目標と同じ一つの区間。その内側は操作時にも端にならず変更不能。目標の内部が一致する全位置をKMPで列挙し、固定削除数と両端の異字数を最小化する。
- **計算量:** $O(N+M)$ 時間・空間（Mは目標長）。

<a id="text-shortest-aligned-block-separating-labeled-words"></a>

## 二群の語を必ず区別する最短の共通列区間を求める

等幅の語を二群に分けて与える。同じ列区間を全語から切り出したとき、二群の部分語集合が交わらない最短区間を求める。

- **API:** `shortest_separating_aligned_block(a,b)`。両群は非空。表の全行は等長。乱択ハッシュは使わない。
- **根拠:** 各開始列で全行の接尾辞を順位順に整列する。異群間の最大LCPは、隣接して群が切り替わる位置のいずれかで達成される。行末で打ち切った最大LCPより一字長ければ十分かつ必要。
- **計算量:** 行数R、幅W、総文字数Lで $O(L\log L+WR\log R)$ 時間、別途 SuffixIndex の構築領域。

<a id="text-possible-dictionary-first-under-an-alphabet-order"></a>

## 文字順を選んで辞書の先頭にできる全ての語を求める

語のリストに対して、アルファベットの順序を自由に選んだとき辞書順最小になりうる語の元添字を列挙する。

- **API:** `possible_first_words_by_alphabet(words)`。英小文字。重複入力は最小で同順位になれる元添字を全て返す。
- **根拠:** 候補の経路をトライ木でたどる。他語が真の接頭辞なら失格。同じ接頭辞の別の次字より候補の次字が小さいという制約を集める。これらが無閉路ならトポロジカル順で全比較を同時に実現できる。
- **計算量:** 総文字数L、語数W、文字種類上限 $A=26$ として $O(AL+A^2W)$ 時間、$O(AL+W)$ 空間。

<a id="text-choose-cyclic-alphabet-for-fewest-passes"></a>

## 語を順に打つアルファベット周回の最少回数と順序を求める

文字の巡回順を一度自由に選び、その並びを繰り返した語から入力を部分列として読む。必要な最少周回数と一つの最適順を求める。

- **API:** `minimum_passes_over_a_chosen_alphabet(s)`。異なるバイトは20種類以下。空語なら0周。
- **根拠:** 隣接する入力文字が選んだ順で非増加なら新しい周回が必要。順位末尾に文字cを追加すると、cから既配置文字（c自身含む）への遷移数だけ費用が増す。左右半分の部分集合和を使い遷移費を定数時間で評価する。
- **計算量:** 種類数Kで $O(N+K2^K)$ 時間、$O(2^K+K2^{\lceil K/2\rceil})$ 空間。

<a id="text-possible-rank-intervals-of-distinct-anagrams"></a>

## 元の語が全て異なる条件で各アナグラムの順位範囲を求める

複数の語の各内部を並べ替え、結果が相異なるようにする。ソートしたリスト上で各項目が取りうる最小順位と最大順位を求める。

- **API:** `possible_unique_anagram_list_ranks(words)`。他の語と同じ文字袋を持つ場合も処理する。出力は上下界であり同時達成の保証はない。
- **根拠:** 同じ文字袋のg項目は異なるg順列が必要。ある語の最小順位は自身を昇順に、他の各袋には最大側の相異なるg順列を割り当てたときが最良。自身の袋の残りは全て自身より大きくできる。最大側も左右対称で、二つの整列済み多重集合に対する境界探索で全順位を出す。
- **計算量:** 語数N・最大長Lとして $O(N(L+1)(\log N+\log(L+1)))$ 時間、$O(N(L+1))$ 空間。

## 使用例

~~~cpp
#include "daily/string/RankedWordFamiliesAndRhymePlans.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(kth_bounded_width_binary_word(3,"101")=="11");
    assert(cheapest_end_trims_and_replacements("MOMMOM","MOO")->cost==4);
    assert(ThreeLetterFissionIndex("COW").single(1,3)=='C');
    auto p=minimum_passes_over_a_chosen_alphabet("mildredree");
    assert(p.passes==3);
    std::vector<int> a{2,1,2,1,1,2,7,2};
    assert(SelfDescribingRunWords::distinct_subsequences(a)==5);
}
~~~
