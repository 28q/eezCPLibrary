---
title: 経路和が指定の余りになる単調路を数える
documentation_of: ../../daily/algorithm/ResidueMonotonePathCount.hpp
---

整数の長方形格子と正整数 K が与えられる。右・下だけの左上から右下への経路のうち、通るセル値の総和が K を法として指定値になる本数を求める。

## API

`residue_monotone_path_count(a,k,target,mod)`。入力のセル値と目標は負でもよい。mod は正の32ビット符号付き整数。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ResidueMonotonePathCount.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(residue_monotone_path_count({{1,-2},{2,1}},3,1,100)==1);
}
~~~
{% endraw %}

## 正当性

終端セルと総和の余りで経路を分類する。左および上から来る経路は排反で、現在値の加算は余りを一対一に回す。したがって二つの前駆の個数を足し、対応する余りに格納すればよい。

## 計算量・制約

時間 $O(HWK)$、領域 $O(WK)$。非空長方形に限る。
