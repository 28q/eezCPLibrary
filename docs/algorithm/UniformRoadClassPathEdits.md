---
title: 木の経路上の辺ラベルを同値化する最少点変更
documentation_of: ../../daily/algorithm/UniformRoadClassPathEdits.hpp
---

## 問題

道路規格付き木の各二駅クエリに対し、その経路上の道路全てを同じ規格にするため個別に変更する最少本数を求める。

## API

`UniformRoadClassPathEdits(parent, label)` に根は 0、親辺の規格は 1～26。`query(a,b)` は `(変更本数, 規格)`。同率なら小さい規格、空路では `(0,0)`。各問は独立。

## 計算量

構築 $O(N(26+\log N))$ 時間・空間、各問 $O(26+\log N)$ 時間。

## なぜ正しいか

両端の根までの規格別本数から最浅共通祖先までの共通部分を二回除けば経路上の頻度になる。最頻規格だけを残して他を変える方法が最適である。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/UniformRoadClassPathEdits.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    UniformRoadClassPathEdits e({-1,0,1,1},{0,2,3,2});
    assert(e.query(0,2)==std::make_pair(1,2));
}
~~~
{% endraw %}
