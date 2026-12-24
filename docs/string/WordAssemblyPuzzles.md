---
title: 語方陣・Zuma・制約付き単語の組立て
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

## 有限の手札で球を挿入し、連鎖で盤面を空にする

安定な列に手札の文字を1個挿入する。3個以上連続した同じ文字は消え、安定するまで連鎖する。全消去までの最少挿入回数と手順を求める。

- **API:** `zuma_hand_clear(board,hand,states=100000)`。ZumaHandResult の moves は現在盤面の挿入位置と文字。status は found/impossible/limit。初期盤面に消去可能ランがある入力は invalid_argument。
- **根拠:** 安定盤面と残り手札の多重集合を組にした幅優先探索。同じ手札文字、同じラン内の同値な挿入位置だけをまとめる。初回の空盤面が最短。
- **計算量:** 状態空間は指数的。状態上限 S、初期盤面長と手札長の和 L に対して保守的に $O(SL^4\log(S+2))$ 時間、$O(SL)$ 領域。

<a id="fuse-boundary-on-word-attachment"></a>

## 語を左右に足し、同じ境界文字を融合する

入力順を保って各語を左端か右端に付ける。結合部の2文字が等しければ1文字にする。最終長を最小化する。

- **API:** `boundary_fusion_length(words)`。空でない英小文字の語を使う。空リストは0。空語や非小文字は invalid_argument。
- **根拠:** 次の費用と新しい両端は現在の両端文字だけで決まる。両端の組ごとに最短長を持ち、右・左の追加を試す。
- **計算量:** 語数 T、総長 L、文字種 A=26。時間 $O(L+TA^2)$、領域 $O(A^2)$。

<a id="recover-word-counts-by-exclusive-letter"></a>

## 固有の文字からシャッフル前の辞書語個数を復元する

辞書内の語を何個か連結し、全文字を並べ替えた列が与えられる。残存候補の1語だけに現れる文字を順に用いて個数を復元する。

- **API:** `recover_pivot_word_bag(shuffled,words)`。WordBagStatus は recovered/impossible/undetermined。空語を含む辞書は invalid_argument。未決は解ありとも解なしとも主張しない。
- **根拠:** 固有文字の残数はその語の出現数と1語中の文字数の積である。割り切れなければ矛盾、割り切れれば他の全文字からも引く。残数0の文字を含む語は0個に決まる。正の残数が未解決なら未決を返す。
- **計算量:** 語数 T、総入力長 L、文字種 A=256。時間 $O(L+AT^2)$、領域 $O(AT+A)$。

<a id="ordered-grouped-hamming-one-chain"></a>

## グループをまたいで1文字置換を続ける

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
