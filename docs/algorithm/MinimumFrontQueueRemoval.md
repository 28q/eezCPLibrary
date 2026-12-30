---
title: 先頭最小値の削除とその他の末尾移動による空列化の操作数
documentation_of: ../../daily/algorithm/MinimumFrontQueueRemoval.hpp
---

現在の先頭がキューの最小値なら削除し、違えば先頭を末尾へ移す。空になるまでの操作数を求める。 総操作回数と、各削除直前の回転数・削除する元添字。

## API

`eez::daily::minimum_front_queue_removal(p)`

同値最小は先に遭遇したものから消す。回転は一方向のみ。N≤INT_MAX/2。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/MinimumFrontQueueRemoval.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{3,1,1};
    auto a=minimum_front_queue_removal(p);
    assert(a.moves==4 && a.removals[0].rotations==1);
}
~~~

## 成立する理由

値の小さい順に全要素が消える。同値内では現在の先頭からの円環順なので、元添字が昇順の同値グループを先頭位置で二分して二周に分ける。次の削除までに通過する生存点数を Fenwick 木の区間和で数え、一点だけ削除して進める。
