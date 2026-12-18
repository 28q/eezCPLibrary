---
title: 長方形の最小費用割当
documentation_of: ../../daily/optimization/RectangularAssignment.hpp
---

行列の各行から互いに異なる列を一つずつ選び、選択要素の合計が最小となる割当を求める。

## API

- `rectangular_assignment(cost)`： `column[i]` が行 $i$ に選んだ列、`cost` が最小合計。
- 双対証明として `row_dual`、`column_dual` を返す。$u_i+v_j\leq a_{ij}$、$v_j\leq0$ で、選択辺は等号、未使用の列は $v_j=0$。

## 制約（適用条件）

- 行列は密で $N\leq M$。要素の絶対値は $\lfloor(2^{63}-1)/(8(N+1))\rfloor$ 以下。符号付き64ビットで途中計算を行えるように制限する。
- 時間 $O(N^2M)$、行列を除いた追加領域 $O(N+M)$。ハンガリー法を用いる。
