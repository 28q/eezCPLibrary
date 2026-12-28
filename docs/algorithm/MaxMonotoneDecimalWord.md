---
title: 数字セルを右下にたどって読める最大の十進整数を求める
documentation_of: ../../daily/algorithm/MaxMonotoneDecimalWord.hpp
---

数字または障害記号の格子上で、任意の数字セルから右・下に進み数字を連結する。好きなセルで終わるとき数値として最大の十進表記を求める。

## API

`max_monotone_decimal_word(board)`。整数型に変換しない。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/MaxMonotoneDecimalWord.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    Bits b;b.emplace_back("09");assert(max_monotone_decimal_word(b)=="9");
}
~~~
{% endraw %}

## 正当性

同じ桁を末尾に足す操作は非負整数の順序を保つ。上と左から来た最大値を桁数と辞書順で比較し、現セルの桁を足す。

## 計算量・制約

時間 $O(HW(H+W))$、空間 $O(W(H+W))$。
