---
title: 最大の空区間から中央を使う第 K 回の左右長を求める
documentation_of: ../../daily/algorithm/LargestMidpointSplits.hpp
---

独立な空区間の長さが複数与えられる。各回、現在最長の区間から中央 1 箇所を消費して左右 2 区間に分ける。 第 $K$ 回に残る長い側と短い側の長さを求める。

## API

`kth_largest_midpoint_split(lengths,k)` は `(長い側,短い側)` または `nullopt`。$K$ は1始まり。長さ 0 は無視する。

~~~cpp
#include "daily/algorithm/LargestMidpointSplits.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint64_t> a{6}; auto p=kth_largest_midpoint_split(a,2); assert(p && p->first==1 && p->second==1);
}
~~~

## 正当性と計算量

同じ長さ $x$ の区間は選択順によらず $\lfloor x/2\rfloor$ と $\lfloor(x-1)/2\rfloor$ を生み、共に元より短い。従って最大長の全区間をバケット一つとして処理する。残り順位を超えた個数は区別不要。

異なる処理長の総数を $D$、初期区間数を $N$ として時間 $O((N+D)\log(D+N+2))$、空間 $O(N+D)$。$K$ 回分の個別出力は作らない。
