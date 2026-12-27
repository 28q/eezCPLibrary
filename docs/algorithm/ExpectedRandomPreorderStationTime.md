---
title: 子の訪問順を等確率にした深さ優先巡回の期待到着順
documentation_of: ../../daily/algorithm/ExpectedRandomPreorderStationTime.hpp
---

## 問題

各駅で子の順序を一様ランダムに並べて、根から深さ優先で巡る。各駅の初訪問番号の期待値を正確な二倍整数で求める。

## API

`expected_random_preorder_station_time(parent)`。初訪問順位は 1 始まり。返値の各要素を 2 で割れば期待値になる。

## 計算量

時間・空間 $O(N)$。

## なぜ正しいか

親から子へ行く前に通る同胞の部分木は、それぞれ確率 $1/2$ で先に現れる。線形性により、子の期待順位は親の期待順位 + 1 + 他の子部分木の大きさの和の半分。部分木の大きさを下から求め、根から期待値を渡す。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/ExpectedRandomPreorderStationTime.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert((expected_random_preorder_station_time({-1,0,0})==std::vector<std::int64_t>{2,5,5}));
}
~~~
{% endraw %}
