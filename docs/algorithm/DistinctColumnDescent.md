---
title: 前段で選んだ列を避けて各行一つを取る最小和と経路を求める
documentation_of: ../../daily/algorithm/DistinctColumnDescent.hpp
---

整数行列の各行から一つ選び、連続する二行で同じ列を使わないという条件の下で、選択値の総和を最小化する。

## API

`distinct_column_descent(matrix)`。負数と同額の候補を許す。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/DistinctColumnDescent.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    Matrix a; a.emplace_back(std::initializer_list<int>{1,3}); a.emplace_back(std::initializer_list<int>{1,7}); auto z=distinct_column_descent(a); assert(z && z->value==4 && z->columns[0]==1);
}
~~~
{% endraw %}

## 正当性

前段コストの最小列と、それとは別の次点列だけを記憶する。遷移先が最小列と同じなら次点、異なれば最小を選ぶのが最適。各段の二列を保存して逆順に復元できる。

## 計算量・制約

時間 $O(HW)$、追加空間 $O(H+W)$。
