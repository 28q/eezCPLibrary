---
title: 部分配列和の剰余の最大値
documentation_of: ../../daily/optimization/MaximumSubarrayModulo.hpp
---

符号付き整数列と正の法に対して、非空部分配列の和を割った非負剰余の最大値と対応する区間を求める。

## API

- `eez::daily::maximum_subarray_modulo(a,modulus)`：`residue` が $[0,\mathrm{modulus})$ の最大剰余、`left,right` が0始まり半開区間の両端。正の法に対し、空列なら `nullopt`。
- 最大剰余が同じときは $(l,r)$ が辞書順最小の区間。法1の非空入力では剰余0と区間 $[0,1)$ を返す。

## 制約（適用条件）

- 要素は `INT64_MIN` を含む `int64_t` 全域。法は `UINT64_MAX` までの正の `uint64_t` で、法0は空列でも `invalid_argument`。接頭辞和は作らず、剰余だけを安全に更新する。
- 接頭辞剰余の順序付き集合で、現在値を超える最小の既出剰余を探す。列長 $N$ に対し時間 $O(N\log N)$（$N\ge2$、$N\le1$ は定数時間）、空間 $O(N)$。

検索例：部分配列和のmod最大化、負数ありの区間最適化、maximum subarray sum modulo.

## 使用例

~~~cpp
#include "daily/optimization/MaximumSubarrayModulo.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const std::int64_t a[]{-1, 2, -1};
    const auto best = maximum_subarray_modulo(a, 7);
    assert(best && best->residue == 6 && best->left == 0 && best->right == 1);
}
~~~
