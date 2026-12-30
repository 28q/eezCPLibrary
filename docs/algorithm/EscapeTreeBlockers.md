---
title: 木の追跡ゲームで始点から全葉への脱出を防ぐ最少追跡側始点数
documentation_of: ../../daily/algorithm/EscapeTreeBlockers.hpp
---

## 問題

無向木の指定頂点に逃げ駒があり、どれかの葉に到達すれば脱出する。選んだ葉から止め駒が同速で出発し、同じ場所に同時に着けば止められる。脱出を防げる最少の葉集合を求める。

## API

`escape_tree_blockers(parent)` の根が逃げ駒の出発点。`parent[root]==-1`、残りは親 ID。葉は無向次数1以下。最初から葉にいる場合、その葉に1個置く。出力は実際に止め駒を置く葉 ID 列。

## 計算量

$N$ 頂点について $O(N)$ 時間・領域。

## なぜ正しいか

全葉からの同時 BFS で最近葉までの距離を出す。根から進んで初めて「最近葉が逃げ駒より遅くない」頂点に当たれば、その最近葉からそこを塞ぎ、子孫探索を打ち切る。親ではこの不等式が成立しなかったので最近葉はこの部分木内にある。逆に、この部分木の外からは境界頂点に間に合わず、部分木内に1つも止め駒がなければ逃げ駒はそのまま葉に着ける。境界部分木は互いに素なので選んだ個数が最少。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/EscapeTreeBlockers.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> p{-1,0,0,2};
    auto b=escape_tree_blockers(p);assert(b.size()==2);
}
~~~
{% endraw %}
