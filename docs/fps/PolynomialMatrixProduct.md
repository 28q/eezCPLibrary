---
title: 多項式係数の線形漸化式・多項式行列の連続積
documentation_of: ../../daily/fps/PolynomialMatrixProduct.hpp
---

## 問題

遷移がステップ番号 i の多項式で与えられる DP の遠い項を求める。
連続する区間の行列積をブロック化し、先頭位置をずらしたときの積を補間する。

## API

- `polynomial_matrix_product(A,n,first=0,step=1)` は正方の `SeriesMatrix` を受け取り、
  $A(first+(n-1)step)\cdots A(first+step)A(first)$ を `std::vector<Series>` の各行に返す。
  列ベクトルに作用させる順で、最初の遷移が右端。空積は単位行列。行列は非空で、各成分の多項式は低次順。
- `polynomial_recurrence(init,c,n,denominator={1})` は、長さ r の初期値列から $u_n$ を返す。
  係数列 c の長さも r。i は 0 から始め、分母 d として
  $d(i)u_{i+r}=\sum_{j=0}^{r-1}c_j(i)u_{i+r-1-j}$ を使う。
  途中の分母に 0 があれば `std::domain_error`。n は 64 bit 非負整数。

## 計算量

行列サイズを h、最大係数長から 1 を引いた値を D とする。
定数行列なら $O(h^3\log(n+2))$ 時間。その他は法 $p=998244353$ ごとの周期と余りに分ける。
長さ $N\le p$ の区間で、$DB^2\ge N$ となる最小の 2 冪 B を採用する。
$L=DB+1$ として $O(h^2 L\log^2(L+2)+h^3 L)$ 時間、$O(h^2 L+L\log(L+2))$ 領域。
周期の累乗には別途 $O(h^3\log(n+2))$ 時間を使う。D が小さければ L はおよそ $\sqrt{ND}$。
ブロック計算には $L\le 2^{22}$ が必要。短い区間は直接積を取る。漸化式は h=r、分母を追跡する場合は h=r+1。

## 使用例

~~~cpp
#include "daily/fps/PolynomialMatrixProduct.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::fps998;
    // (i+2) C[i+1] = (4i+2) C[i]
    std::vector<Series> c{Series{2,4}};
    assert(polynomial_recurrence({1},c,5,{2,1})==42);
    SeriesMatrix a(1,std::vector<Series>(1,Series{1,1}));
    assert(polynomial_matrix_product(a,6)[0][0]==720);
}
~~~
