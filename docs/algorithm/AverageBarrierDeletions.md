---
title: 全ての残存連続区間の平均下限を守る最少の切れ目を置く
documentation_of: ../../daily/algorithm/AverageBarrierDeletions.hpp
---

点を消すとそこが障壁になる。消されていない長さ2以上の連続区間がどれも平均 $T$ 以上になるように、最少個の削除位置を求める。

## API

`eez::daily::average_barrier_deletions(a,threshold)`

削除位置の昇順列（0始まり）。 削除の左右は連結しない。$T$ と列の各値は符号付き整数。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間・出力を除き $O(1)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/AverageBarrierDeletions.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(average_barrier_deletions({1,1,5,1,1},2)==std::vector<int>({1,4}));
}
~~~

## 成立する理由

2以上の整数は2と3の和に分けられる。したがって長さ2・3の区間がすべて下限を守れば長い区間も守る。違反する区間に一つずつ削除位置を当てる問題なので、右端の昇順に未被覆の違反区間を見つけたらその右端を消す貪欲法が最適。

**関連問題：** [CF1616D](https://codeforces.com/problemset/problem/1616/D)
