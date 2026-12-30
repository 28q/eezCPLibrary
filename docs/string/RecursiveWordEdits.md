---
title: 再帰二分・桁列変換・部分列・添字間隔
documentation_of: ../../daily/string/RecursiveWordEdits.hpp
---

各節は独立した固定操作。$N=\lvert P\rvert, M=\lvert Q\rvert$。関数は名前空間 `eez::daily` にある。

<a id="append-a-or-append-b-and-reverse"></a>

## A追記またはB追記後の全文反転で変換する

A/B 列 P から、A を追記するか、B を追記してその直後に全文を逆順にする。Q を得る手順を求める。

- **API:** `append_ab_and_reverse_plan(P,Q,cells=12000000)`。返り値中の B は追記と反転を合わせた1手。不能は nullopt、アルファベット不正は invalid_argument、DP上限超過は length_error。
- **根拠:** 逆向きに見ると、末尾の A を取り除くか、先頭の B を除いて向きを変える。残りは常に Q の1区間の正順か逆順なので全ての選択を列挙できる。
- **計算量:** 時間・領域 $O(M^2)$。

<a id="recursive-scramble-minimum-swapped-nodes"></a>

## 再帰二分割の左右交換による最小交換節数

文字列を好きな位置で非空な二つに再帰分割し、各分割節で左右を交換してもよい。P を Q にする最少の交換節数を求める。

- **API:** `minimum_scramble_swaps(P,Q,max_n=55)`。重複文字に対応。長さ不一致や不能は nullopt。一般探索の長さ上限超過は length_error。
- **根拠:** P と Q の同じ長さの区間対を状態にし、最初の切れ目ごとに左右を維持する場合と交換する場合を試す。子の最適値を足し、交換する節でのみ1を足す。
- **計算量:** 共通長 N で時間 $O(N^4)$、領域 $O(N^3)$。

<a id="good-halves-recursive-substitutions"></a>

## 半区間が同一文字で他半区間が次の文字の再帰条件を満たす最小置換数

長さ2の冪の P を、片半分が指定文字だけ、もう片半分が次レベルの同じ条件を満たす語にする。1文字置換数を最小化する。

- **API:** `good_halves_substitutions(P,levels)`。levels の既定値は小文字アルファベット。末端1文字もそのレベルの指定文字にする。不正な長さ・不足レベルは invalid_argument。
- **根拠:** 各節で左右どちらを全て同じ文字にするかを比較。片側の不一致数と他側の再帰最適値の和を使い、選択を記録して復元する。
- **計算量:** 時間 $O(N\log(N+2))$、領域 $O(N)$。

<a id="shortest-uncommon-source-subsequence"></a>

## P の部分列かつ Q の部分列でない最短文字列

P の部分列であって Q の部分列ではない最短の語を作る。任意のアルファベットから新しい文字を選ぶのではない。

- **API:** `shortest_uncommon_selection(P,Q,cap=20000000)`。存在しなければ nullopt。表上限超過は length_error。
- **根拠:** P の次の文字を飛ばすか選ぶ。選んだ場合、Q の現在位置以降の最初の一致に進めば最も照合しやすい。それでも失敗する最短長を求めると、どの埋め込みも失敗する証人になる。
- **計算量:** 非空 Q で時間・領域 $O(NM)$、空 Q では $O(N)$。

<a id="substitute-fresh-labels-for-spacing"></a>

## 等値な添字間距離を K より大きくする最小新値置換数

各位置を未使用の別々の新ラベルへ置き換えられる。同値な位置間の距離が必ず K を超えるようにする最少置換を求める。

- **API:** `fresh_label_spacing(P,K)`。各変更位置に相異なる新ラベルを割り当てる（有限の元バイト集合に制限しない）。K=0 なら変更なし。並べ替えは不可。
- **根拠:** 元の各文字ごとに距離 K より離してなるべく多く残せばよい。最も早い候補から採用すれば、それ以降の候補を最も多く残せる。異なる元文字は互いに独立。
- **計算量:** 固定バイト種で時間 $O(N)$、出力以外 $O(1)$。

## 使用例

~~~cpp
#include "daily/string/RecursiveWordEdits.hpp"
#include <cassert>
int main() {
    { auto w=eez::daily::append_ab_and_reverse_plan("A","BA"); assert(w && *w=="B"); }
    { assert(eez::daily::minimum_scramble_swaps("great","rgeat")==1); }
    { auto w=eez::daily::good_halves_substitutions("abba"); assert(w.substitutions==2); }
    { auto w=eez::daily::shortest_uncommon_selection("abb","ab"); assert(w && w->size()==2); }
    { assert(eez::daily::fresh_label_spacing("aaaba",2).size()==2); }
}
~~~
