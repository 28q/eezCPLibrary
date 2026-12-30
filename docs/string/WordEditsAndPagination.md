---
title: 文字列の隣接削除・部分列・分割と整形
documentation_of: ../../daily/string/WordEditsAndPagination.hpp
---

各操作は独立した固定規則です。名前空間は `eez::daily`。特記のない $N,M$ は入力のバイト長です。

<a id="text-opposite-pair-reward"></a>

## 隣接部分 ab・ba の削除による最大重み和

バイト列と相異なる2文字、向き別の非負報酬に対し、隣接する指定対を消して得る最大報酬を求める。

- **API:** `opposite_pair_erase_gain(s,a,b,ab,ba)`。報酬は uint64_t。2文字が等しければ invalid_argument、真の和が表現できなければ overflow_error。
- **根拠:** 他の文字は障壁になる。各ブロックの総ペア数は両文字数の小さい方。高得点の向きだけを左から貪欲に対応させれば、その順序で作れる互いに素な対の最大数を達成する。余りは低得点の向きで回収できる。
- **計算量:** $O(N)$ 時間、$O(1)$ 空間。

<a id="text-one-mismatch-index-witness"></a>

## 1文字まで違ってよい部分列の辞書順最小添字

元列と目標列に対し、選んだ部分列と目標の不一致が高々1か所になる辞書順最小の添字列を求める。

- **API:** `one_mismatch_subsequence_indices(s,t)`。戻り値は optional。空の目標には空の添字列を返す。最小化するのは綴りではなく添字列。
- **根拠:** 目標の各接尾辞を完全一致で置ける最も右の開始位置を逆走査で求める。左から、一致する位置は即採用し、不一致は残りを右側に完全一致で置ける場合にだけ採用する。最初の可能な位置を採っても後続の候補は減らない。
- **計算量:** $O(N+M)$ 時間、$O(M)$ 空間。

<a id="text-numbered-message-split"></a>

## 各区間末尾に番号を付加する長さ制限付き最小分割数

文字列と最大バイト長が与えられる。各分割区間の末尾にその1始まり番号 i と総区間数 k からなる `<i/k>` を付加し、合計長が上限以内になる最少個数の分割を求める。

- **API:** `split_numbered_message(s,width)`。番号形式は <i/k>。各通の本文は非空、最後以外は幅ちょうど。空入力は0通。UTF-8もバイト単位で扱う。
- **根拠:** 総数を小さい順に試す。総数の桁数が一定なら旧通の容量は変わらず、末尾の1通だけ加算する。桁上がりのときだけ既存通を数え直す。容量は桁境界で下がりうるため全域の二分探索は使わない。
- **計算量:** $O(N\log(N+2))$ 時間、出力以外は $O(\log(N+2))$ 空間。

<a id="text-distinct-factor-cut"></a>

## 互いに異なる非空部分文字列への最大分割数

1本のバイト列に対し、互いに異なる非空の連続片へ分けられる最大個数と、その分割を求める。

- **API:** `distinct_factor_partition(s,max_length=22)`。返すのは各区間の排他的右端。空入力は空の列。長さ上限を超えると length_error、不可能とは区別する。
- **根拠:** 次の切断点を全探索し、既に使った内容を再使用しない。現在の片数と残りの文字数を足しても既知解以下なら、その枝は最適値を改善しない。
- **計算量:** $O(N^2 2^N)$ 時間、$O(N)$ 補助空間。

<a id="text-bounded-decimal-cut-count"></a>

## 整数上限以下の正整数に十進数字列を分割する方法数

数字列と整数上限に対し、先頭ゼロなしの正整数だけに分割する方法数を指定法で求める。

- **API:** `bounded_decimal_partitions(s,bound,mod=1000000007)`。bound は uint64_t、法は正の uint64_t。空入力は空分割1通り、法1なら0。数字以外や法0は invalid_argument。
- **根拠:** 各区切りから次の数を1桁ずつ伸ばし、上限以内の終端へ分割数を加える。0で始まる区間は作らない。積を計算する前に上限を調べ、法が最大値の場合も加算のオーバーフローを避ける。
- **計算量:** $O(ND)$ 時間、$O(N)$ 空間。$D$ は上限の十進桁数。

<a id="text-greedy-text-justification"></a>

## 単語を最長行に詰めて両端揃えする

語列と行幅に対し、各行に最大個数の語を詰め、余った空白を均等に配した表示行を求める。

- **API:** `justify_packed_words(words,width)`。語は空でなくASCII空白を含まず、指定バイト幅以内とする。条件外は invalid_argument。最終行や単語1個の行は左寄せ。
- **根拠:** 各行の終端は1空白ずつ仮置きして入る最後の語で決まる。複数語の非最終行では残りを隙間数で割り、余りを左から1個ずつ配る。二乗ペナルティを最適化する折返しとは別の規則。
- **計算量:** $O(N+L)$ 時間、出力を含め $O(L)$ 空間。$N$ は全入力バイト数、$L$ は出力バイト数。

<a id="text-one-stack-print-minimum"></a>

## 単一スタックによる全要素出力の辞書順最小列

入力列の先頭をスタックへ追加するか、スタックの末尾から1要素を出力する。全要素を出力する操作列のうち、出力が辞書順最小のものを求める。

- **API:** `lexicographic_stack_print(s)`。符号なしバイト順で比較する。同じ記号を区別する必要はない。
- **根拠:** 未読部分の最小文字を後方走査で用意。頂上がその最小値以下なら今出して損をせず、頂上の方が大きければ未読最小文字を先に出す方が厳密に小さい。
- **計算量:** $O(N)$ 時間・空間。

<a id="text-parallel-cyclic-promotion-embedding"></a>

## 選択した英小文字を一段進めて目標部分列を含む可否

2本の英小文字列に対し、元列の選んだ位置を同時に1文字進めた後で目標を部分列にできるか求める。

- **API:** `cyclic_promotion_subsequence(s,t)`。z の次は a。任意個の位置をそれぞれ高々1段だけ進める。結果の indices は0始まり、promoted はその部分列。英小文字以外は invalid_argument。
- **根拠:** 位置ごとに元の文字またはその次が使え、どの位置を進めても他には影響しない。次の目標文字に適合する最初の位置を選ぶことで残りに最大の接尾辞を残す。
- **計算量:** $O(N+M)$ 時間、出力以外は $O(1)$ 空間。

## 使用例

~~~cpp
#include "daily/string/WordEditsAndPagination.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(opposite_pair_erase_gain("abba",'a','b',5,2)==7);
    assert(one_mismatch_subsequence_indices("cbad","bd")->front()==0);
    assert(split_numbered_message("abcdef",8)->at(1)=="def<2/2>");
    assert(distinct_factor_partition("aaaa").size()==2);
    assert(bounded_decimal_partitions("121",12)==2);
    std::vector<std::string> w{"ab","c","d"};
    assert(justify_packed_words(w,4).front()=="ab c");
    assert(lexicographic_stack_print("cba")=="abc");
    auto plan=cyclic_promotion_subsequence("zc","ad");
    assert(plan && plan->promoted.size()==2);
}
~~~
