---
title: どの二分木レベルでも和が最も均等な整数列を作る
documentation_of: ../../daily/algorithm/DyadicBalancedAllocation.hpp
---

総和 K、長さ 2^d の非負整数列を構成する。隣接する互いに重ならない2項を一斉に和へ縮約した各段階について、最大値と最小値の差の最大を最小化する。

## API

`eez::daily::DyadicBalancedAllocation(depth,total)`

optimum_spread、各葉 at(i)、深さ t のノード和 subtree_sum(t,i) を列を展開せず取得できる。 $0\le d\le63$、総和は uint64。葉と根はそれぞれ深さ d と0。

**計算量：** 構築・領域 $O(1)$、深さ $t$ の参照 $O(t)$ 時間。

## 使用例

~~~cpp
#include "daily/algorithm/DyadicBalancedAllocation.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    DyadicBalancedAllocation a(3,11); assert(a.optimum_spread()==1 && a.subtree_sum(1,0)==6 && a.at(0)==2);
}
~~~

## 成立する理由

各ノードを床と天井に均等分割すれば、各段の総和の差は高々1。葉が全て等しくなる場合だけ差0。余りを左から交互に割り振る際、位置の下位桁から読んだ順が余分な1を受け取る順位になる。

**関連問題：** [ABC422D](https://atcoder.jp/contests/abc422/tasks/abc422_d)
