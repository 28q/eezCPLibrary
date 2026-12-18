---
title: すべて真の長方形の個数と最大面積
documentation_of: ../../daily/geometry/BinaryGridRectangles.hpp
---

真偽値のグリッドに対して、すべてのマスが真である非空の軸平行長方形の総数と、最大面積の長方形を求める。

## API

- `binary_grid_rectangles(cells)`：`count` が総数、`max_area` が最大面積。
  復元した長方形は行の半開区間 `[top,bottom)`、列の半開区間 `[left,right)`。
  最大面積が複数ならその一つ。長方形がなければ全ての値がゼロ。

`cells` は `vector<vector<bool>>`。行の長さは等しくする。総数が符号なし64ビットの範囲を超えれば例外。

時間 $O(H+HW)$、追加領域 $O(W)$。
各行を下端とする高さ配列を順次更新し、単調スタックで部分区間の最小値の総和と最大面積を求める。
