---
title: 区間番号を重みとする区間和を最大に分割する
documentation_of: ../../daily/algorithm/RankedBlockSumCuts.hpp
---

整数列を非空の連続ブロックに分ける。左から $j$ 番目のブロック和に $j$ を掛けた総和を最大化する。

## API

`eez::daily::ranked_block_sum_cuts(a)`

最大の重み付き和と実現するブロックの開始位置。 空列は零。最大値が `int64_t` に入らなければ `overflow_error`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/RankedBlockSumCuts.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=ranked_block_sum_cuts({1,-3,7,-6,2,5}); assert(p.value==32 && p.starts.front()==0);
}
~~~

## 成立する理由

初期の一ブロックから、位置 $i$ に切れ目を加える効果は後方全体のブロック番号が一つ上がることだけ。各切れ目の利益が独立なので、正の接尾和の場所をすべて選べばよい。

**関連問題：** [CF1903C](https://codeforces.com/contest/1903/problem/C)
