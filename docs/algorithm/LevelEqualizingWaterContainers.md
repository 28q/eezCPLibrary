---
title: 木の深さ別頂点数と累積資源量から満容量の頂点数を求める
documentation_of: ../../daily/algorithm/LevelEqualizingWaterContainers.hpp
---

## 問題

根を最下段とする木に単位容量の容器がある。水は低い段から同じ高さに均等にたまる。累積投入量ごとに満杯になる容器数を求める。

## API

`LevelEqualizingWaterContainers(parent)` の `full(total)` は投入総量（単位リットル、非負整数）から満杯数を返す。根の親は `-1`。供給箇所に依存せず、総容量を超えた分は溢れる。

## 計算量

構築は時間・空間 $O(N)$。照会は段数を $H$ として $O(\log H)$。

## なぜ正しいか

下段が未充填で上段に水はたまらない。また同じ段は同時に同じ比率まで満ちる。そのため深さ順の容器数の累積値を超えた段まですべて満杯になり、部分的に満ちた段では一つも満杯にならない。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/LevelEqualizingWaterContainers.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> p{-1,0,0,1};
    LevelEqualizingWaterContainers w(p);
    assert(w.full(2)==1 && w.full(3)==3 && w.full(20)==4);
}
~~~
{% endraw %}
