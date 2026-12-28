---
title: 整数円盤の和集合に入る格子点を重複なしで行ごとに列挙する
documentation_of: ../../daily/algorithm/IntegerDiskUnionRows.hpp
---

整数中心・整数半径の閉円盤列を与える。一つ以上に含まれる全格子点を、行ごとの互いに素な閉区間に圧縮し、総個数を数える。

## API

`integer_disk_union_rows(disks)`。半径0や重なる円を許す。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/IntegerDiskUnionRows.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    std::vector<IntegerRowDisk> a{{0,0,1},{1,0,0}};auto z=integer_disk_union_rows(a);assert(z.count==5);
}
~~~
{% endraw %}

## 正当性

円中心からの行差が増えると横半幅は単調非増加であり、二乗距離で境界を整数のまま調整できる。各行の全区間をソートして重複・隣接を併合すれば二重計数しない。

## 計算量・制約

$S=\sum_i(2r_i+1)$ として時間 $O(S\log(S+1))$、空間 $O(S)$。出力個数が64bitを超えれば例外。
