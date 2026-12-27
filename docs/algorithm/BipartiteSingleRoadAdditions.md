---
title: 二部性を保って一本だけ新設できる道路の本数
documentation_of: ../../daily/algorithm/BipartiteSingleRoadAdditions.hpp
---

## 問題

単純無向グラフが与えられる。存在しない一本を追加した後も二部グラフであるような順序なし頂点対の数を求める。

## API

`count(n, edges)`。単純無向グラフを 0 始まりで渡す。もとの網が二部でない場合は 0。重複辺と自己辺は入力エラー。

## 計算量

時間 $O(N+M\log M)$、空間 $O(N+M)$。

## なぜ正しいか

同じ成分で同じ二部色を結ぶと奇閉路が生じるため、その組は不可。異なる成分では片方の彩色を反転でき、二部性を保つ。全頂点対から既存辺と、各成分の各色クラス内の対の数を引く。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/BipartiteSingleRoadAdditions.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<BipartiteSingleRoadAdditions::Edge> e{{0,1},{1,2}};
    assert(BipartiteSingleRoadAdditions::count(4,e)==3);
}
~~~
{% endraw %}
