---
title: 最大サイズ子への木の局所回転と部分木サイズ・重み和
documentation_of: ../../daily/algorithm/HeaviestChildTreePromotions.hpp
---

## 問題

頂点重み付きの根付き木で、指定頂点の最大サイズの子を一段昇格させ、更新後に頂点の部分木和と大きさを得る。

## API

`HeaviestChildTreePromotions(parent, weight)`。`promote(v)` は最大の子（同点は小さい番号）を親にし、昇格した子の番号を返す。葉なら −1。根も更新できる。`subtree_weight(v)`, `subtree_size(v)`, `parent_of(v)`, `root()`。重みは符号付き 32 bit。

## 計算量

構築時間 $O(N\log N)$、更新 $O(\log N)$、照会 $O(1)$、空間 $O(N)$。

## なぜ正しいか

昇格される子 $u$ の新部分木は古い親 $v$ の部分木そのもの。$v$ の新部分木はそこから古い $u$ の部分木を除いたもの。従って変わるサイズ・和はこの二頂点だけで、祖先の集計は不変。各親に「サイズの負値、番号」の順序集合を置けば最大の子の選択、親と子の入替え、祖父の子一覧の更新だけで済む。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/HeaviestChildTreePromotions.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    HeaviestChildTreePromotions t({-1,0,0,1},{1,2,4,8});
    assert(t.promote(0)==1 && t.root()==1 && t.subtree_weight(0)==5 && t.subtree_size(1)==4);
}
~~~
{% endraw %}
