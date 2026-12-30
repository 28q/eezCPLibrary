---
title: 必須点の巡回と初回訪問で速度が倍増する追加点の経路最適化
documentation_of: ../../daily/algorithm/BoosterCheckpointTour.hpp
---

## 問題

原点から出発して平面上の全必須地点を巡り原点へ戻る。任意地点のブースターを初めて回収すると以後の速度が2倍になる。最小の移動時間を求める。

## API

`booster_checkpoint_tour(required,boosts)`。座標は符号付き32ビットの組。開始速度1、各ブースターは一度だけ取得。合計20点まで（超過は `length_error`）。結果は `double` の近似値。

## 計算量

全地点数 $N$ に対し $O(2^N N^2)$ 時間、$O(2^N N)$ 領域。

## なぜ正しいか

訪れた点の集合と現在地を固定すると、速度は使用済みブースター数だけで定まり、以後に必要なのは最短経過時間だけ。既訪問点への寄り道は三角不等式で不要。必須点をすべて含む各状態から原点へ戻る候補を比較する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/BoosterCheckpointTour.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<int,int>> must{{1,1},{0,1}}, boost{{1,0}};
    assert(std::abs(booster_checkpoint_tour(must,boost)-2.5)<1e-8);
}
~~~
{% endraw %}
