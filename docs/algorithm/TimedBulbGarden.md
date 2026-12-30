---
title: 周期的全補完と過去追加セルの十字近傍削除による二値盤の長時間更新
documentation_of: ../../daily/algorithm/TimedBulbGarden.hpp
---

時刻1の点灯盤を与える。偶数時刻は空セルに電球を置いてすべて点灯する。各奇数時刻（3以降）に3刻前に置いた電球が、自分自身と4近傍を同時に消灯する。指定時刻の点灯盤を求める。

## API

`timed_bulb_garden(initial,t)`。t≥1、1=点灯、0=空。時刻1の電球は時刻0に置いたものとして時刻3に消える。新しい近傍電球は連鎖消灯の中心にはならない。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/TimedBulbGarden.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert((timed_bulb_garden({"1000"},3)==Bits{"0011"}));
}
~~~
{% endraw %}

## 正当性

奇数時刻同士の写像を F(A)=全セルから A の閉近傍を引いた集合と書ける。閉近傍は対称なので A は F²(A) に含まれ、F は反単調。これより F³(A)=F(A)。時刻3以降の奇数時刻は F(A) と F²(A) の交互になる。

## 計算量・制約

時間・領域 $O(HW)$。
