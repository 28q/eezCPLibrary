---
title: 行エルミート標準形
documentation_of: ../../daily/linear-algebra/RowHermiteNormalForm.hpp
---

## 問題

整数行列に対して、行が張る整数格子を保つ行エルミート標準形と、必要なら変換行列を求める。

## API

`row_hermite_normal_form(A, cols, witness=false)`:
form は元と同じ形の \\(H\\)、pivot_columns は主成分の 0-indexed の列。
witness=true の場合だけ、left に \\(UA=H\\) を満たすユニモジュラ行列 \\(U\\) を返す。
空行列でも列数を指定できる。不正な行幅は std::invalid_argument。

非ゼロ行は先頭に集まる。主成分は正で、列番号は狭義単調増加。
主成分と同じ列で、その上にある値は主成分未満の非負整数にそろう。
Smith 標準形と異なり列操作を行わない。
符号付き整数型の除算はゼロ方向への切り捨てを前提とする。
固定幅型の途中値は検査しない。必要なら任意精度整数型を使う。

## 計算量

行数・列数・階数を \\(n,m,r\\)、変換行列の有無を \\(w\in\{0,1\}\\)、
一組の行の Euclid 反復の最大回数を \\(E\\) とする。
算術演算数 \\(O(nm+r(n-1)(m+wn)(1+E))\\)、
結果の行列 \\(H\\) を除いた追加領域 \\(O(r+wn^2)\\)。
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
