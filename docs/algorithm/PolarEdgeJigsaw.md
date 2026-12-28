---
title: 極性付きの辺を持つ正方形タイルの整合配置数を求める
documentation_of: ../../daily/algorithm/PolarEdgeJigsaw.hpp
---

最大9枚の番号付き正方形タイルを回転させ長方形を埋める。隣辺は同じ英字の大文字と小文字でなければならない。全配置数と一実現例を求める。

## API

`polar_edge_jigsaw(h,w,tiles)`。上右下左の4英字。反転不可。タイル自体の回転対称は重複させない。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/PolarEdgeJigsaw.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto z=polar_edge_jigsaw(1,1,{"RRRR"});assert(z.count==1);
}
~~~
{% endraw %}

## 正当性

行優先で上と左の一致を確かめながら未使用ピースの各向きを置く。各完成盤の配置順は一意。表示の変わらない回転だけを除き重複なく数える。

## 計算量・制約

最悪時間 $O(N!4^N N)$、補助空間 $O(N)$、$N=HW\le9$。
