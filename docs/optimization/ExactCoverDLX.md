---
title: 完全被覆の復元と列挙
documentation_of: ../../daily/optimization/ExactCoverDLX.hpp
---

## 問題

列の部分集合を表す行が与えられる。必須列を各 1 回、任意列を高々 1 回含む行集合を求める。

## API

`ExactCoverDLX(columns,primary,rows), first_solution(), enumerate(visit)`

列番号は 0 始まり。先頭 `primary` 列は必須、残りは任意。各行は重複のない列番号を持ち、少なくとも必須列を一つ含む。
`first_solution()` は行番号の解を一つ返し、解なしなら `nullopt`。
`enumerate(visit)` の引数は一時的な行番号の span。コールバックが偽を返すと列挙を中止し、関数も偽を返す。
\(N\) は列数＋行に含まれる列の総数＋1、\(S\) は訪れた探索状態の個数。最悪で指数時間となり、再帰の深さは必須列数以下。

## 計算量

構築と領域 \(O(N)\)、時間 \(O(N(S+1))\) とコールバックの時間。

## 使用例

~~~cpp
#include "daily/optimization/ExactCoverDLX.hpp"
#include <cassert>
#include <vector>
int main() {
    const eez::daily::ExactCoverDLX x(3,2,{ {0,2},{1,2},{1} });
    const std::vector<std::size_t> expected{0,2};
    assert(x.first_solution().value()==expected);
}
~~~
