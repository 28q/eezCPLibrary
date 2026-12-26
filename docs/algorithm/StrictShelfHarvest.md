---
title: 連続する棚から右ほど多く取り出して読める冊数を最大化する
documentation_of: ../../daily/algorithm/StrictShelfHarvest.hpp
---

各棚の冊数が与えられる。連続区間を選び、各棚から正の冊数を取り、右ほど厳密に多く取る。取れる冊数の総和を最大化する。

## API

`eez::daily::strict_shelf_harvest(a)`

最大冊数と各採用棚から取る冊数。区間左端は 0 始まり。 負の棚在庫は `invalid_argument`。全て 0 なら空区間。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 時間・領域 $O(N)$。

## 使用例

~~~cpp
#include "daily/algorithm/StrictShelfHarvest.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=strict_shelf_harvest({8,5,2,7,9}); assert(p.total==19);
}
~~~

## 成立する理由

右端 $i$ の最大値を在庫 $a_i$ に固定できる。左へ一つ戻るごとに最大許容値は 1 減り、在庫による新たな制約が効くのは $a_j-j<a_i-i$ を満たす直近の左位置 $j$。これを単調スタックで求め、間の等差列の和と $j$ 終端の最適値を合成する。直前の在庫が 0 の場合はその位置の寄与が無い。

**関連問題：** [LC2355](https://leetcode.com/problems/maximum-number-of-books-you-can-take/)
