---
title: 対称文字列行列・連鎖削除・文字列の構成
documentation_of: ../../daily/string/WordAssemblyPuzzles.hpp
---

各節は独立した固定操作。$N=\lvert P\rvert, M=\lvert Q\rvert$。関数は名前空間 `eez::daily` にある。

<a id="assemble-symmetric-word-square"></a>

## 辞書語を行に置いて対称な語方陣を作る

長さ N の辞書語を N 行選び、行 i と列 i が同じになる方陣を1つ求める。同じ語を複数行で再使用できる。

- **API:** `dictionary_word_square(N,words,visits=100000)`。WordSquareResult の rows は元の語ID。status は found/impossible/limit。幅不一致は invalid_argument。
- **根拠:** 次行の既に決まった接頭辞は過去の行の該当列から一意。合わない語を直ちに枝刈りし、残りを明示スタックで尽くす。上限打ち切りを不可能とはしない。
- **計算量:** 検査した候補数 V に対し時間 $O(VN+T)$、探索領域 $O(N)$。最悪候補数は指数的。

<a id="finite-hand-zuma-insertion"></a>

## 文字の個数上限付き挿入と同字3連以上の連鎖削除による最小全削除回数

安定な文字列に、与えられた多重集合から文字を1個挿入する。3個以上連続した同じ文字を削除し、安定するまで繰り返す。空列にする最小挿入回数と手順を求める。

- **API:** `zuma_hand_clear(board,hand,states=100000)`。ZumaHandResult の moves は現在盤面の挿入位置と文字。status は found/impossible/limit。初期盤面に消去可能ランがある入力は invalid_argument。
- **根拠:** 安定盤面と残り手札の多重集合を組にした幅優先探索。同じ手札文字、同じラン内の同値な挿入位置だけをまとめる。初回の空盤面が最短。
- **計算量:** 状態空間は指数的。状態上限 S、初期盤面長と手札長の和 L に対して保守的に $O(SL^4\log(S+2))$ 時間、$O(SL)$ 領域。

<a id="fuse-boundary-on-word-attachment"></a>

## 両端への文字列連結と等しい境界文字の縮約による最小長

入力順を保って各語を左端か右端に付ける。結合部の2文字が等しければ1文字にする。最終長を最小化する。

- **API:** `boundary_fusion_length(words)`。空でない英小文字の語を使う。空リストは0。空語や非小文字は invalid_argument。
- **根拠:** 次の費用と新しい両端は現在の両端文字だけで決まる。両端の組ごとに最短長を持ち、右・左の追加を試す。
- **計算量:** 語数 T、総長 L、文字種 A=26。時間 $O(L+TA^2)$、領域 $O(A^2)$。

<a id="recover-word-counts-by-exclusive-letter"></a>

## 合成文字列の文字多重集合から辞書文字列ごとの個数を復元

辞書内の文字列をいくつか連結した文字の多重集合が与えられる。残存候補中の1文字列にだけ含まれる文字を順に利用し、各辞書文字列の使用個数を復元する。

- **API:** `recover_pivot_word_bag(shuffled,words)`。WordBagStatus は recovered/impossible/undetermined。空語を含む辞書は invalid_argument。未決は解ありとも解なしとも主張しない。
- **根拠:** 固有文字の残数はその語の出現数と1語中の文字数の積である。割り切れなければ矛盾、割り切れれば他の全文字からも引く。残数0の文字を含む語は0個に決まる。正の残数が未解決なら未決を返す。
- **計算量:** 語数 T、総入力長 L、文字種 A=256。時間 $O(L+AT^2)$、領域 $O(AT+A)$。

<a id="ordered-grouped-hamming-one-chain"></a>

## 異なるグループかつハミング距離1の隣接条件付き最長文字列部分列

辞書語とグループ番号の列から、元の順に部分列を選ぶ。隣同士が異なるグループで、かつ1文字置換で一致するような最長鎖を求める。

- **API:** `grouped_one_letter_chain(words,groups)`。グループ数と語数の不一致は invalid_argument。長さが異なる語や完全一致語は隣接できない。
- **根拠:** 最後の語を固定する DP。前にある別グループの語のうち同長でハミング距離がちょうど1のものだけを先行候補とする。
- **計算量:** 語数 T、最大長 W。時間 $O(T^2(W+1))$、領域 $O(T)$。

## 使用例

~~~cpp
#include "daily/string/WordAssemblyPuzzles.hpp"
#include <cassert>
int main() {
    { std::array<std::string_view,2> a{"ab","ba"}; assert(eez::daily::dictionary_word_square(2,a).rows.size()==2); }
    { auto w=eez::daily::zuma_hand_clear("aa","a"); assert(w.status==eez::daily::WordSearchStatus::found && w.moves.size()==1); }
    { std::array<std::string_view,3> a{"aa","ab","bc"}; assert(eez::daily::boundary_fusion_length(a)==4); }
    { std::array<std::string_view,2> a{"ab","bc"}; auto w=eez::daily::recover_pivot_word_bag("abbc",a); assert(w.status==eez::daily::WordBagStatus::recovered); }
    { std::array<std::string_view,3> a{"abc","axc","ayc"}; std::array<int,3> g{0,1,0}; assert(eez::daily::grouped_one_letter_chain(a,g).size()==3); }
}
~~~
