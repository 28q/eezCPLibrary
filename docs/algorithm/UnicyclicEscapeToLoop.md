---
title: 一本道を経てループへ逃げ込めるかを一閉路グラフで判定する
documentation_of: ../../daily/algorithm/UnicyclicEscapeToLoop.hpp
---

## 問題

連結な単純一閉路グラフで同時に隣接移動または待機できる追跡者・逃走者について、逃走者が捕まらず動き続けられるかを判定する。

## API

`unicyclic_escape_to_loop(n, roads, pursuer, runner)`。連結・単純無向・ちょうど一閉路。各ターン、両者は隣に動くか待機し、逃走側は相手の手を知って選ぶ。同じ頂点で合流、または同じ辺ですれ違うと捕まる。

## 計算量

$N$ 頂点・$N$ 辺で時間 $O(N\log N)$（単純グラフの検査を含む）、空間 $O(N)$。

## なぜ正しいか

葉を剥がして残る唯一の閉路を取り出す。逃走者の枝からその閉路へ入る頂点は一つ。そこへ追跡者より早く着けば、以後は長さ 3 以上の閉路上で相手の一手を見て、待機または安全な隣接移動を続けられる。逆に追跡者が先着または同着できるなら、その入口を押さえて木の枝の側へ追い込める。一本道を横切って逃げることもできない。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/UnicyclicEscapeToLoop.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(unicyclic_escape_to_loop(4,{{0,1},{1,2},{2,0},{2,3}},3,0));
}
~~~
{% endraw %}
