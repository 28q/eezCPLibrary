---
title: 有理母関数の Hadamard 積・累積和・階差と添字重み
documentation_of: ../../daily/fps/RationalHadamard.hpp
---

## 問題

二つの線形漸化式の第 k 項同士を掛けた列を、再び有理母関数で表す。
たとえば数列の二乗和を大きな添字まで求めるとき、係数ごとの積に累積和を施してから第 k 項を取り出せる。

## API

法 998244353、名前空間は `eez::daily::fps998`。
各関数の入出力は `Fraction`、すなわち分子と分母の `std::pair<Series,Series>`。分母の定数項は非零。出力の分母の定数項は 1。約分は行わない。

- `rational_hadamard(f,g)` は第 k 項が $a_k b_k$ となる母関数を返す。分子の次数が分母以上でもよい。
- `rational_prefix(f)` は第 k 項が $a_0+\\cdots+a_k$ の母関数。
- `rational_difference(f)` は第 k 項が $a_k-a_{k-1}$ の母関数。$a_{-1}=0$。
- `rational_euler(f)` は第 k 項が $k a_k$ の母関数。

## 計算量

分母の次数を d, e、仮分数の多項式部分の最大長を L とする。
両分母が非定数なら N=de+L として Hadamard 積は $O(N\\log N)$ 時間、$O(N)$ 追加領域。N は $2^{22}-1$ 以下。分母の対数微分から特性根の累乗和を求め、積の分母を指数で復元する。
片方が多項式なら結果も多項式なので、その入力の係数数を N として同じ時間上界。両方が多項式なら N は短い側の係数数。いずれも入力の正規化に総入力長の線形時間が加わる。
累積和と階差は入力長に線形、添字重みは畳み込みの時間。各畳み込みの全長は $2^{23}$ 以下。

## 使用例

~~~cpp
#include "daily/fps/RationalHadamard.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::fps998;
    Fraction fib{ {0,1}, {1,-1,-1} };
    auto [p,q]=rational_prefix(rational_hadamard(fib,fib));
    assert(p.nth(q,5)==40);
}
~~~
