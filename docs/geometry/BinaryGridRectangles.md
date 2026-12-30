---
title: 二値格子の全要素 1 の長方形の個数・最大面積
documentation_of: ../../daily/geometry/BinaryGridRectangles.hpp
---

真偽値の長方形グリッドに対して、全マスが真の非空長方形の総数と、最大面積を持つそのような長方形を求める。

## API

- `eez::daily::binary_grid_rectangles(cells)`：`count` が総数、`max_area` がマス数で測った最大面積。どちらも `uint64_t`。
  復元した長方形は0始まりで、行の半開区間 `[top,bottom)` と列の半開区間 `[left,right)` の直積。
  最大面積が複数ならその一つで、特定の座標順は保証しない。真のマスがなければ、空の入力や列幅0を含め、すべての値が0。

`cells` は `vector<vector<bool>>`。行長が異なれば `invalid_argument`。総数が `UINT64_MAX` を超えれば `overflow_error`。

時間 $O(HW)$、追加領域 $O(W)$。列幅 $0$ でも行の検査に $O(H)$。
各行を下端とする高さ配列を順次更新し、単調スタックで部分区間の最小値の総和と最大面積を求める。

## 使用例

~~~cpp
#include "daily/geometry/BinaryGridRectangles.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const std::vector<std::vector<bool>> a{ {true, true}, {true, false}};
    const auto result = binary_grid_rectangles(a);
    assert(result.count == 5 && result.max_area == 2);
    assert((result.bottom-result.top)*(result.right-result.left) == 2);
}
~~~
