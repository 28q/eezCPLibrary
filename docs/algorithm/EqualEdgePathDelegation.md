---
title: 木の全道路を同じ辺数の単純路へ分担できる長さを列挙する
documentation_of: ../../daily/algorithm/EqualEdgePathDelegation.hpp
---

## 問題

木の辺すべてを重なりなく同じ長さの単純路に分けられるか、各長さについて答える。頂点の共有はよい。

## API

`equal_edge_path_delegation(parent)` は $N$ 要素を返し、添字 $k$ は長さ $k$ の分担可否。添字 0 は常に偽。空木は空列。異なる単純路が頂点を共有することは許す。

## 計算量

$N$ 頂点に対し時間 $O(N\,\tau(N-1))$、空間 $O(N)$。$\tau$ は約数個数（$N\le1$ は定数時間）。

## なぜ正しいか

候補長は総辺数 $N-1$ の約数。部分木と外の境界には親辺が一本しかないため、完了しない枝は高々一本で、その長さは部分木内辺数を $k$ で割った余りに決まる。帰りがけに子から来た枝を一辺伸ばし、長さ $k$ は確定、それ以外は長さの和が $k$ の組を作る。同じ長さは交換可能で、余りが二本以上なら失敗。根で余りがなければ成功である。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/EqualEdgePathDelegation.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto r=equal_edge_path_delegation({-1,0,0,0});
    assert((r==std::vector<bool>{false,true,false,false}));
}
~~~
{% endraw %}
