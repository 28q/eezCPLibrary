---
title: 部分集合の積が指定値になる個数
documentation_of: ../../daily/dp/ExactSubsetProduct.hpp
---

## 問題

非負整数の列と目標値に対して、選んだ要素の積が目標値になる添字の部分集合を数え、存在する場合は一例を求める。

## API

`exact_subset_product(values, target)`: 入力の要素・目標値・返す count は uint64_t。
添字の異なる等しい値は区別する。indices は解を一つ選んだ昇順の添字列で、
存在しなければ std::nullopt。空集合の積は 1。要素数は 63 以下で、それを超えると std::length_error。

目標が 0 なら少なくとも一つゼロを含む集合を数える。目標が正ならゼロは選べない。

## 計算量

\\(N\\) を要素数、\\(D\\) を正の目標値の約数で DP が訪れた状態数とする。
正の目標では時間 \\(O(ND\log(D+1))\\)、空間 \\(O(D+N)\\)。ゼロ目標は時間 \\(O(N)\\)。

正の目標に到達できる途中の積は必ずその約数。
2 以上の要素では更新先の積は必ず増えるため、降順更新なら同じ要素は二度使われない。
1 では各状態の個数を倍増する。新しい状態を初めて作った遷移を保存して添字を復元する。
目標がゼロでは、全部分集合からゼロを含まない部分集合を引く。

## 使用例

~~~cpp
#include "daily/dp/ExactSubsetProduct.hpp"
#include <cassert>
int main() {
    const std::uint64_t values[]={2,3,6,1,0};
    const auto result=eez::daily::exact_subset_product(values,6);
    assert(result.count==4&&result.indices);
}
~~~
