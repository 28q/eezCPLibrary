---
title: 斜め平行四辺形と外側4区画への重み格子分割の最大最小差最小化
documentation_of: ../../daily/algorithm/FiveDistrictBalance.hpp
---

人口盤で中心地区を4本の傾き±1の辺を持つ平行四辺形とする。残るセルは4頂点の行・列を起点とした外側4区画に分ける。5区画の最大人口と最小人口の差を最小化する。

## API

`five_district_balance(a)`。辺長3..30の非負正方盤。上頂点 (r,c)、左下への長さ d1、右下への長さ d2。中央の左外は左頂点より上が地区1、それ以降が地区3。右外は右頂点の行まで地区2、それより下が地区4。上頂点より上の行は c 列までが1、下頂点より下の行は下頂点列の手前までが3。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/FiveDistrictBalance.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    Matrix a(3,std::vector<std::int32_t>(3,1));
    assert(five_district_balance(a).gap==4);
}
~~~
{% endraw %}

## 正当性

上頂点と2辺長で合法な中央部形状は一意。各行で中央部の左右端は頂点からの距離で求まる。外側の残り2区間も水平の連続区間なので、行累積和で人口を集計し全合法設定で最小差を取る。

## 計算量・制約

時間 $O(N^5)$、領域 $O(N^2)$。
