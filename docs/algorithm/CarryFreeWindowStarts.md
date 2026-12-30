---
title: 全相異項対の bitwise AND が0となる区間の最左端
documentation_of: ../../daily/algorithm/CarryFreeWindowStarts.hpp
---

非負整数列に対して、区間内のどの二要素にも共通の立ちビットがないような最左端を右端ごとに求める。

## API

`eez::daily::carry_free_window_starts(a)`

出力 [r] を l とすると、全合法開始位置は l から r。区間長の最大と全合法区間数を同時に取り出せる。 各要素は符号なし32ビット。0 は何回現れてもよい。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N+\sum_i\operatorname{popcount}(a_i))$ 時間、出力を除き $O(1)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/CarryFreeWindowStarts.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto v=carry_free_window_starts({1,2,1,4}); assert((v==std::vector<int>{0,0,1,1}));
}
~~~

## 成立する理由

各ビットが直前に現れた位置を記録する。右端の値と以前の要素がビットを共有するなら、その直近位置より後を開始位置にする必要があり、それ以外の衝突は直前の最左端が排除している。

**関連問題：** [ABC098D](https://atcoder.jp/contests/abc098/tasks/arc098_b)
