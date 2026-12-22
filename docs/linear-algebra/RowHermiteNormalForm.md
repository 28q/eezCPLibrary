---
title: 行エルミート標準形
documentation_of: ../../daily/linear-algebra/RowHermiteNormalForm.hpp
---

## 問題

整数行列に対して、行が張る整数格子を保つ行エルミート標準形と、必要なら変換行列を求める。

## API

`eez::daily::row_hermite_normal_form(A,cols,witness=false)`：入力行列は `std::vector<std::vector<Int>>` で値渡し。
`form` は元と同じ形の $H$、`pivot_columns` は非零行ごとの主成分の0始まり列番号。
`witness=true` の場合だけ、`left` に $UA=H$ を満たす $n\times n$ の整数行列 $U$（行列式 $\pm1$）を返す。省略時は `std::nullopt`。
空行列でも列数を指定できる。各行の幅が `cols` と違えば `std::invalid_argument`。列0・行数正、または零行列で変換を要求した場合、変換は単位行列。

非ゼロ行は先頭に集まる。主成分は正で、列番号は狭義単調増加。
主成分と同じ列で、その上にある値は主成分未満の非負整数にそろう。
Smith 標準形と異なり列操作を行わない。
符号付き整数型の除算はゼロ方向への切り捨てを前提とする。
固定幅型の途中値は検査しない。必要なら任意精度整数型を使う。

## 計算量

行数・列数・階数を $n,m,r$、変換行列の有無を $$w\in\{0,1\}$$、
一組の行の Euclid 反復の最大回数を $E$ とする。
時間は行幅検査・初期化と整数演算を含めて $O(n+nm+wn^2+r(n-1)(m+wn)(1+E))$。
変換を要求すれば階数0でも $O(n^2)$ の変換行列を構築する。結果の $H$ を除いた追加領域は $O(r+wn^2)$。
演算数に整数のビット長の増加は含まない。
整数行操作で格子を保ちながら列ごとに消去する。使う主成分行は以前の列がゼロなので、それらは更新されない。

## 使用例

~~~cpp
#include "daily/linear-algebra/RowHermiteNormalForm.hpp"
#include <cassert>
int main() {
    const auto h=eez::daily::row_hermite_normal_form<long long>({ {4,6},{2,6} },2,true);
    assert(h.form[0][0]==2&&h.form[0][1]==0&&h.form[1][1]==6&&h.left);
}
~~~
