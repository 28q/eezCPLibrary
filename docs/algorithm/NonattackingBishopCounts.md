---
title: 障害のない正方形に互いに取れないビショップをK個置く数
documentation_of: ../../daily/algorithm/NonattackingBishopCounts.hpp
---

空の N×N 盤から K 個のセルを選び、異なるどの2セルも同じ斜めの線上にない配置を数える。駒は区別しない。

## API

`nonattacking_bishop_counts(n,k,mod)`。N は0..1000。障害で射線を区切る最大配置問題ではなく、空盤で個数を指定して数える。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/NonattackingBishopCounts.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(nonattacking_bishop_counts(2,2,100)==4);
}
~~~
{% endraw %}

## 正当性

同じ色の一方向の対角線を短い順に並べる。それぞれに交差する反対方向の対角線集合は長さ順に包含され、先に j−1 個置いていれば現在の線で使える交点は長さ−(j−1)。置く・置かないを数え、最後に独立な黒と白の個数分布を合成する。

## 計算量・制約

時間 $O(N\log N+N\min(K,N))$、領域 $O(N+\min(K,N))$。
