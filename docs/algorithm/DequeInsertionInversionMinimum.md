---
title: 順番に読んだ数を前後に置いて転倒数を最小にする
documentation_of: ../../daily/algorithm/DequeInsertionInversionMinimum.hpp
---

P を左から順に読み、空のデックの先頭または末尾に一個ずつ挿入する。最終転倒数の最小を求める。 最小転倒数と、デックの完成順を表す元添字列。

## API

`eez::daily::deque_insertion_inversion_minimum(p)`

同値同士は転倒に数えない。N≤INT_MAX/2。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/DequeInsertionInversionMinimum.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{3,1,2};
    auto a=deque_insertion_inversion_minimum(p);
    assert(a.inversions==1 && a.original_indices.size()==3);
}
~~~

## 成立する理由

次の値 x を先頭に置いたときに増える転倒は、既出値のうち x 未満の個数。末尾なら x より大きい値の個数。どちらの選択でも将来から見た既出多重集合は変わらないので小さい方を選ぶ。二つの個数は圧縮座標 Fenwick 木で求める。
