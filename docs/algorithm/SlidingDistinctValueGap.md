---
title: 各窓で異なる二値の最小差を求める
documentation_of: ../../daily/algorithm/SlidingDistinctValueGap.hpp
---

整数盤の各K×K窓について、その中の相異なる値の絶対差の最小を求める。同じ数字しかない場合は0とする。

## API

`sliding_distinct_value_gap(a,k)`。kは正。窓が置けなければ空。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/SlidingDistinctValueGap.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    Matrix a{{1,8},{3,-2}}; auto v=sliding_distinct_value_gap(a,2); assert(v[0][0]==2);
}
~~~
{% endraw %}

## 正当性

異なる値を昇順に並べると最小差は隣同士にある。窓内の値の多重度と隣接差の多重集合を保持し、新しい値の挿入と最後の同値の削除で隣の最大3本の差だけを変更する。各段の次の窓へは左右の1列だけを入れ替える。

## 計算量・制約

窓の行数を $R=H-K+1$ として時間 $O(RWK\log(K+2))$、出力外の空間 $O(K^2)$。
