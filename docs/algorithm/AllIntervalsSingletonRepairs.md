---
title: 全区間に一度だけ現れる値を作る最少点置換
documentation_of: ../../daily/algorithm/AllIntervalsSingletonRepairs.hpp
---

整数列の任意の点を任意の整数に変更できる。すべての非空区間がその区間内でちょうど一度だけ現れる値を持つようにする最少変更点を求める。

## API

`eez::daily::all_intervals_singleton_repairs(a)`

書き換える添字。各点に互いに異なる新しい値を与えればよい。 新しいラベルは入力で一度も使われていないものから選ぶ。書換え位置は昇順。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/AllIntervalsSingletonRepairs.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto v=all_intervals_singleton_repairs({1,1,2,2}); assert(v.size()==2);
}
~~~

## 成立する理由

単独出現が無い元区間は少なくとも一点変更を要し、逆にその全てを刺して新しい固有値を置けば十分。右端順で未処理の悪区間が初めて生じた右端を選ぶ。各始点の単独出現数は直近二つの同値位置に応じ二つの区間加算で更新できる。

**関連問題：** [CF1969E](https://codeforces.com/contest/1969/problem/E)
