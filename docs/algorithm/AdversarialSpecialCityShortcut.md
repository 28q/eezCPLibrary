---
title: 指定都市同士に一本新設したあとの最短距離をできるだけ長く保つ
documentation_of: ../../daily/algorithm/AdversarialSpecialCityShortcut.hpp
---

## 問題

二つの特別都市の間に必ず無重み辺を新設する。新設後の始点終点間最短距離が最大になる接続と距離を返す。

## API

`adversarial_special_city_shortcut(n, roads, special, s, t)`。無向連結グラフ、相異なる特別都市を二つ以上要する。既存辺と同じ両端への追加を許す。返り値は `SpecialCityRoad{distance,a,b}`。

## 計算量

$M$ 道路、$K$ 特別都市に対して時間 $O(N+M+K\log K)$、空間 $O(N+M+K)$。

## なぜ正しいか

始点・終点からの距離 $a_v,b_v$ を BFS で求める。特別都市を $a_v-b_v$ の昇順に並べると、先にある $u$ と後の $v$ を新設道路で結んで通る最短候補は $a_u+1+b_v$ で、反対向き以下になる。各 $v$ で既出 $a_u$ の最大値を使い、元の最短距離との小さい方が最大になる組を返せばよい。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/AdversarialSpecialCityShortcut.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto r=adversarial_special_city_shortcut(5,{{0,1},{1,2},{2,3},{3,4}},{0,2,3},0,4);
    assert(r.distance==4);
}
~~~
{% endraw %}
