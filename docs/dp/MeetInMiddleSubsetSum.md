---
title: 部分集合和の個数と復元
documentation_of: ../../daily/dp/MeetInMiddleSubsetSum.hpp
---

整数列と閉区間に対して、要素の和が区間内に入る添字の部分集合の個数を求める。和を指定した場合は、該当する部分集合の一例も求める。

## API

- `eez::daily::MeetInMiddleSubsetSum(a)`：`std::vector<long long>` の整数列 $a$ を前処理。
- `count(lo, hi)`：和が閉区間 $[lo,hi]$ に入る部分集合の個数。空集合を含み、同値要素も添字で区別する。$lo>hi$ なら0。
- `count(target)`：和が `target` に等しい個数。
- `find(target)`：該当する部分集合1つを添字ビットマスクで返す。元の添字 $i$ は第 $i$ ビットに対応する。なければ `std::nullopt`。

## 制約（適用条件）

- $N>44$ なら `invalid_argument`。入力を先頭 $\lfloor N/2\rfloor$ 要素と残りに分けたとき、各半分のすべての部分集合和は `long long` に収まること。左右を合わせた和は、型に収まらなくても区間比較できる。

## 計算量

$N\ge1$ で前処理時間 $O(N2^{\lceil N/2\rceil})$、各照会時間 $O(N2^{\lfloor N/2\rfloor})$、空間 $O(2^{\lceil N/2\rceil})$。
空入力は定数時間・空間。閉区間に0を含む場合に、空集合1つを数える。

## 使用例

~~~cpp
#include "daily/dp/MeetInMiddleSubsetSum.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const MeetInMiddleSubsetSum index({2, 2, -1});
    assert(index.count(1) == 2);
    const auto mask = index.find(4);
    assert(mask && *mask == 3);
}
~~~
