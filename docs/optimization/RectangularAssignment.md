---
title: 長方形の最小費用割当
documentation_of: ../../daily/optimization/RectangularAssignment.hpp
---

行列の各行から互いに異なる列を一つずつ選び、選択要素の合計が最小となる割当を求める。

## API

- `eez::daily::rectangular_assignment(cost)`：入力は `std::vector<std::vector<std::int64_t>>`。`column[i]` が行 $i$ に選んだ0始まりの列、`cost` が符号付き64ビットの最小合計。同じ最小合計の割当があれば一例を返す。
- 双対証明として `row_dual`、`column_dual` を返す。$u_i+v_j\leq a_{ij}$、$v_j\leq0$ で、選択辺は等号、未使用の列は $v_j=0$。両双対配列の値を合計すると最小費用に一致する。

## 使用例

各行に異なる列を1つ割り当てる。この行列では対角成分を選ぶと合計9で最小になる。

~~~cpp
#include "daily/optimization/RectangularAssignment.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
    const auto r = rectangular_assignment({ {0,5}, {6,9}});
    assert(r.cost == 9 && r.column[0] == 0 && r.column[1] == 1);
    assert(r.row_dual[0] + r.row_dual[1] + r.column_dual[0] + r.column_dual[1] == r.cost);
}
~~~

## 制約（適用条件）

- 行列は密で全ての辺が使用可能。行が0個なら費用0、各結果配列は空。行ごとの列数が不一致、または $N>M$ なら `std::invalid_argument`。要素の絶対値は $\lfloor(2^{63}-1)/(8(N+1))\rfloor$ 以下。符号付き64ビットで途中計算を行えるように制限し、超過は `std::overflow_error`。禁止辺がある場合は `KBestAssignments` の $K=1$ などを利用できる。
- 時間 $O(N^2M)$、行列を除いた追加領域 $O(N+M)$。ハンガリー法を用いる。
