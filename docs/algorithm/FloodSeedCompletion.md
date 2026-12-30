---
title: 有向グラフの到達閉包を目標集合にする最少始点追加
documentation_of: ../../daily/algorithm/FloodSeedCompletion.hpp
---

## 問題

有向辺に沿って印が必ず伝播する。初期の印に点を追加して、伝播終了時の印を目標集合と一致させる。

## API

`flood_seed_completion(g,p,q)` は最少追加点の頂点列、不能なら `nullopt`を返す。

初期・目標は0/1配列。目標外へ到達した印は消せない。

## 計算量

N は頂点数、M は辺数。 時間 $O(N+M)$、領域 $O(N+M)$。

## なぜ正しいか

目標は後続閉でなければならない。目標内を強連結成分に縮約すると、入辺のない各成分に種が一つ必要十分で、既存印のある成分は追加不要。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/FloodSeedCompletion.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto a=flood_seed_completion({ {1},{2},{} },std::vector<int>{0,0,0},std::vector<int>{1,1,1}); assert(a && *a==std::vector<int>{0});
}
~~~
{% endraw %}
