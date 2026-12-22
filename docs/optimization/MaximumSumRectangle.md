---
title: 最大和の非空長方形
documentation_of: ../../daily/optimization/MaximumSumRectangle.hpp
---

## 問題

符号付き整数の行列に対して、含まれる要素の和が最大となる非空の連続長方形を求める。

## API

- `maximum_sum_rectangle(a)`：`sum` と、行の半開区間 `[top,bottom)`、列の半開区間 `[left,right)` を返す。行がない、またはすべての行の幅が0なら `std::nullopt`。負の数だけの行列でも、空でない最適解を返す。
- 最適解が複数ある場合は `(top,left,bottom,right)` が辞書順最小のものを返す。座標は 0-indexed。行の長さが揃わなければ、先頭行が空でも `std::invalid_argument`。

## 使用例

右列の2要素を選ぶと和は6。返る行・列の終端は区間に含まれない。

~~~cpp
#include "daily/optimization/MaximumSumRectangle.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
    const auto r = maximum_sum_rectangle({ {-5,4}, {-1,2}});
    assert(r && r->sum == 6);
    assert(r->top == 0 && r->bottom == 2 && r->left == 1 && r->right == 2);
}
~~~

## 制約（適用条件）

- 符号付き64ビットで部分長方形の和を計算する。走査で計算する候補の和が範囲を超えると `std::overflow_error`。最適値が表現できても、途中の和で例外になり得る。
- 高さを $H$、幅を $W$ とすると、時間 $O(\min(H,W)^2\max(H,W))$（$H,W>0$）、追加領域 $O(\max(H,W))$。幅0では時間 $O(H)$ で行幅を検査するだけで、追加領域は定数。
