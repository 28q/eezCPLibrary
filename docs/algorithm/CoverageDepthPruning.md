---
title: 被覆重複数を上限に収める最少区間削除
documentation_of: ../../daily/algorithm/CoverageDepthPruning.hpp
---

閉区間の集合からなるべく少数を削り、どの位置の被覆本数も $K$ 以下にする。削除対象の元添字を求める。

## API

`eez::daily::coverage_depth_pruning(intervals,k)`

捨てる添字の昇順列。 上限は非負。端で接する区間も同時にその点を覆う。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/CoverageDepthPruning.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=coverage_depth_pruning({ {0,5},{1,2},{3,4} },1); assert(q==std::vector<int>{0});
}
~~~

## 成立する理由

左端順に追加して現在点を覆う本数が超過したら、右端が最も遅いものを一つ捨てる。別の区間を捨てる解をこれと交換すると、既に処理した点の上限を壊さず、未処理の点で残る被覆は増えない。

**関連問題：** [CF1249D2](https://codeforces.com/contest/1249/problem/D2)
