---
title: Rook 多項式（行・列を共有しないセル選択の個数別重み和）
documentation_of: ../../daily/dp/RookPolynomial.hpp
---

## 問題

各マスに重みが付いた長方形盤面に対して、
同じ行・列にルークを二つ置かない配置の重みの総和を、置く個数ごとに求める。
一つの配置の重みは選んだマスの重みの積。重みがゼロのマスは置けないマスとして使える。

## API

- `rook_polynomial<Weight>(board, rows, cols, max_states=1048576)`:
  `board` は行優先で長さ `rows*cols`。返り値の長さは $\min(\texttt{rows},\texttt{cols})+1$ で、末尾の係数が $0$ でも省略しない。結果の添字 \\(k\\) が \\(k\\) 個置く配置の重みの総和。
  幅を小さくするため、必要に応じて盤面を転置する。重みは積が可換な半環で、ゼロ初期化と単位元 1 を使う。
- `ferrers_rook_polynomial<Count>(row_lengths)`:
  各行で先頭 row_lengths[i] マスだけが使える、重み 1 の盤面。
  行長の配列を値で受け取り、内部で昇順にする。未ソートでよい。返り値の長さは $K+1$（$K$ は行数と最大行長の小さい方、行がなければ $0$）。
  Count には非負整数からの変換・加算・乗算が必要。

空配置の重みは $1$。短辺が $0$ なら `{1}` だけを返す（形状は検査するが、状態数予算は不要）。盤面の形状が不正なら `std::invalid_argument`。
マス数の積やビット幅が表現範囲を超える場合、または状態数が予算を超える場合は `std::length_error`。
固定幅の整数型で、途中の個数や積がオーバーフローしないことは呼び出し側で確認する。

## 計算量

短辺 \\(W\\)、長辺 \\(H\\) で、一般の盤面は時間 \\(O(HW2^W)\\)、補助空間 \\(O(2^W)\\)。
各行につき列のマスクを降順に更新するので、一つの行に同じ反復でルークを二つ置くことはない。

Ferrers 盤面は行数 \\(N\\)、$$K=\min(N,\max_i \mathrm{row\_lengths}[i])$$ として、
時間 \\(O(N\log N+NK)\\)、DP 領域 $O(K)$（$K=0$ は定数）。入力を左辺値で渡す場合は、行長配列のコピーに $O(N)$ の追加領域が必要。
行長の昇順では、すでに使った列はすべて次の行でも使える範囲に含まれる。
そのため列の集合ではなく、使用済み列数だけを状態にできる。

## 使用例

~~~cpp
#include "daily/dp/RookPolynomial.hpp"
#include <cassert>
int main() {
    const int board[]={1,1,0,1};
    const auto p=eez::daily::rook_polynomial<int>(board,2,2);
    assert((p==std::vector<int>{1,3,1}));
}
~~~
