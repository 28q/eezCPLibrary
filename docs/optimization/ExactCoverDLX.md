---
title: 完全被覆の復元と列挙
documentation_of: ../../daily/optimization/ExactCoverDLX.hpp
---

## 問題

列の部分集合を表す行が与えられる。必須列を各 1 回、任意列を高々 1 回含む行集合を求める。

## API

`ExactCoverDLX(columns,primary,rows), first_solution(), enumerate(visit)`

列番号は 0 始まり。先頭 `primary` 列は必須、残りは任意。各行は重複のない列番号を持ち、少なくとも必須列を一つ含む。
列番号の範囲外、重複、必須列なしの行、または `primary > columns` は `std::invalid_argument`。
必須列数0を指定できるのは行がない場合で、そのときは空の選択が1解。
`first_solution()` は入力順に0から付けた行番号で解を一つ返し、解なしなら `nullopt`。
`enumerate(visit)` の引数は一時的な行番号の span。呼び出し後に保持する場合はコピーする。コールバックが偽を返すと列挙を中止し、関数も偽を返す。
解がない場合を含め、打ち切らずに探索を完了した場合は真。毎回内部状態をコピーするので同じインスタンスで再実行できる。
$$N$$ は列数＋行に含まれる列の総数＋1、$$S$$ は訪れた探索状態の個数。解の列挙順は未規定。最悪で指数時間となり、再帰の深さは必須列数以下。

## 計算量

構築・領域は $O(N)$。探索は内部状態のコピーに $O(N)$、訪問状態ごとに最大 $O(N)$ とコールバックの時間。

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
