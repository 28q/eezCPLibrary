---
title: 有限小数の積が整数となる異なる添字の対を数える
documentation_of: ../../daily/algorithm/WholeDecimalProductPairs.hpp
---

高々9桁の小数部分を持つ非負有限小数の列を文字列で受け取る。 積が整数である相異なる添字の無順序対数を正確に返す。

## API

`whole_decimal_product_pairs(decimal)`。小数点前の数字は必須、指数表記は不可。$10^9$ 倍が64ビットに収まる値、要素数32ビット以下。0との積も含む。

~~~cpp
#include "daily/algorithm/WholeDecimalProductPairs.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::string> a{"0.5","2","0.25","4"}; assert(whole_decimal_product_pairs(a)==4);
}
~~~

## 正当性と計算量

各値を $10^9$ 倍した整数にそろえる。二数の積が整数になる条件は、2と5の指数和がどちらも18以上になること。指数を18で打ち切った19×19の表で先行要素を数える。0は両指数とも18としてよい。

総文字数 $L$・要素数 $N$ に対し時間 $O(L+19^2N)$、空間 $O(19^2)$。
