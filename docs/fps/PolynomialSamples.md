---
title: 連続サンプルからの等比重み付き区間和・前進差分・離散畳み込み
documentation_of: ../../daily/fps/PolynomialSamples.hpp
---

## 問題

次数 N 未満の多項式 f について、係数が分からず $f(0),\ldots,f(N-1)$ だけが与えられる。
巨大な位置での値や等比重み付きの和を、単項式の係数に変換せずに計算する。空の表は零多項式。

## API

- `shift_samples(y,c,m)` は $f(c),\ldots,f(c+m-1)$ を返す。元の点と重なってもよい。
- `forward_differences(y)` は $f(x)=\sum_k d_k\binom{x}{k}$ の d を求める。
  `from_differences(d,m)` は先頭 m 個のサンプルを復元する。
- `sample_generating_function(y)` は無限列 $f(0),f(1),\dots$ の母関数の分子・分母を返す。
- `convolve_samples(a,b)` は 2 枚の表から $h(t)=\sum_{i=0}^t f(i)g(t-i)$ の表を作る。
  両方が非空なら長さは入力長の和。片方が空なら空列。
- `SampleSum plan(y,r=1)` の `plan.sum(l,end)` は半開区間で $\sum_{l\le i<end} r^i f(i)$ を返す。
  `prefix(k)` は区間 [0,k)、`prefixes(start,m)` は prefix の値を start から m 項。
  公比 0 では $0^0=1$。start は 64 bit 非負整数で、列挙中にその上限を超えてもよい。
- 等比点用の `evaluate_geometric(f,a,r,m)` は通常の係数列 f から $f(ar^i)$ を m 項求める。
  `interpolate_geometric(y,a,r)` は相異なる等比点での値から通常の係数列を復元する。

公比が 0, 1 以外なら、部分和 S は $S(i)=r^i Q(i)-Q(0)$ と書ける。
Q の N 階差が 0 になる条件で Q(0) を定めれば、Q の表は線形時間で作れる。

## 計算量

`SampleSum` の構築は $O(N)$、単一区間の照会は最大端点を R として $O(N+\log(R+2))$ 時間。
連続照会と他の変換は入出力の合計長 L に対して $O(L\log(L+2))$ 時間、$O(L)$ 領域。
`SampleSum` と母関数化では $N<2^{22}$。各畳み込みの全長は $2^{23}$ 以下。

## 使用例

~~~cpp
#include "daily/fps/PolynomialSamples.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::fps998;
    Series y{0,1,4};
    assert(forward_differences(y)==Series({0,1,2}));
    assert(shift_samples(y,5,3)==Series({25,36,49}));
    SampleSum s(y,2);
    assert(s.sum(1,4)==90);
}
~~~
