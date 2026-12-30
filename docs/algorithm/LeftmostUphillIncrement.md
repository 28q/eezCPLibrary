---
title: A[i]<A[i+1] の最左添字への単位加算の K 回目
documentation_of: ../../daily/algorithm/LeftmostUphillIncrement.hpp
---

A[i]<A[i+1] を満たす最左位置 i の値を1増やす。反復した第 K 回の更新位置を求める。 0 始まりの添字。

## API

`eez::daily::leftmost_uphill_increment(p,step)`

K は 1 始まり。第 K 手が存在しない、または K=0 の場合は std::nullopt。N≤INT_MAX。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/LeftmostUphillIncrement.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{1,1,3};
    assert(leftmost_uphill_increment(p,3)==1 && !leftmost_uphill_increment(p,5));
}
~~~

## 成立する理由

左から一地点ずつ追加し、処理済み部分が非増加になるまでの操作をまとめる。末尾に高い地点が来ると、その左の最低の台地は右端から左端の順で一段ずつ持ち上がる。次の台地の高さまでの手数は幅と高さ差の積で、途中の操作は幅での剰余から直接求まる。各台地は単調スタックから一度だけ取り出される。
