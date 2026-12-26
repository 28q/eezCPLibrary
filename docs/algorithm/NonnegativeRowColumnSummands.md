---
title: 各セルを非負の行値と列値の和に分解する
documentation_of: ../../daily/algorithm/NonnegativeRowColumnSummands.hpp
---

非負整数の長方形に対して各セルが行の値と列の値の和になるような二つの非負整数列を求める。

## API

`nonnegative_row_column_summands(a)`。正の縦横サイズを指定し、各行の最小セルをその行の値とする正規形を返す。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/NonnegativeRowColumnSummands.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=nonnegative_row_column_summands({{4,7},{1,4}}); assert(p && p->first[1]==1 && p->second[1]==3);
}
~~~
{% endraw %}

## 正当性

解が存在すれば、全列値の最小を全列から引いて各行に足せる。正規化すると各行値はその行の最小値に一致し、各列値は先頭行から一意に復元できる。全セルを再度調べれば十分。

## 計算量・制約

時間 $O(HW)$、追加空間 $O(H+W)$。
