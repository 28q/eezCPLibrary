---
title: 二種類の推移的関係の純粋到達と第二種を含む到達判定
documentation_of: ../../daily/algorithm/InheritanceAndMemberRelations.hpp
---

## 問題

公開されたクラス間の継承とメンバ所有辺を与える。指定クラス間で純粋な継承、または所有を一段以上含む型関係が成り立つか求める。

## API

`InheritanceAndMemberRelations(n, edges)`。`Edge{from,to,member}` は真なら所有、偽なら継承。`is_a(a,b)` は空辺も可、`has_a(a,b)` は少なくとも一本の所有辺が必要。

## 計算量

構築時間 $O(N(N+M))$、空間 $O(N^2+M)$。照会 $O(1)$。

## なぜ正しいか

継承だけの経路か、途中に所有を含む経路かの二状態を使う。継承辺は状態を変えず、所有辺は到着時に必ず所有ありにする。各始点から有限な二状態の全てを探索すれば両関係を独立に得られる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/InheritanceAndMemberRelations.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    InheritanceAndMemberRelations r(3,{{0,1,true},{1,2,false}});
    assert(r.has_a(0,2) && !r.is_a(0,2) && r.is_a(1,1));
}
~~~
{% endraw %}
