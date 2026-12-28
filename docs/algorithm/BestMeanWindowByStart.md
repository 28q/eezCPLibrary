---
title: 各始点からの最大平均区間と終端を求める
documentation_of: ../../daily/algorithm/BestMeanWindowByStart.hpp
---

整数列の各位置 $l$ に対して、そこから始まる非空連続区間の平均が最大になる右端を求める。

## API

`eez::daily::best_mean_window_by_start(a)`

返り値の sum は区間和、end は半開終端。同率なら最も長い区間。 平均値は sum/(end−l) として正確に取り出せる。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 回の64ビット有理比較、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/BestMeanWindowByStart.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto z=best_mean_window_by_start({1,5,3}); assert(z[0].sum==9 && z[0].end==3);
}
~~~

## 成立する理由

右側の列を平均が厳密に下がるブロックに分けると、先頭ブロック全体が最良の接頭辞になる。新しい項を左に付け、次ブロックの平均の方が高いか等しいうちは吸収しても平均は下がらない。各ブロックは一度だけ取り出す。

**関連問題：** [ABC341G](https://atcoder.jp/contests/abc341/tasks/abc341_g)
