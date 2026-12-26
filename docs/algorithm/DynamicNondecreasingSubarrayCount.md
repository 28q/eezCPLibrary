---
title: 一点更新しながら指定区間内の非減少部分列を数える
documentation_of: ../../daily/algorithm/DynamicNondecreasingSubarrayCount.hpp
---

整数列の一点を任意の値に置き換えながら、指定区間に含まれる非空の非減少な**連続**部分列の個数を求める。

## API

`eez::daily::DynamicNondecreasingSubarrayCount(a); set(i,x); count(l,r)`

半開区間の答えを符号付き64ビットで返す。 空区間の答えは零。両端の値が等しい場合も連結できる。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 構築 $O(N)$、更新・問い合わせ $O(\log N)$、空間 $O(N)$。

## 使用例

~~~cpp
#include "daily/algorithm/DynamicNondecreasingSubarrayCount.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    DynamicNondecreasingSubarrayCount q({2,1,3}); assert(q.count(0,3)==4); q.set(0,1); assert(q.count(0,3)==6);
}
~~~

## 成立する理由

各区間に非減少な接頭辞・接尾辞の長さと全区間数を持つ。隣の境界で値が非減少なら、左の接尾長と右の接頭長の積だけ境界をまたぐ区間が増える。順序を保ってセグメント木で集約する。

**関連問題：** [CF1567E](https://codeforces.com/contest/1567/problem/E)
