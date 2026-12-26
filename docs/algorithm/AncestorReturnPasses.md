---
title: 木の下り一方通行に祖先への帰還路を追加して最小到達番号を得る
documentation_of: ../../daily/algorithm/AncestorReturnPasses.hpp
---

## 問題

番号増加方向の根付き木に部分木内から祖先へ帰る辺を追加する。各時点で指定点から到達できる最小頂点番号。

## API

`AncestorReturnPasses(parent)`。根は 0（`parent[0]=-1`）、他は $0\le P_i<i$、木の辺は親から子へ。`add_return(descendant,ancestor)` は祖先への一方通行を追加。`least(city)` は現在到達できる最小都市番号。

## 計算量

初期化 $O(N)$、全 $Q$ 操作で $O((N+Q)\alpha(N))$、空間 $O(N)$。

## なぜ正しいか

下向き木に祖先への辺を加えると、両端間の木道上の強連結成分だけが新たに一成分になる。それ以外の成分へは下向きにしか進めないので、各都市の答えはその成分で最も根に近い番号。統合するたびに独立な成分数が一つ減るため、全帰還路にわたる親への進歩は高々 $N-1$ 回。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/AncestorReturnPasses.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> p{-1,0,1,1};AncestorReturnPasses a(p);a.add_return(2,0);
    assert(a.least(2)==0 && a.least(3)==3);
}
~~~
{% endraw %}
