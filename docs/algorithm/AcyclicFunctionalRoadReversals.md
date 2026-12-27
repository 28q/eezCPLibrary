---
title: 各駅に後継道路が一本ある網の無閉路反転数
documentation_of: ../../daily/algorithm/AcyclicFunctionalRoadReversals.hpp
---

## 問題

各駅から別の駅へ一本の有向道路が出ている。入力道路を任意に反転し、結果に有向閉路がなくなる反転集合の個数を求める。

## API

`AcyclicFunctionalRoadReversals::count(next, mod)`。各駅から `next[v]` へ一本、二駅間の往復は別道路。自己辺があれば無閉路化できないため 0。`mod` は正の 32 bit 整数。

## 計算量

時間・空間 $O(N)$。

## なぜ正しいか

各弱連結成分は一本の閉路に木が付く。木辺の向きはどちらでも安全。長さ $c$ の閉路上で禁止されるのは両方向に一周できる二通りのみなので、その部分は $2^c-2$ 通り。長さ二の多重辺にも同じ式が当てはまる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/AcyclicFunctionalRoadReversals.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(AcyclicFunctionalRoadReversals::count(std::vector<int>{1,0,1},100)==4);
}
~~~
{% endraw %}
