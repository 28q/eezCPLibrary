---
title: 非空の全ての添字部分集合について最小値と最大値の積を合計する
documentation_of: ../../daily/algorithm/SubsetExtremaProductTotal.hpp
---

整数列から、一個以上の添字を任意に選ぶ。異なる添字の選び方は値が同じでも別とする。 選んだ値の最小値と最大値の積の総和を法998244353で求める。

## API

`subset_extrema_product_total(a)`。符号付き64ビット値に対応し、空列は0。

~~~cpp
#include "daily/algorithm/SubsetExtremaProductTotal.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(subset_extrema_product_total({-1,2})==3);
}
~~~

## 正当性と計算量

値（同値なら添字）で整列する。右端 $j$ と左端 $i<j$ を決めると、中の $j-i-1$ 個は各々自由。これまでの左端の重み付き和を $S$ とすれば、現在値 $x$ の寄与は $x(S+x)$、更新は $S\leftarrow2S+x$。単集合は $x^2$ で数えている。

時間 $O(N\log N)$、空間 $O(N)$。
