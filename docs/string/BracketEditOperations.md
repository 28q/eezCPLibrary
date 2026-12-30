---
title: 括弧の挿入・隣接交換・消去
documentation_of: ../../daily/string/BracketEditOperations.hpp
---

各節は独立した固定操作。$N=\lvert P\rvert, M=\lvert Q\rvert$。関数は名前空間 `eez::daily` にある。

<a id="adjacent-swaps-to-balanced-parentheses"></a>

## 隣接交換で括弧を正しく並べる

丸括弧列から隣接 2 文字の交換だけで正しい括弧列を作る。

- **API:** `balance_bracket_slides(P)`。`swaps` は最少回数、`left_moves` の各 `(i,j)` は現在位置 $i$ の開き括弧を $j$ まで左へ移す。開閉の数が違うか不正な文字なら `nullopt`、回数の桁あふれは `overflow_error`。
- **根拠:** 0 始まりで $j$ 番目の開き括弧の元位置を $x_j$ とすると、目標位置は $2j$ 以下が必要。$\min(x_j,2j)$ は増加列で全制約を満たす。左から移せば各文字は必要な分だけ移動し、下界を達成する。
- **計算量:** 時間 $O(N)$、出力以外は $O(1)$。

<a id="typed-bracket-insertion-completion"></a>

## 3種類の括弧を最少挿入で補完する

`()[]{}` の文字列に記号を挿入して、対応する種類が正しく入れ子になる列を作る。

- **API:** `typed_bracket_insertions(P,max_n=300)`。不正な文字は `nullopt`、長さ上限超過は `length_error`。元文字の置換・削除は不可。
- **根拠:** 元の左端が挿入文字と組になる場合は、その隣に相方を入れてよい。そうでないときは後ろの対応する閉じ括弧と組にして、間と外を独立に補完する。最適な分割を区間 DP から復元する。
- **計算量:** 時間 $O(N^3)$、領域 $O(N^2)$。

<a id="nullable-star-bracket-expansion"></a>

## * を空・(・) に置換する正則括弧列補完

丸括弧と星印の列を、星印を空文字または括弧 1 文字にして正しい括弧列にする。

- **API:** `nullable_bracket_stars(P)`。返す文字列の `.` は消す星印。元の括弧は変えない。成立しない入力は `nullopt`。
- **根拠:** 実在する開き括弧で閉じ括弧を優先的に満たす。足りなければ直前までの星印を開きにする。最後に残った開きは、それより右の星印を閉じにする必要がある。元の括弧同士を最大数組にした分だけ星印の使用が少ない。
- **計算量:** 時間・領域 $O(N)$。

<a id="adjacent-bracket-pair-erasure"></a>

## 隣接する () だけを消して目標列を残す

丸括弧列 $P$ の隣接する `()` を反復削除し、指定した $Q$ を残せるか判定する。$Q$ 自体は正しい括弧列でなくてよい。

- **API:** `adjacent_bracket_pair_erases(P,Q,cell_limit=20000000)`。半開区間の列を返す。各区間の内側から対応組を消すと再生できる。不可能・不正は `nullopt`。DP 上限超過は `length_error`。手数は $(N-M)/2$。
- **根拠:** 残す文字は途中も消えないので、その間の削除部分は独立した正しい括弧列が必要十分。左端を保存して目標を 1 文字進めるか、スタックが対応づけた閉じ括弧までまとめて削るかを DP する。
- **計算量:** 非空の目標では時間・領域 $O(NM)$。空の目標では $O(N)$。

<a id="consecutive-closing-group-insertions"></a>

## 各開き括弧に連続 K 個の閉じ括弧が対応する最小挿入数

各開き括弧に対し、閉じ側が連続した $K$ 個の `)` である正しい入れ子にする。入力に足す括弧数を最小化する。

- **API:** `closing_group_insertions(P,K)`。`BracketInsertion{before,byte,count}` を列の順に元位置 `before` の直前に足す。末尾は $N$。$K=0$ または不正文字は `nullopt`。圧縮出力なので $NK$ 文字を生成しない。
- **根拠:** 閉じグループの途中で開きが来れば不足分の閉じを先に補う必要がある。開きなしで閉じが来れば開きを 1 個補う。残った開きには末尾で不足分のみを補う。途中の不完全グループを早く閉じても後の閉じの連続は利用できず、有利にならない。
- **計算量:** 時間 $O(N)$、圧縮出力以外 $O(1)$。

## 使用例

~~~cpp
#include "daily/string/BracketEditOperations.hpp"
#include <cassert>
int main() {
    { auto w=eez::daily::balance_bracket_slides("))(("); assert(w && w->swaps==3); }
    { auto w=eez::daily::typed_bracket_insertions("([)"); assert(w && w->size()==4); }
    { auto w=eez::daily::nullable_bracket_stars("(*)"); assert(w && *w=="(.)"); }
    { auto w=eez::daily::adjacent_bracket_pair_erases("(()))",")"); assert(w && w->size()==1); }
    { auto w=eez::daily::closing_group_insertions("(()))",2); assert(w && w->size()==1 && (*w)[0].count==1); }
}
~~~
