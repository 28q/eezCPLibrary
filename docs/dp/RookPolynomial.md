---
title: Rook 多項式
documentation_of: ../../daily/dp/RookPolynomial.hpp
---

## 問題

各マスに重みが付いた長方形盤面に対して、
同じ行・列にルークを二つ置かない配置の重みの総和を、置く個数ごとに求める。
一つの配置の重みは選んだマスの重みの積。重みがゼロのマスは置けないマスとして使える。

## API

- `rook_polynomial<Weight>(board, rows, cols, max_states=1048576)`:
  board は行優先で長さ rows*cols。結果の添字 \\(k\\) が \\(k\\) 個置く配置の重みの総和。
  幅を小さくするため、必要に応じて盤面を転置する。重みは積が可換な半環で、ゼロ初期化と単位元 1 を使う。
- `ferrers_rook_polynomial<Count>(row_lengths)`:
  各行で先頭 row_lengths[i] マスだけが使える、重み 1 の盤面。
  行を並べ替えて処理するため、行長は未ソートでよい。
  Count には非負整数からの変換・加算・乗算が必要。

空配置の重みは 1。盤面の形状が不正なら std::invalid_argument。
表現できないビット幅または状態数予算の超過は std::length_error。
固定幅の整数型で、途中の個数や積がオーバーフローしないことは呼び出し側で確認する。

## 計算量

短辺 \\(W\\)、長辺 \\(H\\) で、一般の盤面は時間 \\(O(HW2^W)\\)、補助空間 \\(O(2^W)\\)。
各行につき列のマスクを降順に更新するので、一つの行に同じ反復でルークを二つ置くことはない。

Ferrers 盤面は行数 \\(N\\)、\\(K=\min(N,\max_i \mathrm{row\_lengths}[i])\\) として、
時間 \\(O(N\log(N+1)+NK)\\)、追加の DP 領域 \\(O(K+1)\\)。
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
