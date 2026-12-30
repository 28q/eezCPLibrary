---
title: 文字列の連結・周期反復・切断と復元
documentation_of: ../../daily/string/WordSplicesAndFactors.hpp
---

独立した固定操作です。名前空間は `eez::daily`、添字は0始まり、区間は半開区間です。$N$ は入力長です。

<a id="text-undo-reverse-word-insertion"></a>

## 逆語を一度挿入した列から原語を復元

ある語の切れ目に語全体の逆順を挿入してできたバイト列に対し、元の語と挿入位置を1組求める。

- **API:** `undo_reverse_word_insert(s)`。奇数長なら不可能。空入力には空語と位置0。
- **根拠:** 半分を $P$、後半の逆順を $U$ とする。切れ目 $i$ が成立する条件は $P$ が $U$ の末尾 $i$ 文字と残る先頭部分の連結になること。$U+U$ の中で KMP により $P$ を探す。
- **計算量:** $O(N)$ 時間・空間。

<a id="text-wildcard-ends-splice-cuts"></a>

## 元列の接頭辞と接尾辞を連結して目標ワイルドカード列に一致する切断位置

2本のバイト列に対し、元列の先頭と末尾を目標長へつなぎ、両側のワイルドカードを埋めて一致できる全ての境界を求める。

- **API:** `wildcard_end_splice_cuts(s,t,wild='?')`。先頭から i 文字、末尾から M-i 文字を使う。元列が短ければ空。
- **根拠:** 先頭からの最長適合長と末尾からの最長適合長は独立。両条件を同時に満たす切れ目は1区間なので全境界を列挙できる。
- **計算量:** $O(M+K)$ 時間、出力以外 $O(1)$ 空間。$M$ は目標長、$K$ は解数。

<a id="text-ordered-joins-embed-target"></a>

## 連結すると目標文字列を部分列に含む順序付き2添字の個数

語のリストと目標語に対し、選んだ2語を順に連結すると目標を部分列として含む添字対の個数を求める。

- **API:** `ordered_join_subsequence_pairs(words,target)`。同じ添字を2回選択可。語の重複も別添字。uint64_t 超過は overflow_error。
- **根拠:** 一語ごとに目標の先頭と末尾をそれぞれ最大何文字まで部分列にできるか求める。2語の対応する値の和が目標長以上なら接合可能。末尾長の累積度数で対を数える。
- **計算量:** 全入力語長 $L$、語数 $D$、目標長 $M$ で $O(L+D+M)$ 時間、$O(M)$ 空間。

<a id="text-insert-distinct-superwords"></a>

## 指定個数の文字挿入で得られる相異なる文字列数

固定アルファベット上の1語に対し、指定個数の文字を任意位置に挿入して得られる異なる語の個数を求める。

- **API:** `distinct_insertion_superwords(n,k,alphabet)`。語の内容によらず長さ n のみを渡す。正の文字種数と n+k が法未満であることが必要。範囲外は例外。
- **根拠:** 目標を左から貪欲に照合し、最後の必要文字の前で失敗した比較の個数を $i$ とする。成功 n 回の最後を固定すると失敗位置は二項係数で数えられ、失敗は各 $A-1$ 通り、残る自由位置は各 $A$ 通り。末尾までの $i=0,\dots,k$ を足す。
- **計算量:** $O(K+1)$ 時間・空間（$K$ は追加文字数）。

<a id="text-erase-matched-parenthetical-blocks"></a>

## 対応する括弧で囲まれた本文を全て除去

不整合も許す括弧混じりのバイト列に対し、対応する括弧とその内側を削除して残った本文を求める。

- **API:** `erase_matched_parenthetical_blocks(s)`。括弧は丸括弧のみ。対応しない開き括弧や閉じ括弧は通常の文字として残す。
- **根拠:** 開き括弧を置いた出力長をスタックに記録。対応する閉じ括弧でその長さへ切り詰めれば、入れ子も既に処理済みで各文字は高々1回消える。
- **計算量:** $O(N)$ 時間・空間。

<a id="text-periodic-word-consecutive-copies"></a>

## 周期無限文字列の指定文字列の連続反復回数最大化

非空の周期語と非空の指定語に対し、周期語を無限反復した列のある位置から指定語を連続何個読めるかの最大とその開始位置を求める。

- **API:** `longest_periodic_word_run(period,pattern)`。結果は unbounded, copies, start。無限なら copies は未使用。空語は invalid_argument。
- **根拠:** KMPで全ての開始位相の単語一致を検出。次の位相は語長だけ進めた時計の置換でサイクルに分かれる。全点一致サイクルなら無限、それ以外は不一致点の直後から各サイクルを一周し最長連続一致を求める。
- **計算量:** 周期長 $P$、語長 $M$ で $O(P+M)$ 時間・空間。

<a id="text-mirrored-chunk-partition"></a>

## 対称位置の部分文字列が等しい最大分割数

バイト列に対し、対称位置の断片が同一となる非空連続片への分割のうち、最大片数のものを求める。

- **API:** `mirrored_chunk_partition(s)`。中央の1片は任意の文字列。各片自体が回文である必要はない。
- **根拠:** 両端で等しい非重複の最短片を切る。その最短境界は無境界語であり、より長い等しい両端片の内部でも先頭と末尾に非重複で現れる。従って長い両端片を細分でき、最適分割では最短片を採れる。残りで繰り返す。
- **計算量:** 厳密なバイト比較で $O(N^2)$ 時間、$O(N)$ 空間。

<a id="text-unique-bytes-per-factor"></a>

## 各区間内の文字がすべて相異なる最小分割数

バイト列に対し、どの片の内部にも同じ文字が2回現れないよう、連続部分文字列へ最少個数で分ける。

- **API:** `unique_bytes_per_factor(s)`。異なる片同士は同一文字列でもよい。空列の結果は空。
- **根拠:** 各片を最初の重複直前まで伸ばす。どの実現可能解もそれより右では最初に切れず、最長の先頭片を使っても残りの分割片数は増えない。
- **計算量:** $O(N)$ 時間、出力以外 $O(1)$ 空間（バイト集合固定）。

<a id="text-bounded-binary-value-subsequence"></a>

## 二進数として値上限以下の最長部分列

二進列と値の上限に対し、二進整数として上限以下になる最長部分列の位置を求める。

- **API:** `bounded_binary_subsequence(s,bound)`。先頭ゼロ可、空部分列の数値は0。bound は uint64_t。非二進列は invalid_argument。
- **根拠:** 全ての0を残す最適解が存在する。抜けた0より前で最後に選んだ1をその0と交換でき、前に1がなければ先頭ゼロとして追加できる。選ぶ1の個数が固定なら最も右にあるものから採用するのが値を最小にする。右から値を追跡し、上限内の1のみ採る。
- **計算量:** $O(N)$ 時間、出力以外 $O(1)$ 空間。

<a id="text-decibinary-digit-layers"></a>

## 0と1だけの十進数の和で最少項分解

非負の十進文字列に対し、十進表記が0と1だけの正整数の和として表す最少個数の分解を求める。

- **API:** `decibinary_layers(s)`。先頭の余分な0を許す。値0は空の和。空列や数字以外は invalid_argument。
- **根拠:** 最大桁 d 個の層を用意し、値が j 以上の桁を層 j に置けば成立する。d 未満は9個未満なのでどの桁も繰り上がらず最大桁を実現できない。
- **計算量:** 出力長 $L$、最大桁 $D\le9$ として $O(ND+N)$ 時間、出力以外 $O(D+1)$ 空間。

<a id="text-parenthesized-name-allocation"></a>

## 衝突を避ける最小番号接尾辞で名前を割り当てる

名前の要求列に対し、既使用なら最小の正整数を括弧付きで末尾に加え、各時点で一意になる実際の名前を求める。

- **API:** `unique_suffix_names(requests)`。元の名前自体が末尾に (1) 等を持つ場合も文字通り扱い、再帰的に解釈しない。
- **根拠:** 基底名ごとに最後に試した番号の次を保存する。試行した候補は二度と試さず、異なる基底・番号で生じる標準末尾付き候補は相異なるため、総試行回数は要求数に線形。
- **計算量:** 生成・参照した名前候補の総バイト長を $B$、要求数を $Q$ として期待 $O(B+Q)$ 時間、保持する名前の総バイト数と $Q$ に線形の空間。

<a id="text-bounded-letter-rank-steps"></a>

## 隣接選択文字のアルファベット順位差に上限がある最長部分列

英小文字列と差の上限に対し、隣り合う採用文字のアルファベット順位差が常に上限以下の最長部分列を構成する。

- **API:** `bounded_letter_steps(s,limit)`。a と z は隣接しない。空入力可、英小文字以外は invalid_argument。
- **根拠:** 終端文字ごとの最長値を持ち、許容範囲内の終端に今の文字を付けて更新。更新元の位置を保存すれば最適列を戻せる。
- **計算量:** アルファベットの大きさ $A=26$ として $O(AN)$ 時間、$O(N+A)$ 空間。

## 使用例

~~~cpp
#include "daily/string/WordSplicesAndFactors.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto w=undo_reverse_word_insert("abba"); assert(w && w->word.size()==2);
    assert(wildcard_end_splice_cuts("aXYZb","a?b")==std::vector<std::size_t>({1,2}));
    std::vector<std::string> words{"a","b","ab"}; assert(ordered_join_subsequence_pairs(words,"ab")==6);
    assert(distinct_insertion_superwords(1,1,2)==3);
    assert(erase_matched_parenthetical_blocks("a(x(y))b(")=="ab(");
    assert(longest_periodic_word_run("abb","ab").copies==1);
    assert(mirrored_chunk_partition("abXab").size()==3);
    assert(unique_bytes_per_factor("aaaa").size()==4);
    assert(bounded_binary_subsequence("1001010",5).size()==5);
    assert(decibinary_layers("32").size()==3);
    std::vector<std::string> req{"x","x(1)","x"}; assert(unique_suffix_names(req).back()=="x(2)");
    assert(bounded_letter_steps("acfgbd",2).size()==4);
}
~~~
